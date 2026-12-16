#include "hmi_tx.h"
#include <stdio.h>
#include <inttypes.h>
static uint16_t crc16(const char *s,size_t n){uint16_t crc=0xffff;for(size_t i=0;i<n;i++){crc^=(uint16_t)(uint8_t)s[i]<<8;for(int j=0;j<8;j++)crc=(uint16_t)((crc&0x8000)?(crc<<1)^0x1021:crc<<1);}return crc;}
size_t HmiTx_Format(char *dst,size_t cap,const HmiTxSnapshot *s){
 if(!dst||!s||cap<7)return 0;
 for(int i=0;i<4;i++)if(s->rpm[i]<-100000||s->rpm[i]>100000||s->pwm[i]<0||s->pwm[i]>65535)return 0;
 for(int i=0;i<2;i++)if(s->angle[i]<-36000||s->angle[i]>36000||s->target[i]<-36000||s->target[i]>36000||s->raw[i]<0||s->raw[i]>4095||s->mv[i]<0||s->mv[i]>60000)return 0;
 int n=snprintf(dst,cap,"H1,%" PRIu32 ",%u",s->seq,(unsigned)s->valid);if(n<0||(size_t)n>=cap)return 0;size_t used=(size_t)n;
 const int32_t *groups[]={s->rpm,s->pwm,s->enc,s->angle,s->target,s->raw,s->mv};const unsigned counts[]={4,4,4,2,2,2,2};
 for(unsigned i=0;i<7;i++)for(unsigned j=0;j<counts[i];j++){n=snprintf(dst+used,cap-used,",%" PRId32,groups[i][j]);if(n<0||(size_t)n>=cap-used)return 0;used+=(size_t)n;}
 uint16_t crc=crc16(dst,used);n=snprintf(dst+used,cap-used,"*%04X\n",(unsigned)crc);if(n!=6||(size_t)n>=cap-used||used+5>255)return 0;return used+(size_t)n;
}
