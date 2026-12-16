#pragma once
#include "HmiModel.h"
#include "Telemetry.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
namespace live {
inline void put(char* dst,const char* fmt,...){va_list a;va_start(a,fmt);vsnprintf(dst,48,fmt,a);va_end(a);}
inline void duration(char* dst,uint64_t s){put(dst,"%02llu:%02u:%02u",(unsigned long long)(s/3600),(unsigned)(s/60%60),(unsigned)(s%60));}
inline const char* dataStatus(bool fresh,bool valid,bool seen,bool test){return !fresh?(seen?"Mất kết nối":"Chưa kết nối"):!valid?"Không hợp lệ":test?"Dữ liệu thử":"Có dữ liệu";}
inline void status(hmi::Module& m,const char* s,bool good=false){m.status=s;m.good=good;}
inline void values(const tele::Frame& f,bool fresh,bool test,bool stale){using namespace hmi;const char* state=dataStatus(fresh,true,stale,test);char* vals[]={luVal,ldVal,ruVal,rdVal};char (*ds[])[48]={luData,ldData,ruData,rdData};for(int i=0;i<4;i++){bool v=fresh&&(f.valid&(1<<i));status(drive[i],dataStatus(fresh,v,stale,test),v);auto d=ds[i];if(v){put(vals[i],"%ld RPM",(long)f.rpm[i]);put(d[0],"%ld RPM",(long)f.rpm[i]);put(d[1],"%ld",(long)f.pwm[i]);put(d[2],"%ld",(long)f.enc[i]);put(d[3],"%s",f.rpm[i]>0?"RPM dương":f.rpm[i]<0?"RPM âm":"Dừng");}else{put(vals[i],"--");for(int j=0;j<4;j++)put(d[j],"--");}put(d[4],"%s",v?state:fresh?"Không hợp lệ":state);}
 char* sv[]={tlVal,trVal},*av[]={alVal,arVal};char (*sd[])[48]={tlData,trData},(*ad[])[48]={alData,arData};for(int i=0;i<2;i++){bool v=fresh&&(f.valid&(1<<(i+4)));status(steering[i],dataStatus(fresh,v,stale,test),v);status(steering[i+2],steering[i].status,v);if(v){put(sv[i],"%.1f°",f.angle[i]/100.0);put(sd[i][0],"%.1f°",f.target[i]/100.0);put(sd[i][1],"%.1f°",(f.angle[i]-f.target[i])/100.0);put(ad[i][1],"%ld",(long)f.raw[i]);put(av[i],"%s",test?"Dữ liệu thử":"Có dữ liệu");}else{put(sv[i],"--");put(sd[i][0],"--");put(sd[i][1],"--");put(ad[i][1],"--");put(av[i],"--");}put(sd[i][4],"%s",v?state:fresh?"Không hợp lệ":state);put(ad[i][2],"%s",sd[i][4]);}
 char* bv[]={b1Val,b2Val};char (*bd[])[48]={b1Data,b2Data};for(int i=0;i<2;i++){bool v=fresh&&(f.valid&(1<<(6+i)));status(power[i],dataStatus(fresh,v,stale,test),v);if(v)put(bv[i],"%.2f V",f.mv[i]/1000.0);else put(bv[i],"--");put(bd[i][1],"%s",bv[i]);}
 put(sysVal,"%s",state);put(sysData[0],"%s",test?"USB thử nghiệm":"Giám sát");put(sysData[1],"%s",state);status(overview[0],fresh?"An toàn chưa rõ":state,fresh);int n=0;for(auto& m:drive)n+=m.good;put(link1Val,"%d/4 có dữ liệu",n);status(overview[1],fresh?(n==4?state:"Thiếu dữ liệu"):state,n==4);n=steering[0].good+steering[1].good;put(link2Val,"%d/2 có dữ liệu",n);status(overview[2],fresh?(n==2?state:"Thiếu dữ liệu"):state,n==2);put(link3Val,"--");status(overview[3],"Chưa tích hợp");put(link4Val,"%s",b1Val);status(overview[4],power[0].status,power[0].good);put(safeVal,"--");put(logsVal,"--");put(inaVal,"--");status(power[2],"Chưa tích hợp");for(int i=0;i<5;i++){put(const_cast<char*>(sensors[i].value),"--");status(sensors[i],"Chưa tích hợp");}for(auto& a:alerts)status(a,"Chưa tích hợp");for(int i=1;i<5;i++)if(i!=2){put(const_cast<char*>(links[i].value),"--");status(links[i],"Chưa tích hợp");}
}
}
