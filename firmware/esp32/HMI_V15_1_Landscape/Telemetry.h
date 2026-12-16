#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
namespace tele {
// H1,seq,valid,rpm[4],pwm[4],encoder[4],angle_cdeg[2],target_cdeg[2],raw[2],mV[2]*CRC16\n
struct Frame {uint32_t seq=0; uint8_t valid=0; int32_t rpm[4]{},pwm[4]{},enc[4]{},angle[2]{},target[2]{},raw[2]{},mv[2]{};};
inline uint16_t crc(const char* s,size_t n){uint16_t c=0xffff;for(size_t i=0;i<n;i++){c^=uint16_t(uint8_t(s[i]))<<8;for(int j=0;j<8;j++)c=(c&0x8000)?uint16_t((c<<1)^0x1021):uint16_t(c<<1);}return c;}
enum class Result {Ok,Format,Crc};
inline int hex(char c){return c>='0'&&c<='9'?c-'0':c>='A'&&c<='F'?c-'A'+10:c>='a'&&c<='f'?c-'a'+10:-1;}
inline Result parse(char* s,Frame& out){
 if(strncmp(s,"H1,",3)!=0)return Result::Format;char* star=strchr(s,'*');if(!star||strlen(star+1)!=4)return Result::Format;uint16_t want=0;for(int i=1;i<=4;i++){int h=hex(star[i]);if(h<0)return Result::Format;want=uint16_t(want*16+h);}if(crc(s,size_t(star-s))!=want)return Result::Crc;*star=0;
 int64_t v[22];char* p=s+3;for(int i=0;i<22;i++){if(!*p||(*p!='-'&&(*p<'0'||*p>'9')))return Result::Format;char* e;errno=0;long long n=strtoll(p,&e,10);if(errno||e==p||(i<21?*e!=',':*e!=0))return Result::Format;v[i]=n;p=e+(i<21);}
 if(v[0]<0||v[0]>UINT32_MAX||v[1]<0||v[1]>255)return Result::Format;Frame f;f.seq=uint32_t(v[0]);f.valid=uint8_t(v[1]);
 for(int i=0;i<4;i++){if(v[2+i]<-100000||v[2+i]>100000||v[6+i]<0||v[6+i]>65535||v[10+i]<INT32_MIN||v[10+i]>INT32_MAX)return Result::Format;f.rpm[i]=int32_t(v[2+i]);f.pwm[i]=int32_t(v[6+i]);f.enc[i]=int32_t(v[10+i]);}
 for(int i=0;i<2;i++){if(v[14+i]<-36000||v[14+i]>36000||v[16+i]<-36000||v[16+i]>36000||v[18+i]<0||v[18+i]>4095||v[20+i]<0||v[20+i]>60000)return Result::Format;f.angle[i]=int32_t(v[14+i]);f.target[i]=int32_t(v[16+i]);f.raw[i]=int32_t(v[18+i]);f.mv[i]=int32_t(v[20+i]);}out=f;return Result::Ok;
}
struct Receiver {Frame frame;uint32_t last=0,since=0,ok=0,bad=0,crcBad=0;bool seen=false;char line[256]{};size_t len=0;bool overflow=false;
 bool fresh(uint32_t now)const{return seen&&uint32_t(now-last)<=1000;}
 void accept(char* s,uint32_t now){Frame f;auto r=parse(s,f);if(r==Result::Ok){if(fresh(now)&&frame.seq==f.seq){bad++;return;}if(!fresh(now))since=now;frame=f;last=now;seen=true;ok++;}else if(r==Result::Crc)crcBad++;else bad++;}
 void feed(char c,uint32_t now){if(c=='\r')return;if(c=='\n'){if(overflow)bad++;else if(len){line[len]=0;accept(line,now);}len=0;overflow=false;return;}if(overflow)return;if(uint8_t(c)<32||uint8_t(c)>126){overflow=true;return;}if(len>=sizeof(line)-1){overflow=true;return;}line[len++]=c;}
};
}
