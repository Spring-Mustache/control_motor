#include "VoiceSnapshot.h"
#include <cassert>
#include <cstring>
int main(){
  voice::Snapshot s;char buf[1024];
  assert(voice::format(s,0,buf,sizeof(buf))&&strstr(buf,"USB_TEST"));
  s.live=true;s.seen=true;s.last=100;s.frame.valid=0x11;s.frame.rpm[0]=0;s.frame.rpm[1]=12345;
  s.frame.angle[0]=-4500;s.frame.mv[0]=23000;
  assert(voice::format(s,1100,buf,sizeof(buf))&&strstr(buf,"\"rpm\":0")&&strstr(buf,"-4500"));
  assert(!strstr(buf,"12345")&&!strstr(buf,"23000")&&strstr(buf,"\"battery_mv\":[null,null]"));
  assert(voice::format(s,1101,buf,sizeof(buf))&&strstr(buf,"\"fresh\":false")&&!strstr(buf,"rpm"));
  s.last=0xfffffff0u;assert(voice::format(s,0x20,buf,sizeof(buf))&&strstr(buf,"\"age_ms\":48"));
  s.frame.valid=255;for(int i=0;i<4;i++){s.frame.rpm[i]=-100000;s.frame.pwm[i]=65535;s.frame.enc[i]=INT32_MIN;}
  for(int i=0;i<2;i++){s.frame.angle[i]=-36000;s.frame.target[i]=36000;s.frame.raw[i]=4095;s.frame.mv[i]=60000;}
  assert(voice::format(s,0x20,buf,sizeof(buf))&&strstr(buf,"-2147483648"));
  char tiny[12];assert(!voice::format(s,0x20,tiny,sizeof(tiny)));
}
