#include "VoiceAgent.h"
#include "BoardAudio.h"
#include <Arduino.h>
#include <WiFi.h>
#include <atomic>
#include <ctime>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_xiaozhi_chat.h"
#include "esp_xiaozhi_info.h"
#include "esp_xiaozhi_protocol.h"
#include "esp_opus_enc.h"
#include "esp_opus_dec.h"
namespace voice {
namespace {
enum State { Idle, Connect, Activate, Listen, Wait, Speak, Done, Error, Offline };
std::atomic<State> state{Idle};
std::atomic<bool> busy{false}, allowed{false}, cancel{false}, record{false};
std::atomic<bool> ttsStart{false}, ttsStop{false}, chatError{false};
portMUX_TYPE mutex=portMUX_INITIALIZER_UNLOCKED;
Snapshot latest{};
char message[48]="AI ready";
struct Packet { uint16_t size; uint8_t data[1500]; };
QueueHandle_t audioQueue=nullptr; // Created once; kept alive until reboot.
void set(State st,const char* msg){
  portENTER_CRITICAL(&mutex);
  snprintf(message,sizeof(message),"%s",msg);
  state.store(st);
  portEXIT_CRITICAL(&mutex);
}
bool active(){return allowed.load()&&!cancel.load();}
void receive(const uint8_t* data,int n,void*){
  if(!active()||!audioQueue||!data||n<=0||n>1500)return;
  Packet p{};p.size=uint16_t(n);memcpy(p.data,data,size_t(n));
  if(xQueueSend(audioQueue,&p,0)!=pdTRUE) chatError.store(true);
}
void event(esp_xiaozhi_chat_event_t e,void* d,void*){
  if(e==ESP_XIAOZHI_CHAT_EVENT_CHAT_ERROR)chatError.store(true);
  if(e==ESP_XIAOZHI_CHAT_EVENT_CHAT_TTS_STATE&&d){
    auto* t=static_cast<esp_xiaozhi_chat_tts_state_t*>(d);
    if(t->state==ESP_XIAOZHI_CHAT_TTS_STATE_START)ttsStart.store(true);
    if(t->state==ESP_XIAOZHI_CHAT_TTS_STATE_STOP)ttsStop.store(true);
  }
  // Intentionally ignore all remote system commands (including reboot).
}
esp_mcp_value_t telemetry(const esp_mcp_property_list_t*){
  if(!active())return esp_mcp_value_create_string("{\"vehicle_data\":null,\"reason\":\"session_closed\"}");
  Snapshot s;
  portENTER_CRITICAL(&mutex);s=latest;portEXIT_CRITICAL(&mutex);
  char json[1024];
  if(!format(s,millis(),json,sizeof(json)))return esp_mcp_value_create_bool(false);
  return esp_mcp_value_create_string(json);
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
void run(){
  // No background microphone or network bootstrap. Only explicit AI tap reaches here.
  if(!active()){set(Idle,"AI ready");return;}
  set(Connect,"Connecting AI...");
  // TLS needs a sane system clock; not displayed in HMI.
  if(time(nullptr)<1700000000){
    configTime(0,0,"pool.ntp.org","time.google.com");
    uint32_t begin=millis();
    while(active()&&time(nullptr)<1700000000&&uint32_t(millis()-begin)<10000) vTaskDelay(pdMS_TO_TICKS(100));
    if(time(nullptr)<1700000000){set(Error,"TLS clock unavailable");return;}
  }
  if(!active()){set(Idle,"Cancelled");return;}
  esp_xiaozhi_protocol_capabilities_t caps{};caps.mcp=true;caps.mcp_20260728=true;caps.udp_probe=true;
  if(esp_xiaozhi_protocol_set_capabilities(&caps)!=ESP_OK){set(Error,"AI capability error");return;}
  esp_xiaozhi_chat_info_t info{};
  esp_xiaozhi_chat_bootstrap_config_t boot{};boot.url="https://api.tenclass.net/xiaozhi/ota/";boot.language="vi-VN";
  auto ret=esp_xiaozhi_chat_get_info_with_config(&info,&boot);
  bool mqtt=info.has_mqtt_config, ws=info.has_websocket_config;
  bool activation=info.has_activation_code||info.has_activation_challenge;
  if(ret==ESP_OK&&activation){
    // One activation request; if pending show the server-issued code locally and allow retry.
    ret=active()?esp_xiaozhi_chat_activate(&info,&boot):ESP_ERR_INVALID_STATE;
    if(ret!=ESP_OK){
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
  if(ret!=ESP_OK||activation||(!mqtt&&!ws)){set(Error,"AI bootstrap failed");return;}
  Chat chat;
  if(esp_mcp_create(&chat.mcp)!=ESP_OK){set(Error,"AI MCP init failed");return;}
  auto* tool=esp_mcp_tool_create("self.vehicle.read_telemetry","Read STM32 H1 telemetry. Wheels LU LD RU RD; steering left right. Null means unavailable. Values are not proof of physical sensors or safe operation.",telemetry);
  if(!tool){set(Error,"AI MCP tool failed");return;}
  esp_mcp_add_tool(chat.mcp,tool);
  esp_xiaozhi_chat_config_t cc{};
  cc.audio_type=ESP_XIAOZHI_CHAT_AUDIO_TYPE_OPUS;cc.audio_callback=receive;cc.event_callback=event;
  cc.has_mqtt_config=mqtt;cc.has_websocket_config=ws;cc.mcp_engine=chat.mcp;cc.owns_mcp_engine=true;
  if(esp_xiaozhi_chat_init(&cc,&chat.handle)!=ESP_OK){set(Error,"AI init failed");return;}
  chat.mcp=nullptr;
  if(esp_xiaozhi_chat_start(chat.handle)!=ESP_OK){set(Error,"AI connect failed");return;}
  chat.started=true;
  esp_xiaozhi_chat_audio_t params{};params.format="opus";params.sample_rate=16000;params.channels=1;params.frame_duration=60;
  if(!active()||esp_xiaozhi_chat_open_audio_channel(chat.handle,&params,nullptr,0)!=ESP_OK){set(Error,"AI channel failed");return;}
  chat.opened=true;
  if(!active()){set(Idle,"Cancelled");return;}
  BoardAudio audio; Opus opus;
  if(!audio.open()||!opus.open()){set(Error,"Audio init failed");return;}
  // Local mono 16 kHz; Opus decoder produces 16 kHz PCM irrespective of 16/24 kHz source.
  int inBytes=0,outBytes=0;
  alignas(4) uint8_t pcm[3840]{}, encoded[1500]{};
  if(esp_opus_enc_get_frame_size(opus.enc,&inBytes,&outBytes)!=ESP_AUDIO_ERR_OK||inBytes!=1920||outBytes<=0||outBytes>int(sizeof(encoded))){set(Error,"Opus frame mismatch");return;}
  if(!active()){set(Idle,"Cancelled");return;}
  if(esp_xiaozhi_chat_send_start_listening(chat.handle,ESP_XIAOZHI_CHAT_LISTENING_MODE_MANUAL)!=ESP_OK){set(Error,"Listen failed");return;}
  record.store(true);set(Listen,"Listening... tap Stop");
  uint32_t start=millis();
  while(active()&&record.load()&&!ttsStart.load()&&!chatError.load()&&uint32_t(millis()-start)<12000){
    if(!audio.read(pcm,inBytes)){chatError.store(true);break;}
    if(!active()||!record.load())break;
    esp_audio_enc_in_frame_t in{};in.buffer=pcm;in.len=inBytes;
    esp_audio_enc_out_frame_t out{};out.buffer=encoded;out.len=sizeof(encoded);
    if(esp_opus_enc_process(opus.enc,&in,&out)!=ESP_AUDIO_ERR_OK||!out.encoded_bytes||out.encoded_bytes>sizeof(encoded)){chatError.store(true);break;}
    if(!active()||!record.load())break;
    if(esp_xiaozhi_chat_send_audio_data(chat.handle,reinterpret_cast<char*>(encoded),out.encoded_bytes)!=ESP_OK){chatError.store(true);break;}
  }
  record.store(false);
  if(!active()){set(Idle,"Cancelled");return;}
  if(chatError.load()||esp_xiaozhi_chat_send_stop_listening(chat.handle)!=ESP_OK){set(Error,"Audio send failed");return;}
  set(Wait,"Waiting for AI...");
  start=millis();uint32_t stopSeen=0;bool playing=false;
  while(active()&&!chatError.load()&&uint32_t(millis()-start)<60000){
    Packet p{};
    if(xQueueReceive(audioQueue,&p,pdMS_TO_TICKS(30))==pdTRUE){
      if(!active())break;
      esp_audio_dec_in_raw_t raw{};raw.buffer=p.data;raw.len=p.size;
      esp_audio_dec_out_frame_t out{};out.buffer=pcm;out.len=sizeof(pcm);
      esp_audio_dec_info_t di{};
      if(esp_opus_dec_decode(opus.dec,&raw,&out,&di)!=ESP_AUDIO_ERR_OK||!out.decoded_size||out.decoded_size>sizeof(pcm)){chatError.store(true);break;}
      if(!playing){audio.speaker(true);playing=true;set(Speak,"AI speaking...");}
      if(!audio.write(pcm,out.decoded_size)){chatError.store(true);break;}
    }
    if(ttsStop.load()){
      if(!stopSeen)stopSeen=millis();
      if(uxQueueMessagesWaiting(audioQueue)==0&&uint32_t(millis()-stopSeen)>300)break;
    }
    if(!ttsStart.load()&&!playing&&uint32_t(millis()-start)>20000)break;
  }
  audio.speaker(false);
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
  if(!audioQueue)audioQueue=xQueueCreate(12,sizeof(Packet));
  if(!audioQueue){set(Error,"AI memory error");return;}
  xQueueReset(audioQueue);cancel.store(false);record.store(false);ttsStart.store(false);ttsStop.store(false);chatError.store(false);
  busy.store(true);set(Connect,"Connecting AI...");
  if(xTaskCreate(worker,"hmi_ai",20480,nullptr,2,nullptr)!=pdPASS){busy.store(false);set(Error,"AI task failed");}
}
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
