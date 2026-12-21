#include "VoiceSnapshot.h"
#include <cassert>
#include <climits>
#include <cstring>

int main() {
  voice::Snapshot s;
  char buf[1536];

  // 1. USB TEST mode must be blocked and leak no vehicle data.
  assert(voice::format(s, 0, buf, sizeof(buf)) && strstr(buf, "USB_TEST") && strstr(buf, "\"du_lieu\":null"));

  // 2. LIVE but never received any STM32 frame.
  s.live = true;
  assert(voice::format(s, 100, buf, sizeof(buf)) && strstr(buf, "\"fresh\":false") && strstr(buf, "chưa kết nối"));

  // 3. Bench state: valid=0x0f (4 wheels at 0 RPM, steering & battery null).
  s.seen = true;
  s.last = 100;
  s.frame.valid = 0x0f;
  for (int i = 0; i < 4; i++) { s.frame.rpm[i] = 0; s.frame.pwm[i] = 0; s.frame.enc[i] = 0; }
  assert(voice::format(s, 150, buf, sizeof(buf)));
  assert(strstr(buf, "cả 4 bánh đang đứng yên (0 vòng/phút)"));
  assert(strstr(buf, "\"trai_TL\":null") && strstr(buf, "\"pin_chinh_V\":null"));

  // 4. All 4 wheels equal non-zero RPM -> grouped cleanly.
  for (int i = 0; i < 4; i++) s.frame.rpm[i] = 40;
  assert(voice::format(s, 200, buf, sizeof(buf)));
  assert(strstr(buf, "cả 4 bánh đang quay 40 vòng/phút"));

  // 5. Partial valid mask (0x11 = wheel LU + steering TL) must never leak invalid fields.
  s.frame.valid = 0x11;
  s.frame.rpm[0] = 0;
  s.frame.rpm[1] = 12345;
  s.frame.angle[0] = -4500;
  s.frame.target[0] = 0;
  s.frame.mv[0] = 23000;
  assert(voice::format(s, 1100, buf, sizeof(buf)));
  assert(strstr(buf, "\"rpm\":0") && strstr(buf, "-45.0"));
  assert(!strstr(buf, "12345") && !strstr(buf, "23.00") && strstr(buf, "\"pin_chinh_V\":null"));

  // 6. Stale > 1000 ms must drop all numbers.
  assert(voice::format(s, 1101, buf, sizeof(buf)));
  assert(strstr(buf, "\"fresh\":false") && strstr(buf, "mất kết nối") && !strstr(buf, "\"rpm\""));

  // 7. uint32_t millisecond wrap-around must remain fresh.
  s.last = 0xfffffff0u;
  assert(voice::format(s, 0x20, buf, sizeof(buf)) && strstr(buf, "\"fresh\":true"));

  // 8. Worst-case all 8 bits valid with extreme values must fit inside 1536 B.
  s.frame.valid = 255;
  for (int i = 0; i < 4; i++) {
    s.frame.rpm[i] = -100000;
    s.frame.pwm[i] = 65535;
    s.frame.enc[i] = INT32_MIN;
  }
  for (int i = 0; i < 2; i++) {
    s.frame.angle[i] = -36000;
    s.frame.target[i] = 36000;
    s.frame.raw[i] = 4095;
    s.frame.mv[i] = 60000;
  }
  assert(voice::format(s, 0x20, buf, sizeof(buf)));
  assert(strstr(buf, "-2147483648") && strstr(buf, "-360.0") && strstr(buf, "60.00"));

  // 9. Tiny buffer fails cleanly.
  char tiny[12];
  assert(!voice::format(s, 0x20, tiny, sizeof(tiny)));
  return 0;
}
