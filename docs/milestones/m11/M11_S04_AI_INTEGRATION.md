# M11-S04 — V1.7 Xiaozhi AI integration
Ngày 17/12/2026. S04.1 audit source; chưa build/flash Xiaozhi.

## Nền đóng băng
STM32 sender 36aa4ce1d1df8d47829fa5ca828ae96ab0086cdb; ESP32 V1.5.1 H1 LIVE/USB TEST đã USER-REPORTED UART bench nhận, mất link, phục hồi; chưa nghiệm thu telemetry sensor hoặc jitter. Không sửa STM32/IOC/H1 trong S04. AI chỉ đọc snapshot và điều hướng HMI; không gửi điều khiển qua UART, không bypass STOP/NC/HOLD/PS2/VC02. Không có Internet thì dashboard vẫn chạy. Không gửi stream telemetry tự động lên cloud; khi người vận hành chủ động dùng AI, chỉ cung cấp dữ liệu cần thiết, kèm validity/age, phân biệt USB TEST; không cung cấp mật khẩu/token/log riêng tư.

## S04.1 — audit board và upstream
Nguồn hãng: https://www.lcdwiki.com/2.8inch_ESP32-S3_Display ; upstream tham chiếu pin SHA 8b51b123bcbc4bd7877f5fcab326fb774bff4f78 (main tại lúc rà, không phải release đã nghiệm thu): https://github.com/78/xiaozhi-esp32/tree/8b51b123bcbc4bd7877f5fcab326fb774bff4f78/main/boards/quandong/esp32-s3-spi-2.8 .
Đúng ES3C28P/ES3N28P theo README upstream; board thật model/revision chưa kiểm tra riêng. N16R8; ILI9341V 320x240 landscape, FT6336G I2C0 0x38; ES8311 audio codec, onboard MEMS microphone, external speaker required; PA GPIO1 active low. Config upstream I2S MCLK4 BCLK5 WS7 DIN6 DOUT8, I2C SCL15 SDA16, audio 24kHz. Cần xác minh đường data theo perspective ESP/codec và schematic trước thực thi: tên DIN/DOUT của các bảng tài liệu không nhất quán. LCD CS10 DC46 SCK12 MOSI11 BL45. I2C audio/touch dùng chung, một bus owner, không init bus hai lần. Touch upstream chưa tích hợp; stock UI không có H1/dashboard. Tài liệu hãng/upstream gán RXD0 IO43/TXD0 IO44, HMI source/runtime cần giữ nguyên mapping đã bench và xác minh schematic/actual connector, không đổi dây theo tên mặc định. UART log phải tách USB/JTAG, không phá H1. Chọn ESP-IDF source upstream làm ứng viên, không flash stock hoặc thay Arduino HMI bằng binary sẵn; kiểm toolchain và phiên bản ổn định trước chốt. Cần xác minh speaker vật lý tại giắc HORN, không cấp tín hiệu speaker vào GPIO/GND. 
## Trình tự
| Bước | Phạm vi | Gate |
|---|---|---|
| S04.1 | Rà đúng board, audio, upstream và bảo toàn bản phục hồi HMI | Audit source ban đầu; speaker/board thật, toolchain, backup còn mở |
| S04.2 | Thử mic + speaker bằng candidate riêng, build reproducible | Audio input/output, không đè baseline khi chưa có phương án phục hồi |
| S04.3 | Tích hợp Xiaozhi voice service, Wi-Fi tùy chọn, xác minh tiếng Việt | Audio round trip, không lưu credential vào Git, chỉ online khi chủ động |
| S04.4 | Shared H1 receiver/model với dashboard + AI, MCP read-only và UI navigation | Snapshot age/validity; offline/USB TEST isolation; không motor tools |
| S04.5 | Hồi quy LCD touch, LIVE/timeout/resume khi AI đang chạy, RAM/PSRAM | Không crash/ảnh hưởng UART, phục hồi baseline, acceptance thực tế |
## Bước tiếp theo
Hỏi duy nhất loa đã nối giắc HORN chưa. Nếu chưa có loa, tiếp tục build và kiểm mic khi điều kiện cho phép, không đánh dấu audio output PASS. Sau đó chọn môi trường ESP-IDF phù hợp, chuẩn bị backup baseline flash/local glyph không phát tán font, build candidate trước khi nạp; STM32 không cần build/flash lại. Chưa chọn server/account hoặc tạo credential.
