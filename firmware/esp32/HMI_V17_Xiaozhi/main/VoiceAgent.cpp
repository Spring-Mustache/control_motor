#include "VoiceAgent.h"
#include "BoardAudio.h"
#include <Arduino.h>
#include <WiFi.h>
#include <atomic>
#include <cstdlib>
#include <ctime>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_xiaozhi_chat.h"
#include "esp_xiaozhi_info.h"
#include "esp_xiaozhi_protocol.h"
#include "esp_opus_enc.h"
#include "esp_opus_dec.h"
namespace voice {
namespace {
constexpr const char* TAG="VoiceAgent";
constexpr size_t kPsramQueueLen=48;
constexpr uint32_t kWorkerStackBytes=40960;
enum State { Idle, Connect, Activate, Listen, Wait, Speak, Done, Error, Offline };
std::atomic<State> state{Idle};
std::atomic<bool> busy{false}, allowed{false}, cancel{false}, record{false};
std::atomic<bool> ttsStart{false}, ttsStop{false}, chatError{false};
std::atomic<int> targetVol{80};
std::atomic<uint32_t> rxPackets{0}, rxDropped{0};
portMUX_TYPE mutex=portMUX_INITIALIZER_UNLOCKED;
Snapshot latest{};
char message[48]="AI ready";
struct Packet { uint16_t size; uint8_t data[1500]; };
struct WorkBuf {
  alignas(4) uint8_t pcm[3840];
  alignas(4) uint8_t encoded[1500];
  Packet pkt;
};
StaticQueue_t audioQueueStruct{};
StaticSemaphore_t rxLockStruct{};
StaticSemaphore_t mcpLockStruct{};
SemaphoreHandle_t rxLock=nullptr;
SemaphoreHandle_t mcpLock=nullptr;
Packet* rxStaging=nullptr;
char mcpJson[1536]{};
uint8_t* audioQueueBuf=nullptr;
QueueHandle_t audioQueue=nullptr; // Created once; kept alive until reboot.
int clampVol(int v){return v<0?0:(v>100?100:v);}
QueueHandle_t ensureAudioQueue(){
  if(!rxLock) rxLock=xSemaphoreCreateMutexStatic(&rxLockStruct);
  if(!mcpLock) mcpLock=xSemaphoreCreateMutexStatic(&mcpLockStruct);
  if(!rxStaging){
    rxStaging=static_cast<Packet*>(heap_caps_calloc(1,sizeof(Packet),MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT));
    if(!rxStaging) rxStaging=static_cast<Packet*>(calloc(1,sizeof(Packet)));
  }
  if(!rxLock||!mcpLock||!rxStaging) return nullptr;
  if(audioQueue)return audioQueue;
  audioQueueBuf=static_cast<uint8_t*>(heap_caps_malloc(kPsramQueueLen*sizeof(Packet),MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT));
  if(audioQueueBuf){
    audioQueue=xQueueCreateStatic(kPsramQueueLen,sizeof(Packet),audioQueueBuf,&audioQueueStruct);
    if(audioQueue){ESP_LOGI(TAG,"audioQueue PSRAM len=%u",(unsigned)kPsramQueueLen);return audioQueue;}
    heap_caps_free(audioQueueBuf);audioQueueBuf=nullptr;
  }
  audioQueue=xQueueCreate(16,sizeof(Packet));
  if(audioQueue)ESP_LOGI(TAG,"audioQueue DRAM len=16");
  return audioQueue;
}
void set(State st,const char* msg){
  portENTER_CRITICAL(&mutex);
  snprintf(message,sizeof(message),"%s",msg);
  state.store(st);
  portEXIT_CRITICAL(&mutex);
}
bool active(){return allowed.load()&&!cancel.load();}
void receive(const uint8_t* data,int n,void*){
  if(!active()||!audioQueue||!rxLock||!rxStaging||!data||n<=0||n>1500)return;
  if(xSemaphoreTake(rxLock,pdMS_TO_TICKS(20))!=pdTRUE){rxDropped.fetch_add(1);return;}
  rxStaging->size=uint16_t(n);memcpy(rxStaging->data,data,size_t(n));
  bool ok=(xQueueSend(audioQueue,rxStaging,0)==pdTRUE);
  xSemaphoreGive(rxLock);
  if(ok) rxPackets.fetch_add(1);
  else { rxDropped.fetch_add(1); chatError.store(true); }
}
void event(esp_xiaozhi_chat_event_t e,void* d,void*){
  if(e==ESP_XIAOZHI_CHAT_EVENT_CHAT_ERROR){
    chatError.store(true);
    if(d){
      auto* err=static_cast<esp_xiaozhi_chat_error_info_t*>(d);
      ESP_LOGW(TAG,"chat error: %s src=%s",esp_err_to_name(err->code),err->source?err->source:"?");
    }
  }
  if(e==ESP_XIAOZHI_CHAT_EVENT_CHAT_TTS_STATE&&d){
    auto* t=static_cast<esp_xiaozhi_chat_tts_state_t*>(d);
    if(t->state==ESP_XIAOZHI_CHAT_TTS_STATE_START){ttsStart.store(true);ESP_LOGI(TAG,"TTS start");}
    if(t->state==ESP_XIAOZHI_CHAT_TTS_STATE_STOP){ttsStop.store(true);ESP_LOGI(TAG,"TTS stop");}
  }
  if(e==ESP_XIAOZHI_CHAT_EVENT_CHAT_TEXT&&d){
    auto* t=static_cast<esp_xiaozhi_chat_text_data_t*>(d);
    size_t n=t->text?strlen(t->text):0;
    ESP_LOGI(TAG,"chat text role=%s bytes=%u",t->role==ESP_XIAOZHI_CHAT_TEXT_ROLE_USER?"user":"assistant",(unsigned)n);
  }
  // Intentionally ignore all remote system commands (including reboot).
}
esp_mcp_value_t telemetry(const esp_mcp_property_list_t*){
  if(!active()){
    ESP_LOGI(TAG,"MCP read_telemetry: session_closed");
    return esp_mcp_value_create_string("{\"ket_noi_stm32\":\"da_dong_phien\",\"du_lieu\":null}");
  }
  Snapshot s;
  portENTER_CRITICAL(&mutex);s=latest;portEXIT_CRITICAL(&mutex);
  uint32_t now=millis();
  uint32_t age=s.seen?uint32_t(now-s.last):0;
  bool fresh=s.seen&&age<=1000;
  ESP_LOGI(TAG,"MCP read_telemetry: live=%d fresh=%d valid=0x%02x age=%lu",s.live?1:0,fresh?1:0,unsigned(s.frame.valid),(unsigned long)age);
  if(!mcpLock||xSemaphoreTake(mcpLock,pdMS_TO_TICKS(50))!=pdTRUE) return esp_mcp_value_create_bool(false);
  bool ok=format(s,now,mcpJson,sizeof(mcpJson));
  esp_mcp_value_t res=ok?esp_mcp_value_create_string(mcpJson):esp_mcp_value_create_bool(false);
  xSemaphoreGive(mcpLock);
  return res;
}
struct Chat {
  esp_xiaozhi_chat_handle_t handle=0;
  esp_mcp_t* mcp=nullptr;
  bool started=false, opened=false;
  ~Chat(){
    if(handle){if(opened)esp_xiaozhi_chat_close_audio_channel(handle);
      if(started)esp_xiaozhi_chat_stop(handle);
      esp_xiaozhi_chat_deinit(handle);}
    if(mcp)esp_mcp_destroy(mcp);
  }
};
struct Opus {
  void* enc=nullptr;void* dec=nullptr;
  ~Opus(){if(enc)esp_opus_enc_close(enc);if(dec)esp_opus_dec_close(dec);}
  bool open(){
    esp_opus_enc_config_t e=ESP_OPUS_ENC_CONFIG_DEFAULT();
    e.sample_rate=16000;e.channel=1;e.bitrate=24000;e.frame_duration=ESP_OPUS_ENC_FRAME_DURATION_60_MS;e.complexity=3;e.enable_vbr=true;
    if(esp_opus_enc_open(&e,sizeof(e),&enc)!=ESP_AUDIO_ERR_OK)return false;
    esp_opus_dec_cfg_t d=ESP_OPUS_DEC_CONFIG_DEFAULT();
    d.sample_rate=16000;d.channel=1;d.enable_plc=false;
    return esp_opus_dec_open(&d,sizeof(d),&dec)==ESP_AUDIO_ERR_OK;
  }
};
struct WorkBufGuard {
  WorkBuf* ptr=nullptr;
  ~WorkBufGuard(){if(ptr)heap_caps_free(ptr);}
};
void run(){
  // No background microphone or network bootstrap. Only explicit AI tap reaches here.
  if(!active()){set(Idle,"AI ready");return;}
  int appliedVol=targetVol.load();
  ESP_LOGI(TAG,"session start vol=%d heap=%lu psram=%lu stackMin=%lu",appliedVol,(unsigned long)ESP.getFreeHeap(),(unsigned long)ESP.getFreePsram(),(unsigned long)uxTaskGetStackHighWaterMark(nullptr));
  set(Connect,"Connecting AI...");
  // TLS needs a sane system clock; not displayed in HMI.
  if(time(nullptr)<1700000000){
    configTime(0,0,"pool.ntp.org","time.google.com","time.cloudflare.com");
    uint32_t begin=millis();
    while(active()&&time(nullptr)<1700000000&&uint32_t(millis()-begin)<12000) vTaskDelay(pdMS_TO_TICKS(100));
    if(time(nullptr)<1700000000){ESP_LOGW(TAG,"NTP timeout");set(Error,"TLS clock unavailable");return;}
    ESP_LOGI(TAG,"NTP synced in %lu ms",(unsigned long)uint32_t(millis()-begin));
  }
  if(!active()){set(Idle,"Cancelled");return;}
  esp_xiaozhi_protocol_capabilities_t caps{};caps.mcp=true;caps.mcp_20260728=true;caps.udp_probe=true;
  esp_err_t ret=esp_xiaozhi_protocol_set_capabilities(&caps);
  if(ret!=ESP_OK){ESP_LOGW(TAG,"capabilities failed: %s",esp_err_to_name(ret));set(Error,"AI capability error");return;}
  esp_xiaozhi_chat_info_t info{};
  esp_xiaozhi_chat_bootstrap_config_t boot{};boot.url="https://api.tenclass.net/xiaozhi/ota/";boot.language="vi-VN";
  ret=esp_xiaozhi_chat_get_info_with_config(&info,&boot);
  if(ret!=ESP_OK&&active()){
    ESP_LOGW(TAG,"bootstrap retry after %s",esp_err_to_name(ret));
    esp_xiaozhi_chat_free_info(&info);info={};
    for(int i=0;i<8&&active();i++) vTaskDelay(pdMS_TO_TICKS(50));
    if(active()) ret=esp_xiaozhi_chat_get_info_with_config(&info,&boot);
  }
  bool mqtt=info.has_mqtt_config, ws=info.has_websocket_config;
  bool activation=info.has_activation_code||info.has_activation_challenge;
  ESP_LOGI(TAG,"bootstrap ret=%s mqtt=%d ws=%d act=%d",esp_err_to_name(ret),mqtt?1:0,ws?1:0,activation?1:0);
  if(ret==ESP_OK&&activation){
    // One activation request; if pending show the server-issued code locally and allow retry.
    ret=active()?esp_xiaozhi_chat_activate(&info,&boot):ESP_ERR_INVALID_STATE;
    if(ret!=ESP_OK){
      ESP_LOGW(TAG,"activate pending/fail: %s",esp_err_to_name(ret));
      char code[48];snprintf(code,sizeof(code),"Activate: %.24s",info.activation_code?info.activation_code:"see console");
      esp_xiaozhi_chat_free_info(&info);
      set(active()?Activate:Idle,active()?code:"Cancelled");return;
    }
    esp_xiaozhi_chat_free_info(&info);info={};
    ret=active()?esp_xiaozhi_chat_get_info_with_config(&info,&boot):ESP_ERR_INVALID_STATE;
    mqtt=info.has_mqtt_config;ws=info.has_websocket_config;
    activation=info.has_activation_code||info.has_activation_challenge;
  }
  esp_xiaozhi_chat_free_info(&info);
  if(!active()){set(Idle,"Cancelled");return;}
  if(ret!=ESP_OK||activation||(!mqtt&&!ws)){ESP_LOGW(TAG,"bootstrap unusable ret=%s",esp_err_to_name(ret));set(Error,"AI bootstrap failed");return;}
  Chat chat;
  if((ret=esp_mcp_create(&chat.mcp))!=ESP_OK){ESP_LOGW(TAG,"mcp create: %s",esp_err_to_name(ret));set(Error,"AI MCP init failed");return;}
  auto* tool=esp_mcp_tool_create(
      "self.vehicle.read_telemetry",
      "Read live STM32 vehicle telemetry (H1). Reply concisely in natural Vietnamese (2-4 short sentences): "
      "1) State STM32 link status first, then summarize only what the user asked or by group (truyen_dong, danh_lai, nguon_pin) using tom_tat/trang_thai. "
      "2) Group identical wheels (do not repeat 0 RPM four times); only report pwm/encoder/raw when explicitly asked. "
      "3) Speak natural units (vong/phut, do, von), say 'chua co du lieu' for null, never read JSON keys, and never claim physical sensors or motor safety are verified.",
      telemetry);
  if(!tool){set(Error,"AI MCP tool failed");return;}
  esp_mcp_add_tool(chat.mcp,tool);
  esp_xiaozhi_chat_config_t cc{};
  cc.audio_type=ESP_XIAOZHI_CHAT_AUDIO_TYPE_OPUS;cc.audio_callback=receive;cc.event_callback=event;
  cc.has_mqtt_config=mqtt;cc.has_websocket_config=ws;cc.mcp_engine=chat.mcp;cc.owns_mcp_engine=true;
  if((ret=esp_xiaozhi_chat_init(&cc,&chat.handle))!=ESP_OK){ESP_LOGW(TAG,"chat init: %s",esp_err_to_name(ret));set(Error,"AI init failed");return;}
  chat.mcp=nullptr;
  if((ret=esp_xiaozhi_chat_start(chat.handle))!=ESP_OK){ESP_LOGW(TAG,"chat start: %s",esp_err_to_name(ret));set(Error,"AI connect failed");return;}
  chat.started=true;
  esp_xiaozhi_chat_audio_t params{};params.format="opus";params.sample_rate=16000;params.channels=1;params.frame_duration=60;
  if(!active()||(ret=esp_xiaozhi_chat_open_audio_channel(chat.handle,&params,nullptr,0))!=ESP_OK){ESP_LOGW(TAG,"open channel: %s",esp_err_to_name(ret));set(Error,"AI channel failed");return;}
  chat.opened=true;
  if(!active()){set(Idle,"Cancelled");return;}
  BoardAudio audio; Opus opus;
  appliedVol=targetVol.load();
  if(!audio.open(appliedVol)||!opus.open()){ESP_LOGW(TAG,"audio/opus open failed vol=%d",appliedVol);set(Error,"Audio init failed");return;}
  // Local mono 16 kHz; Opus decoder produces 16 kHz PCM irrespective of 16/24 kHz source.
  WorkBufGuard work;
  work.ptr=static_cast<WorkBuf*>(heap_caps_calloc(1,sizeof(WorkBuf),MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));
  if(!work.ptr) work.ptr=static_cast<WorkBuf*>(heap_caps_calloc(1,sizeof(WorkBuf),MALLOC_CAP_8BIT));
  if(!work.ptr){ESP_LOGW(TAG,"workbuf alloc failed");set(Error,"AI memory error");return;}
  uint8_t* pcm=work.ptr->pcm;
  uint8_t* encoded=work.ptr->encoded;
  int inBytes=0,outBytes=0;
  if(esp_opus_enc_get_frame_size(opus.enc,&inBytes,&outBytes)!=ESP_AUDIO_ERR_OK||inBytes!=1920||outBytes<=0||outBytes>int(sizeof(work.ptr->encoded))){set(Error,"Opus frame mismatch");return;}
  if(!active()){set(Idle,"Cancelled");return;}
  if((ret=esp_xiaozhi_chat_send_start_listening(chat.handle,ESP_XIAOZHI_CHAT_LISTENING_MODE_MANUAL))!=ESP_OK){ESP_LOGW(TAG,"start listen: %s",esp_err_to_name(ret));set(Error,"Listen failed");return;}
  record.store(true);set(Listen,"Listening... tap Stop");
  ESP_LOGI(TAG,"listening vol=%d inBytes=%d stackMin=%lu",appliedVol,inBytes,(unsigned long)uxTaskGetStackHighWaterMark(nullptr));
  uint32_t start=millis(), framesSent=0;
  int micPeak=0;
  while(active()&&record.load()&&!ttsStart.load()&&!chatError.load()&&uint32_t(millis()-start)<12000){
    if(!audio.read(pcm,inBytes)){chatError.store(true);break;}
    const auto* samples=reinterpret_cast<const int16_t*>(pcm);
    for(int i=0;i<inBytes/2;i++){int v=std::abs(int(samples[i]));if(v>micPeak)micPeak=v;}
    if(!active()||!record.load())break;
    esp_audio_enc_in_frame_t in{};in.buffer=pcm;in.len=inBytes;
    esp_audio_enc_out_frame_t out{};out.buffer=encoded;out.len=sizeof(work.ptr->encoded);
    if(esp_opus_enc_process(opus.enc,&in,&out)!=ESP_AUDIO_ERR_OK||!out.encoded_bytes||out.encoded_bytes>sizeof(work.ptr->encoded)){chatError.store(true);break;}
    if(!active()||!record.load())break;
    if(esp_xiaozhi_chat_send_audio_data(chat.handle,reinterpret_cast<char*>(encoded),out.encoded_bytes)!=ESP_OK){chatError.store(true);break;}
    framesSent++;
  }
  uint32_t listenMs=uint32_t(millis()-start);
  record.store(false);
  ESP_LOGI(TAG,"listen done frames=%lu ms=%lu peak=%d err=%d stackMin=%lu",(unsigned long)framesSent,(unsigned long)listenMs,micPeak,chatError.load()?1:0,(unsigned long)uxTaskGetStackHighWaterMark(nullptr));
  if(!active()){set(Idle,"Cancelled");return;}
  if(chatError.load()||(ret=esp_xiaozhi_chat_send_stop_listening(chat.handle))!=ESP_OK){ESP_LOGW(TAG,"stop listen fail: %s",esp_err_to_name(ret));set(Error,"Audio send failed");return;}
  set(Wait,"Waiting for AI...");
  start=millis();uint32_t stopSeen=0, decodedPackets=0;bool playing=false;
  while(active()&&!chatError.load()&&uint32_t(millis()-start)<60000){
    int wantVol=targetVol.load();
    if(wantVol!=appliedVol){if(audio.setVolume(wantVol))appliedVol=wantVol;}
    Packet& p=work.ptr->pkt;
    if(xQueueReceive(audioQueue,&p,pdMS_TO_TICKS(30))==pdTRUE){
      if(!active())break;
      esp_audio_dec_in_raw_t raw{};raw.buffer=p.data;raw.len=p.size;
      esp_audio_dec_out_frame_t out{};out.buffer=pcm;out.len=sizeof(work.ptr->pcm);
      esp_audio_dec_info_t di{};
      if(esp_opus_dec_decode(opus.dec,&raw,&out,&di)!=ESP_AUDIO_ERR_OK||!out.decoded_size||out.decoded_size>sizeof(work.ptr->pcm)){chatError.store(true);break;}
      if(!playing){audio.speaker(true);playing=true;set(Speak,"AI speaking...");}
      if(!audio.write(pcm,out.decoded_size)){chatError.store(true);break;}
      decodedPackets++;
    }
    if(ttsStop.load()){
      if(!stopSeen)stopSeen=millis();
      if(uxQueueMessagesWaiting(audioQueue)==0&&uint32_t(millis()-stopSeen)>300)break;
    }
    if(!ttsStart.load()&&!playing&&uint32_t(millis()-start)>20000)break;
  }
  audio.speaker(false);
  ESP_LOGI(TAG,"reply done rx=%lu drop=%lu dec=%lu tts=%d/%d err=%d vol=%d ms=%lu stackMin=%lu",(unsigned long)rxPackets.load(),(unsigned long)rxDropped.load(),(unsigned long)decodedPackets,ttsStart.load()?1:0,ttsStop.load()?1:0,chatError.load()?1:0,appliedVol,(unsigned long)uint32_t(millis()-start),(unsigned long)uxTaskGetStackHighWaterMark(nullptr));
  if(!active())set(Idle,"Cancelled");
  else if(chatError.load())set(Error,"AI audio error");
  else if(!playing||!ttsStop.load())set(Error,"AI reply incomplete");
  else set(Done,"AI ready");
}
void worker(void*){
  run();
  record.store(false);busy.store(false);
  vTaskDelete(nullptr);
}
}
void poll(bool visible,bool online,const Snapshot& snap){
  portENTER_CRITICAL(&mutex);latest=snap;portEXIT_CRITICAL(&mutex);
  bool permit=visible&&online&&snap.live;
  allowed.store(permit);
  if(!permit&&busy.load()){cancel.store(true);record.store(false);}
}
void tap(){
  if(busy.load()){
    if(state.load()==Listen)record.store(false);
    else {cancel.store(true);record.store(false);}
    return;
  }
  if(!allowed.load()){set(Offline,"AI needs LIVE + Wi-Fi");return;}
  if(!ensureAudioQueue()){set(Error,"AI memory error");return;}
  xQueueReset(audioQueue);cancel.store(false);record.store(false);ttsStart.store(false);ttsStop.store(false);chatError.store(false);
  rxPackets.store(0);rxDropped.store(0);
  busy.store(true);set(Connect,"Connecting AI...");
  if(xTaskCreate(worker,"hmi_ai",kWorkerStackBytes,nullptr,2,nullptr)!=pdPASS){busy.store(false);set(Error,"AI task failed");}
}
void stopRecording(){if(busy.load()&&state.load()==Listen)record.store(false);}
void cancelSession(){if(busy.load()){cancel.store(true);record.store(false);}}
bool isBusy(){return busy.load();}
bool isListening(){return busy.load()&&state.load()==Listen;}
void setVolume(int vol){targetVol.store(clampVol(vol));}
int volume(){return targetVol.load();}
void status(char* dst,size_t cap){
  if(!dst||!cap)return;
  portENTER_CRITICAL(&mutex);snprintf(dst,cap,"%s",message);portEXIT_CRITICAL(&mutex);
}
const char* button(){
  if(!busy.load())return "Talk";
  if(state.load()==Listen)return "Stop";
  return "Cancel";
}
}
