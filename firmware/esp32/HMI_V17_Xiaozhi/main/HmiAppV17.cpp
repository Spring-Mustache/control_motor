#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "HmiModel.h"
#include "HmiApp.h"
#include "UiText.h"
#include "VoiceAgent.h" // imports frozen Telemetry.h under its scoped diagnostic
#include "I2cLock.h"
#include "LiveData.h"
#include <WiFi.h>
#include <esp_timer.h>
#include <Preferences.h>
#if __has_include("hmi_fw_build_id.h")
#include "hmi_fw_build_id.h"
#endif
#ifndef HMI_FW_GIT_SHA
#define HMI_FW_GIT_SHA "unknown"
#endif
// V1.7 candidate: H1 stays read-only; voice task owns audio only.
constexpr int TFT_CS=10,TFT_DC=46,TFT_SCK=12,TFT_MOSI=11,TFT_MISO=13,TFT_BL=45;
constexpr int TP_SDA=16,TP_SCL=15,TP_RST=18,TP_INT=17,AMP_EN=1;
constexpr uint8_t TP_ADDR=0x38;
constexpr bool REVERSE_TOUCH=false; // Change only after four-corner test.
constexpr bool INVERT_LCD=true; // Confirm on actual panel, set false if colors look negative.
Adafruit_ILI9341 tft(&SPI,TFT_DC,TFT_CS,-1);
GFXcanvas16 ui(320,240);
hmi::State nav;
constexpr uint16_t rgb(uint8_t r,uint8_t g,uint8_t b){return uint16_t((r&248)<<8 | (g&252)<<3 | b>>3);}
constexpr uint16_t BG=rgb(11,18,32),PANEL=rgb(24,38,58),EDGE=rgb(41,65,95),FG=rgb(238,245,255),MUTED=rgb(153,170,193),BLUE=rgb(147,197,253),GREEN=rgb(110,231,183),ACCENT=rgb(37,99,235);
enum Mode {Live,UsbTest}; Mode mode=Live;
tele::Receiver uartRx,usbRx;
uint32_t lastDraw=0,wifiSince=0; bool wifiWas=false,wifiEver=false,wifiEnabled=false;
char uptimeText[48]="00:00:00";
Preferences prefs; bool prefsReady=false,saveOk=true;
String ssid,pass; uint8_t brightness=100, speakerVol=80;
constexpr uint16_t RED=rgb(248,113,113), AMBER=rgb(251,191,36);
uint16_t statusColor(const hmi::Module& m){if(!strcmp(m.status,"Mất kết nối")||!strcmp(m.status,"Lỗi thiết bị"))return RED;if(!strcmp(m.status,"Không hợp lệ")||!strcmp(m.status,"Thiếu dữ liệu")||!strcmp(m.status,"Cảnh báo")||!strcmp(m.status,"Dữ liệu thử"))return AMBER;return m.good?GREEN:MUTED;}
void applyBrightness(){analogWrite(TFT_BL,(brightness*255)/100);}
void setSpeakerVol(int vol,bool persist=true){if(vol<0)vol=0;if(vol>100)vol=100;speakerVol=uint8_t(vol);voice::setVolume(speakerVol);if(prefsReady&&persist)saveOk=(prefs.putUChar("vol",speakerVol)==1)&&saveOk;}
void setWifi(bool enabled,bool persist=true){wifiEnabled=enabled;wifiWas=false;wifiEver=false;WiFi.persistent(false);if(!enabled||ssid.length()==0){WiFi.disconnect(true,false);WiFi.mode(WIFI_OFF);}else{WiFi.mode(WIFI_STA);WiFi.setSleep(false);WiFi.setAutoReconnect(true);WiFi.begin(ssid.c_str(),pass.c_str());}if(prefsReady&&persist)saveOk=(prefs.putBool("wifi",enabled)==1)&&saveOk;}
const char* modeName(){return mode==UsbTest?"USB TEST":"LIVE";}
const fontui::Font& font(uint8_t size){return size==2?fontui::large:size==3?fontui::medium:fontui::small;}
void txt(int x,int y,const char* s,uint16_t c=FG,uint8_t size=1,int limit=320){fontui::draw(ui,font(size),x,y,s,c,limit);}
void fit(int x,int y,int w,const char* s,uint16_t c=FG,uint8_t size=1){if(fontui::width(font(size),s)>w)size=1;txt(x,y,s,c,size,w);}
void centered(int x,int y,int w,const char* s,uint16_t c=FG,uint8_t size=1){if(fontui::width(font(size),s)>w)size=1;int n=fontui::width(font(size),s);txt(x+(w-n>0?(w-n)/2:0),y,s,c,size,w);}
void updateData(){using namespace hmi;uint32_t now=millis();uint64_t ms=uint64_t(esp_timer_get_time())/1000;auto& rx=mode==UsbTest?usbRx:uartRx;bool fresh=rx.fresh(now);live::values(rx.frame,fresh,mode==UsbTest,rx.seen);live::duration(uptimeText,ms/1000);live::put(sysData[2],"%s",uptimeText);live::put(uptimeVal,"%s",uptimeText);live::put(uptimeData[0],"%s",uptimeText);live::status(overview[5],"Cục bộ",true);
 bool u=uartRx.fresh(now);live::status(links[0],live::dataStatus(u,u,uartRx.seen,false),u);live::put(uartVal,"%s",u?"Có dữ liệu":"--");live::put(uartData[2],"%lu",(unsigned long)uartRx.ok);live::put(uartData[3],"%lu",(unsigned long)uartRx.crcBad);live::put(uartData[4],"%lu",(unsigned long)uartRx.bad);if(u)live::duration(uartData[5],uint32_t(now-uartRx.since)/1000);else live::put(uartData[5],"--");if(uartRx.seen)live::put(uartData[6],"%lu ms",(unsigned long)uint32_t(now-uartRx.last));else live::put(uartData[6],"--");live::put(uptimeData[1],"%s",uartData[5]);
 bool connected=wifiEnabled&&WiFi.status()==WL_CONNECTED;if(connected&&!wifiWas)wifiSince=now;wifiWas=connected;if(connected)wifiEver=true;const char* ws=!wifiEnabled?"Đã tắt":connected?"Đã kết nối":ssid.length()==0?"Chưa cấu hình":wifiEver?"Mất kết nối":"Chưa kết nối";live::status(links[2],ws,connected);live::put(wifiVal,"%s",connected?"Online":"--");if(connected){live::put(wifiData[0],"%ld dBm",(long)WiFi.RSSI());live::duration(wifiData[1],uint32_t(now-wifiSince)/1000);live::put(wifiData[2],"%s",WiFi.localIP().toString().c_str());}else for(int i=0;i<3;i++)live::put(wifiData[i],"--");live::put(uptimeData[2],"%s",wifiData[1]);
 for(int i=0;i<2;i++){Mode m=i==0?Live:UsbTest;live::put(settingValues[i],"%s",mode==m?"Đang dùng":"Chọn");live::status(settings[i],mode==m?"Đang dùng":"Chạm để chọn",mode==m);}live::put(settingValues[2],"%s",wifiEnabled?"Bật":"Tắt");live::status(settings[2],ws,connected);live::put(settingValues[3],"%u%%",unsigned(brightness));live::status(settings[3],"Chạm để đổi",true);live::put(settingValues[4],"V1.7-alpha");live::status(settings[4],"Thông tin",true);live::put(infoData[1],"%lu KiB",(unsigned long)(ESP.getFreeHeap()/1024));live::put(infoData[2],"%lu KiB",(unsigned long)(ESP.getFreePsram()/1024));live::put(infoData[3],"%s",prefsReady&&saveOk?"NVS":"Chưa lưu");
}
void setMode(Mode m){mode=m;if(m==UsbTest)usbRx=tele::Receiver{};}
bool settingTap(int x,int y){if(nav.ai||nav.detail||nav.page!=7)return false;for(int i=0;i<5;i++)if(hmi::settingsRect(i).has(x,y)){switch(i){case 0:setMode(Live);break;case 1:setMode(UsbTest);break;case 2:setWifi(!wifiEnabled);break;case 3:brightness=brightness>=100?25:brightness+25;applyBrightness();if(prefsReady)saveOk=(prefs.putUChar("bright",brightness)==1)&&saveOk;break;case 4:nav.open(hmi::deviceInfo);break;}return true;}return false;}
void panel(hmi::Rect r,uint16_t c=PANEL){ui.fillRoundRect(r.x,r.y,r.w,r.h,6,c);ui.drawRoundRect(r.x,r.y,r.w,r.h,6,EDGE);}
void button(hmi::Rect r,const char* s,uint16_t c=PANEL){panel(r,c);centered(r.x,r.y+(r.h-13)/2,r.w,s);}
void top(){using namespace hmi;auto& source=mode==UsbTest?usbRx:uartRx;bool fresh=source.fresh(millis());uint16_t color=mode==UsbTest?(fresh?AMBER:source.seen?RED:MUTED):statusColor(links[0]);const char* label=mode==UsbTest?(fresh?"USB có dữ liệu thử":source.seen?"USB mất kết nối":"USB chưa kết nối"):(fresh?"STM32 có dữ liệu":source.seen?"STM32 mất kết nối":"STM32 chưa kết nối");ui.fillCircle(10,10,3,color);fit(18,1,208,label,color,3);txt(8,21,"Uptime",MUTED);fit(55,21,168,uptimeText,MUTED);fit(240,2,74,b1Val,power[0].good?BLUE:MUTED,3);fit(220,21,94,wifiWas?"Wi-Fi Online":wifiEnabled?"Wi-Fi bật":"Wi-Fi tắt",wifiWas?GREEN:MUTED);ui.drawFastHLine(8,36,304,EDGE);}
void bottom(){using namespace hmi;ui.drawFastHLine(8,208,304,EDGE);button(navRects[0],"Home");button(navRects[1],"Quay lại");button(navRects[2],nav.ai?"HMI":"AI",ACCENT);button(navRects[3],"Lỗi");button(navRects[4],"Cài đặt");}
void title(const char* s){fit(8,40,250,s,FG,3);}
void tile(hmi::Rect r,const hmi::Module& m){panel(r);fit(r.x+5,r.y+4,r.w-12,m.name,MUTED);ui.fillCircle(r.x+r.w-6,r.y+7,2,statusColor(m));fit(r.x+5,r.y+15,r.w-10,m.value,m.good?BLUE:MUTED,3);fit(r.x+5,r.y+35,r.w-10,m.status,statusColor(m));}
void wheel(int x,int y){ui.fillRoundRect(x,y,14,26,3,rgb(104,125,146));ui.drawRoundRect(x,y,14,26,3,MUTED);for(int i=6;i<22;i+=7)ui.drawFastHLine(x+3,y+i,8,EDGE);}
void driveView(){for(int i=0;i<4;i++)tile(hmi::motorRects[i],hmi::drive[i]);centered(105,60,110,"ĐẦU XE",MUTED);ui.fillTriangle(160,74,155,80,165,80,MUTED);ui.fillRoundRect(128,81,64,65,8,PANEL);ui.drawRoundRect(128,81,64,65,8,EDGE);ui.fillRoundRect(142,87,36,53,4,rgb(40,68,94));ui.drawFastHLine(119,94,82,MUTED);ui.drawFastHLine(119,132,82,MUTED);wheel(117,82);wheel(189,82);wheel(117,120);wheel(189,120);ui.drawFastVLine(160,91,47,EDGE);centered(132,109,56,"HỆ LÁI",MUTED);centered(132,121,56,"TL / TR",hmi::steering[0].good&&hmi::steering[1].good?BLUE:MUTED);for(int i=0;i<2;i++){auto r=hmi::steerRects[i];panel(r);centered(r.x,r.y+4,r.w,i?"TR":"TL",MUTED);centered(r.x,r.y+13,r.w,hmi::steering[i].value,hmi::steering[i].good?BLUE:MUTED);ui.fillCircle(r.x+r.w-5,r.y+5,2,statusColor(hmi::steering[i]));}}
void pagination(){txt(15,188,"<",MUTED,3);txt(295,188,">",MUTED,3);for(int i=0;i<hmi::tabCount;i++){int x=88+24*i;if(i==nav.page)ui.fillRoundRect(x-6,196,12,5,2,BLUE);else ui.fillCircle(x,198,2,MUTED);}}
void fields(bool read){unsigned n=read?nav.readCount():nav.detail->count;for(unsigned j=0;j<5&&j+nav.offset<n;j++){hmi::Field f=read?nav.readField(j+nav.offset):nav.detail->fields[j+nav.offset];int y=62+23*j;panel({111,int16_t(y),201,21});int w=fontui::width(font(1),f.value);int valueW=w>105?105:w;fit(117,y+3,184-valueW,f.key,MUTED);fit(306-valueW,y+3,valueW,f.value,FG);}if(n>5){button({268,180,44,24},"Thêm");txt(113,184,"Vuốt dọc",MUTED);}}
void detailView(){txt(8,40,"<",MUTED,3);fit(37,40,220,nav.detail->name,FG,3);panel({8,62,96,110});centered(8,69,96,"CHI TIẾT",MUTED);centered(8,93,96,nav.detail->value,nav.detail->good?BLUE:MUTED,2);centered(8,125,96,nav.detail->status,statusColor(*nav.detail));centered(8,145,96,modeName(),MUTED);fields(false);button({8,180,96,24},"AI đọc");}
void aiView(){title("AI - Xiaozhi");ui.fillCircle(55,111,36,EDGE);ui.fillRoundRect(31,89,48,42,12,BLUE);ui.fillRoundRect(41,101,6,11,3,BG);ui.fillRoundRect(63,101,6,11,3,BG);ui.drawLine(47,120,55,124,BG);ui.drawLine(55,124,63,120,BG);if(nav.reading){fields(true);centered(8,151,96,nav.detail?(nav.detail->good?nav.detail->value:nav.detail->status):hmi::tabs[nav.page].name,BLUE);}else{txt(115,72,"Xin chào, Cộng sự!");txt(115,94,"Chọn Đọc để xem");txt(115,111,"thông số đang mở.");txt(115,141,"Talk: Xiaozhi",MUTED);}button({8,180,96,24},"Đọc");button({111,180,112,24},voice::button(),ACCENT);char status[48];voice::status(status,sizeof(status));if(nav.reading)fit(8,165,96,status,MUTED);else fit(111,165,201,status,MUTED);}
void render(){updateData();ui.fillScreen(BG);top();if(nav.ai)aiView();else if(nav.detail)detailView();else{title(hmi::tabs[nav.page].name);if(nav.page==1)driveView();else for(int i=0;i<hmi::tabs[nav.page].count;i++)tile(nav.page==7?hmi::settingsRect(i):hmi::tileRect(i),hmi::tabs[nav.page].modules[i]);pagination();}panel({256,40,56,19},mode!=Live?rgb(100,65,10):PANEL);centered(256,42,56,modeName(),mode!=Live?rgb(255,220,130):BLUE);bottom();tft.drawRGBBitmap(0,0,ui.getBuffer(),320,240);lastDraw=millis();}
#if ARDUINO_USB_CDC_ON_BOOT
bool usbCommand(char* s){
  if(!strcmp(s,"LIVE")){setMode(Live);return true;}
  if(!strcmp(s,"USB")){setMode(UsbTest);return true;}
  if(!strncmp(s,"H1,",3)){if(mode==UsbTest)usbRx.accept(s,millis());return false;}
  if(!strcmp(s,"WIFI OFF")){setWifi(false);return true;}
  if(!strcmp(s,"WIFI ON")){setWifi(true);return true;}
  if(!strcmp(s,"WIFI FORGET")){setWifi(false);ssid="";pass="";if(prefsReady){prefs.remove("network");saveOk=!prefs.isKey("network")&&prefs.getBool("wifi",true)==false;}return true;}
  if(!strncmp(s,"WIFI ",5)){char* secret=strchr(s+5,'|');if(!secret)return false;*secret++=0;size_t n=strlen(s+5),k=strlen(secret);if(!n||n>32||k>64)return false;ssid=s+5;pass=secret;if(prefsReady){String network=ssid+"|"+pass;saveOk=prefs.putString("network",network)==network.length()&&prefs.getString("network","")==network;}setWifi(true);return true;}
  if(!strcmp(s,"DIAG")){
    bool connected=wifiEnabled&&WiFi.status()==WL_CONNECTED;
    String ip=connected?WiFi.localIP().toString():String("--");
    char st[48];voice::status(st,sizeof(st));
    Serial.printf("DIAG fw=%.12s sha=%s mode=%s ai=%d wifi_cfg=%d wifi_en=%d wifi_ok=%d rssi=%ld ip=%s vol=%u uart_fresh=%d uart_ok=%lu uart_bad=%lu ai_btn=%s ai_msg=\"%s\" heap=%lu psram=%lu\n",
      HMI_FW_GIT_SHA,HMI_FW_GIT_SHA,modeName(),nav.ai?1:0,ssid.length()?1:0,wifiEnabled?1:0,connected?1:0,connected?(long)WiFi.RSSI():0L,ip.c_str(),
      unsigned(speakerVol),uartRx.fresh(millis())?1:0,(unsigned long)uartRx.ok,(unsigned long)uartRx.bad,voice::button(),st,(unsigned long)ESP.getFreeHeap(),(unsigned long)ESP.getFreePsram());
    return false;
  }
  if(!strncmp(s,"VOL ",4)){
    char* end=nullptr;long v=strtol(s+4,&end,10);
    if(end==s+4||*end!=0||v<0||v>100){Serial.println("VOL err (0..100)");return false;}
    setSpeakerVol(int(v),true);Serial.printf("VOL=%u\n",unsigned(speakerVol));return false;
  }
  if(!strcmp(s,"AI")){nav.ai=true;nav.reading=false;return true;}
  if(!strcmp(s,"HOME")){nav.ai=false;nav.detail=nullptr;nav.page=0;return true;}
  if(!strcmp(s,"TALK")){
    bool connected=wifiEnabled&&WiFi.status()==WL_CONNECTED;
    if(mode!=Live||!connected){Serial.println("TALK blocked (needs LIVE + Wi-Fi Online)");return false;}
    nav.ai=true;nav.reading=false;
    voice::poll(true,true,{uartRx.frame,uartRx.last,uartRx.seen,true});
    if(voice::isBusy()){Serial.println("TALK busy");return true;}
    voice::tap();Serial.println("TALK ok");return true;
  }
  if(!strcmp(s,"STOP")){
    if(voice::isListening()){voice::stopRecording();Serial.println("STOP ok");}
    else Serial.println("STOP idle");
    return true;
  }
  if(!strcmp(s,"CANCEL")){voice::cancelSession();Serial.println("CANCEL ok");return true;}
  return false;
}
bool pollUsb(){static char buf[256];static size_t n=0;static bool over=false;bool dirty=false;for(int i=0;i<512&&Serial.available();i++){char c=Serial.read();if(c=='\r')continue;if(c=='\n'){if(!over&&n){buf[n]=0;if(usbCommand(buf))dirty=true;}memset(buf,0,sizeof(buf));n=0;over=false;}else if(!over){if(n<sizeof(buf)-1)buf[n++]=c;else over=true;}}return dirty;}
#endif
// FT6336G register 0x02: touch count followed by first point XH XL YH YL.
enum class TouchResult{Up,Down,Error};
TouchResult sample(hmi::Point& point){board_i2c::Guard lock(10);if(!lock.locked())return TouchResult::Error;Wire.beginTransmission(TP_ADDR);Wire.write(uint8_t(0x02));if(Wire.endTransmission(false)!=0)return TouchResult::Error;if(Wire.requestFrom(TP_ADDR,uint8_t(5))!=5){while(Wire.available())Wire.read();return TouchResult::Error;}uint8_t n=Wire.read()&0x0f,xh=Wire.read(),xl=Wire.read(),yh=Wire.read(),yl=Wire.read();if(n==0)return TouchResult::Up;if(n!=1)return TouchResult::Error;int x=((xh&0xf)<<8)|xl,y=((yh&0xf)<<8)|yl;if(x>=240||y>=320)return TouchResult::Error;point=hmi::landscape(x,y,REVERSE_TOUCH);return TouchResult::Down;}
void hmiSetup(){
board_i2c::init();
prefsReady=prefs.begin("hmi15",false);if(prefsReady){brightness=prefs.getUChar("bright",100);if(brightness<25||brightness>100||brightness%25)brightness=100;uint8_t v=prefs.getUChar("vol",80);speakerVol=v<=100?v:80;String network=prefs.getString("network","");int sep=network.indexOf('|');if(sep>0){ssid=network.substring(0,sep);pass=network.substring(sep+1);}wifiEnabled=prefs.getBool("wifi",false);}
voice::setVolume(speakerVol);
#if ARDUINO_USB_CDC_ON_BOOT
Serial.begin(115200);
#endif
Serial0.setRxBufferSize(4096);Serial0.begin(115200,SERIAL_8N1,44,43);
pinMode(AMP_EN,OUTPUT);digitalWrite(AMP_EN,HIGH); // active-low amplifier, keep muted
pinMode(TFT_BL,OUTPUT);digitalWrite(TFT_BL,LOW);SPI.begin(TFT_SCK,TFT_MISO,TFT_MOSI,TFT_CS);tft.begin(27000000);tft.setRotation(1);tft.invertDisplay(INVERT_LCD);ui.setTextWrap(false);if(!ui.getBuffer()){tft.fillScreen(0);tft.setCursor(0,0);tft.setTextColor(0xffff);tft.print("Canvas allocation failed");digitalWrite(TFT_BL,HIGH);return;}pinMode(TP_RST,OUTPUT);digitalWrite(TP_RST,LOW);delay(10);digitalWrite(TP_RST,HIGH);delay(150);pinMode(TP_INT,INPUT);Wire.begin(TP_SDA,TP_SCL,100000);Wire.setTimeOut(20);render();applyBrightness();setWifi(wifiEnabled,false);}
void hmiLoop(){if(!ui.getBuffer()){delay(100);return;}uint32_t now=millis();for(int i=0;i<2048&&Serial0.available();i++)uartRx.feed(char(Serial0.read()),now);
bool dirty=false;
#if ARDUINO_USB_CDC_ON_BOOT
if(pollUsb())dirty=true;
#endif
static bool down=false;static hmi::Point start{},last{};static uint32_t lastValid=0;hmi::Point p{};auto result=sample(p);now=millis();if(result==TouchResult::Down){lastValid=now;if(!down){down=true;start=p;}last=p;}else if(result==TouchResult::Up&&down){down=false;if(uint32_t(now-lastValid)<200){int dx=last.x-start.x,dy=last.y-start.y;if(start.x>=256&&start.y>=40&&start.y<59&&last.x>=256&&last.y>=40&&last.y<59&&abs(dx)<15&&abs(dy)<15){nav.go(7);dirty=true;}else if(abs(dx)<15&&abs(dy)<15&&nav.ai&&hmi::Rect{111,180,112,24}.has(start.x,start.y)&&hmi::Rect{111,180,112,24}.has(last.x,last.y)){voice::poll(nav.ai,wifiEnabled&&WiFi.status()==WL_CONNECTED,{uartRx.frame,uartRx.last,uartRx.seen,mode==Live});voice::tap();dirty=true;}else if(abs(dx)<15&&abs(dy)<15&&settingTap(last.x,last.y))dirty=true;else dirty=nav.gesture(start.x,start.y,last.x,last.y);}}else if(result==TouchResult::Error){down=false;}voice::poll(nav.ai,wifiEnabled&&WiFi.status()==WL_CONNECTED,{uartRx.frame,uartRx.last,uartRx.seen,mode==Live});if(dirty||uint32_t(now-lastDraw)>=200)render();delay(10);}
