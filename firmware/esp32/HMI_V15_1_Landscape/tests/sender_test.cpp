#include "../Telemetry.h"
#include "../extras/stm32/hmi_tx.h"
#include <cassert>
#include <cstdio>
int main(){HmiTxSnapshot s{};s.seq=10;s.valid=129;s.rpm[0]=-80;s.mv[1]=23200;char b[256];auto n=HmiTx_Format(b,sizeof(b),&s);assert(n&&b[n-1]=='\n');tele::Receiver r;for(size_t i=0;i<n;i++)r.feed(b[i],50);assert(r.ok==1&&r.frame.valid==129&&r.frame.rpm[0]==-80&&r.frame.mv[1]==23200);assert(!HmiTx_Format(b,10,&s));s.raw[0]=4096;assert(!HmiTx_Format(b,sizeof(b),&s));puts("PASS C sender format -> C++ receiver, buffer bounds, range validation");}
