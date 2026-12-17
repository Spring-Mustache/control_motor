#pragma once
// Preserve the frozen V1.5.1 parser byte-for-byte. IDF promotes its two
// known formatting warnings to errors; keep them visible but nonfatal here.
#pragma GCC diagnostic push
#pragma GCC diagnostic warning "-Wmisleading-indentation"
#include "Telemetry.h"
#pragma GCC diagnostic pop
#include <stdio.h>
// A copied frame, not a pointer into the live receiver. The AI may never use USB TEST data.
namespace voice {
struct Snapshot { tele::Frame frame; uint32_t last=0; bool seen=false; bool live=false; };
inline bool format(const Snapshot& s,uint32_t now,char* out,size_t cap){
  if(!out||!cap)return false;
  size_t used=0;
  auto add=[&](const char* fmt,auto...args){
    if(used>=cap)return false;
    int n;
    if constexpr(sizeof...(args)==0) n=snprintf(out+used,cap-used,"%s",fmt);
    else n=snprintf(out+used,cap-used,fmt,args...);
    if(n<0||size_t(n)>=cap-used){used=cap;return false;}
    used+=size_t(n);return true;
  };
  if(!s.live)return add("{\"source\":\"USB_TEST\",\"vehicle_data\":null}");
  if(!s.seen||uint32_t(now-s.last)>1000)return add("{\"source\":\"STM32\",\"fresh\":false,\"vehicle_data\":null}");
  const auto& f=s.frame;
  if(!add("{\"source\":\"STM32\",\"fresh\":true,\"age_ms\":%lu,\"seq\":%lu,\"valid_mask\":%u,\"physical_sensors_verified\":false,\"wheels\":[",(unsigned long)uint32_t(now-s.last),(unsigned long)f.seq,unsigned(f.valid)))return false;
  for(int i=0;i<4;i++){
    if(i&&!add(","))return false;
    if(!(f.valid&(1u<<i))){if(!add("null"))return false;}
    else if(!add("{\"rpm\":%ld,\"pwm_ccr\":%ld,\"encoder_count\":%ld}",(long)f.rpm[i],(long)f.pwm[i],(long)f.enc[i]))return false;
  }
  if(!add("],\"steering\":["))return false;
  for(int i=0;i<2;i++){
    if(i&&!add(","))return false;
    if(!(f.valid&(1u<<(4+i)))){if(!add("null"))return false;}
    else if(!add("{\"angle_proxy_cdeg\":%ld,\"target_proxy_cdeg\":%ld,\"as5600_raw\":%ld}",(long)f.angle[i],(long)f.target[i],(long)f.raw[i]))return false;
  }
  if(!add("],\"battery_mv\":["))return false;
  for(int i=0;i<2;i++){
    if(i&&!add(","))return false;
    if(!(f.valid&(1u<<(6+i)))){if(!add("null"))return false;}
    else if(!add("%ld",(long)f.mv[i]))return false;
  }
  return add("],\"motor_safety\":\"unknown\",\"other_devices\":\"not_in_H1\"}");
}
}
