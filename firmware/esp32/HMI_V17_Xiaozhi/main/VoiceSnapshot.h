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

  if(!s.live){
    return add("{\"source\":\"USB_TEST\",\"ket_noi_stm32\":\"bị chặn do chế độ USB TEST\","
               "\"tom_tat\":\"Màn hình đang ở chế độ USB TEST, không đọc dữ liệu xe thật.\","
               "\"du_lieu\":null}");
  }
  if(!s.seen){
    return add("{\"source\":\"STM32\",\"fresh\":false,\"ket_noi_stm32\":\"chưa kết nối\","
               "\"tom_tat\":\"Chưa nhận được dữ liệu UART từ STM32.\","
               "\"du_lieu\":null}");
  }
  const uint32_t age=uint32_t(now-s.last);
  if(age>1000){
    return add("{\"source\":\"STM32\",\"fresh\":false,\"ket_noi_stm32\":\"mất kết nối\","
               "\"tom_tat\":\"Đã mất kết nối UART với STM32 quá 1 giây.\","
               "\"du_lieu\":null}");
  }

  const auto& f=s.frame;
  const char* wheelNames[4]={"LU","LD","RU","RD"};
  const char* wheelKeys[4]={"truoc_trai_LU","sau_trai_LD","truoc_phai_RU","sau_phai_RD"};

  // 1. Summarize drive wheels (4 wheels).
  int wValid=0;
  bool allZero=true, allSame=true;
  int32_t firstRpm=0;
  for(int i=0;i<4;i++){
    if(f.valid&(1u<<i)){
      if(wValid==0) firstRpm=f.rpm[i];
      else if(f.rpm[i]!=firstRpm) allSame=false;
      if(f.rpm[i]!=0) allZero=false;
      wValid++;
    }
  }
  char driveSummary[128]{};
  if(wValid==0){
    snprintf(driveSummary,sizeof(driveSummary),"4 bánh chưa có dữ liệu");
  }else if(wValid==4&&allZero){
    snprintf(driveSummary,sizeof(driveSummary),"cả 4 bánh đang đứng yên (0 vòng/phút)");
  }else if(wValid==4&&allSame){
    snprintf(driveSummary,sizeof(driveSummary),"cả 4 bánh đang quay %ld vòng/phút",(long)firstRpm);
  }else{
    size_t u=size_t(snprintf(driveSummary,sizeof(driveSummary),"%d/4 bánh có dữ liệu (",wValid));
    bool first=true;
    for(int i=0;i<4&&u<sizeof(driveSummary)-2;i++){
      if(!(f.valid&(1u<<i)))continue;
      int n=snprintf(driveSummary+u,sizeof(driveSummary)-u,"%s%s %ld",first?"":", ",wheelNames[i],(long)f.rpm[i]);
      if(n>0&&size_t(n)<sizeof(driveSummary)-u)u+=size_t(n);
      first=false;
    }
    snprintf(driveSummary+u,sizeof(driveSummary)-u," vòng/phút)");
  }

  // 2. Summarize steering (2 axes).
  bool sL=(f.valid&(1u<<4))!=0, sR=(f.valid&(1u<<5))!=0;
  char steerSummary[96]{};
  if(!sL&&!sR){
    snprintf(steerSummary,sizeof(steerSummary),"2 trục lái chưa có dữ liệu");
  }else if(sL&&sR){
    snprintf(steerSummary,sizeof(steerSummary),"trục lái trái %.1f độ, phải %.1f độ",f.angle[0]/100.0,f.angle[1]/100.0);
  }else if(sL){
    snprintf(steerSummary,sizeof(steerSummary),"trục lái trái %.1f độ, trục phải chưa có dữ liệu",f.angle[0]/100.0);
  }else{
    snprintf(steerSummary,sizeof(steerSummary),"trục lái phải %.1f độ, trục trái chưa có dữ liệu",f.angle[1]/100.0);
  }

  // 3. Summarize battery (2 packs).
  bool b1=(f.valid&(1u<<6))!=0, b2=(f.valid&(1u<<7))!=0;
  char batSummary[96]{};
  if(!b1&&!b2){
    snprintf(batSummary,sizeof(batSummary),"chưa có dữ liệu");
  }else if(b1&&b2){
    snprintf(batSummary,sizeof(batSummary),"pin chính %.2f V, pin laptop %.2f V",f.mv[0]/1000.0,f.mv[1]/1000.0);
  }else if(b1){
    snprintf(batSummary,sizeof(batSummary),"pin chính %.2f V, pin laptop chưa có dữ liệu",f.mv[0]/1000.0);
  }else{
    snprintf(batSummary,sizeof(batSummary),"pin laptop %.2f V, pin chính chưa có dữ liệu",f.mv[1]/1000.0);
  }

  // Build concise, voice-ready structured JSON.
  if(!add("{\"source\":\"STM32\",\"fresh\":true,\"ket_noi_stm32\":\"đã kết nối\","
          "\"tom_tat\":\"STM32 đang kết nối. Truyền động: %s. Đánh lái: %s. Nguồn: %s.\","
          "\"truyen_dong\":{\"trang_thai\":\"%s\",\"chi_tiet\":{",
          driveSummary,steerSummary,batSummary,driveSummary))return false;

  for(int i=0;i<4;i++){
    if(i&&!add(","))return false;
    if(!(f.valid&(1u<<i))){
      if(!add("\"%s\":null",wheelKeys[i]))return false;
    }else{
      if(!add("\"%s\":{\"rpm\":%ld,\"pwm\":%ld,\"encoder\":%ld}",
              wheelKeys[i],(long)f.rpm[i],(long)f.pwm[i],(long)f.enc[i]))return false;
    }
  }

  if(!add("}},\"danh_lai\":{\"trang_thai\":\"%s\",",steerSummary))return false;
  const char* steerKeys[2]={"trai_TL","phai_TR"};
  for(int i=0;i<2;i++){
    if(i&&!add(","))return false;
    if(!(f.valid&(1u<<(4+i)))){
      if(!add("\"%s\":null",steerKeys[i]))return false;
    }else{
      if(!add("\"%s\":{\"goc_do\":%.1f,\"goc_dat_do\":%.1f,\"sai_so_do\":%.1f,\"raw\":%ld}",
              steerKeys[i],f.angle[i]/100.0,f.target[i]/100.0,(f.angle[i]-f.target[i])/100.0,(long)f.raw[i]))return false;
    }
  }

  if(!add("},\"nguon_pin\":{\"trang_thai\":\"%s\",\"pin_chinh_V\":",batSummary))return false;
  if(b1){if(!add("%.2f",f.mv[0]/1000.0))return false;}else{if(!add("null"))return false;}
  if(!add(",\"pin_laptop_V\":"))return false;
  if(b2){if(!add("%.2f",f.mv[1]/1000.0))return false;}else{if(!add("null"))return false;}

  return add("},\"luu_y\":\"Chỉ là dữ liệu khung H1 từ STM32; chưa xác minh cảm biến vật lý hay trạng thái an toàn.\"}");
}
}
