#pragma once
#include <stdint.h>
#include <stddef.h>
namespace hmi {
struct Field { const char* key; const char* value; };
struct Module { const char* name; const char* value; const Field* fields; uint8_t count; int8_t target; bool good; const char* status; };
extern char sysVal[48];
extern char sysData[4][48];
extern Field sysFields[4];
extern char link1Val[48];
extern char link2Val[48];
extern char link3Val[48];
extern char link4Val[48];
extern char uptimeVal[48];
extern char uptimeData[3][48];
extern Field uptimeFields[3];
extern Module overview[6];
extern char luVal[48];
extern char luData[5][48];
extern Field luFields[5];
extern char ldVal[48];
extern char ldData[5][48];
extern Field ldFields[5];
extern char ruVal[48];
extern char ruData[5][48];
extern Field ruFields[5];
extern char rdVal[48];
extern char rdData[5][48];
extern Field rdFields[5];
extern Module drive[4];
extern char tlVal[48];
extern char tlData[5][48];
extern Field tlFields[5];
extern char trVal[48];
extern char trData[5][48];
extern Field trFields[5];
extern char alVal[48];
extern char alData[3][48];
extern Field alFields[3];
extern char arVal[48];
extern char arData[3][48];
extern Field arFields[3];
extern Module steering[4];
extern char hokVal[48];
extern char hokData[3][48];
extern Field hokFields[3];
extern char s1Val[48];
extern char s1Data[3][48];
extern Field s1Fields[3];
extern char s2Val[48];
extern char s2Data[3][48];
extern Field s2Fields[3];
extern char imuVal[48];
extern char imuData[3][48];
extern Field imuFields[3];
extern char rtkVal[48];
extern char rtkData[3][48];
extern Field rtkFields[3];
extern Module sensors[5];
extern char b1Val[48];
extern char b1Data[4][48];
extern Field b1Fields[4];
extern char b2Val[48];
extern char b2Data[4][48];
extern Field b2Fields[4];
extern char inaVal[48];
extern char inaData[4][48];
extern Field inaFields[4];
extern Module power[3];
extern char uartVal[48];
extern char uartData[7][48];
extern Field uartFields[7];
extern char ethVal[48];
extern char ethData[3][48];
extern Field ethFields[3];
extern char wifiVal[48];
extern char wifiData[3][48];
extern Field wifiFields[3];
extern char ps2Val[48];
extern char ps2Data[1][48];
extern Field ps2Fields[1];
extern char vcVal[48];
extern char vcData[2][48];
extern Field vcFields[2];
extern Module links[5];
extern Module settings[5];
extern Module deviceInfo;
extern char settingValues[5][48], infoVal[48], infoData[6][48];
extern char safeVal[48];
extern char safeData[3][48];
extern Field safeFields[3];
extern char logsVal[48];
extern char logsData[1][48];
extern Field logsFields[1];
extern Module alerts[2];
struct Tab { const char* name; Module* modules; uint8_t count; };
extern const Tab tabs[8];
constexpr int tabCount=8;
struct Rect { int16_t x,y,w,h; bool has(int a,int b) const {return a>=x && a<x+w && b>=y && b<y+h;} };
static constexpr Rect motorRects[]={{8,62,88,51},{8,119,88,51},{224,62,88,51},{224,119,88,51}};
static constexpr Rect steerRects[]={{105,153,54,28},{161,153,54,28}};
inline Rect settingsRect(int i) { return i<2?Rect{int16_t(8+153*i),63,151,52}:Rect{int16_t(8+103*(i-2)),121,98,52}; }
static constexpr Rect navRects[]={{8,212,40,23},{50,212,62,23},{114,211,108,25},{224,212,48,23},{274,212,38,23}};
inline Rect tileRect(int i) { return {int16_t(8+(i%3)*103),int16_t(63+(i/3)*58),98,52}; }
struct Point {int16_t x,y;};
// Native touch coordinates (240x320) to landscape. Confirm against hardware corners.
inline Point landscape(int x,int y,bool reverse=false) { return reverse?Point{int16_t(319-y),int16_t(x)}:Point{int16_t(y),int16_t(239-x)}; }
class State {
public:
 int page=1; const Module* detail=nullptr; bool ai=false, reading=false; uint8_t offset=0;
 void go(int p){page=(p%tabCount+tabCount)%tabCount;detail=nullptr;ai=false;reading=false;offset=0;}
 void open(const Module& m){if(m.target>=0){go(m.target);return;}detail=&m;ai=false;reading=false;offset=0;}
 void toggleAI(){ai=!ai;reading=false;offset=0;}
 void read(){ai=true;reading=true;offset=0;}
 void back(){if(ai){ai=false;reading=false;offset=0;}else if(detail){detail=nullptr;offset=0;}else go(page-1);}
 unsigned readCount() const {return detail?detail->count+1:unsigned(tabs[page].count+(page==1?2:0));}
 Field readField(unsigned i) const {if(detail){if(i==0)return {"Trạng thái",detail->status};return i<=detail->count?detail->fields[i-1]:Field{"",""};}if(page==1&&i>=4&&i<6)return {steering[i-4].name,steering[i-4].good?steering[i-4].value:steering[i-4].status};if(i<tabs[page].count){const auto& m=tabs[page].modules[i];return {m.name,m.good?m.value:m.status};}return {"",""};}
 void scroll(int delta){unsigned count=ai?(reading?readCount():0):(detail?detail->count:0);int limit=count>5?int(count)-5:0;int next=int(offset)+delta;offset=uint8_t(next<0?0:next>limit?limit:next);}
 bool gesture(int x0,int y0,int x,int y){int dx=x-x0,dy=y-y0;int ax=dx<0?-dx:dx,ay=dy<0?-dy:dy;if(y0>=40&&y0<192&&y>=40&&y<192){if(!ai&&!detail&&ax>=35&&ax>ay*1.4){go(page+(dx<0?1:-1));return true;}if((ai||detail)&&ay>=25&&ay>ax*1.4){scroll(dy<0?1:-1);return true;}}if(ax>14||ay>14)return false;return tap(x,y);}
 bool tap(int x,int y){if(x<0||x>=320||y<0||y>=240)return false;
  if(y<38){if(x<104)open(overview[5]);else if(x<224)go(5);else go(4);return true;}
  if(y>=209){for(int i=0;i<5;i++)if(navRects[i].has(x,y)){switch(i){case 0:go(0);break;case 1:back();break;case 2:toggleAI();break;case 3:go(6);break;case 4:go(7);break;}return true;}return false;}
  if(ai){if(Rect{8,180,96,24}.has(x,y)){read();return true;}if(Rect{268,180,44,24}.has(x,y)){scroll(1);return true;}return false;}
  if(detail){if(Rect{8,40,32,20}.has(x,y)){back();return true;}if(Rect{8,180,96,24}.has(x,y)){read();return true;}if(Rect{268,180,44,24}.has(x,y)){scroll(1);return true;}return false;}
  if(y>=188&&y<209){if(x<48)go(page-1);else if(x>=272)go(page+1);else {for(int i=0;i<tabCount;i++)if(Rect{int16_t(76+24*i),188,24,21}.has(x,y)){go(i);return true;}return false;}return true;}
  if(page==1){for(int i=0;i<4;i++)if(motorRects[i].has(x,y)){open(drive[i]);return true;}for(int i=0;i<2;i++)if(steerRects[i].has(x,y)){open(steering[i]);return true;}}
  else if(page!=7)for(int i=0;i<tabs[page].count;i++)if(tileRect(i).has(x,y)){open(tabs[page].modules[i]);return true;}
  return false;
 }
};
}
