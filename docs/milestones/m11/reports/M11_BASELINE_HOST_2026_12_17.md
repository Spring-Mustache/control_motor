# 17/12/2026 — M11 V1.5.1 import, kiểm thử host

Input ZIP SHA256 e61bfb49491b39e99bb41a157fa51cb9985b07618e739fb05b2d4222b1009e9b. 19 blob exact. Chạy từ thư mục source giải nén, không sửa source:
```sh
g++ -std=c++17 -Wall -Wextra -Werror -Wno-misleading-indentation tests/test.cpp HmiModel.cpp -o /tmp/m11-model
/tmp/m11-model
gcc -std=c11 -Wall -Wextra -Werror -c extras/stm32/hmi_tx.c -o /tmp/m11-tx.o
g++ -std=c++17 -Wall -Wextra -Werror -Wno-misleading-indentation tests/sender_test.cpp /tmp/m11-tx.o -o /tmp/m11-sender
/tmp/m11-sender
python -m py_compile tools/generate_font.py
```
Kết quả thực tế:
```text
PASS navigation (8 tabs), CRC, parser, duplicate, timeout, validity, missing/stale/invalid/zero, settings entry, UTF-8, uptime
PASS C sender format -> C++ receiver, buffer bounds, range validation
```
Python syntax pass. C++ có ngoại lệ warning misleading-indentation (Telemetry.h; đã phát hiện ở lần duyệt); không khẳng định strict all-warning PASS. CI dùng -Wno-error=misleading-indentation để vẫn hiện warning. Không có target compiler ESP32 tại host, chưa xác nhận build/flash exact V1.5.1, chưa kiểm UART thật, Wi-Fi/NVS/brightness hoặc timeout trên LCD. User báo UI V1.5.1 tạm ổn, USB V1.5 nhận. Không tự nâng mức chứng cứ. Không đổi STM32.
