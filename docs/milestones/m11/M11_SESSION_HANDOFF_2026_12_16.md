# M11 — Hồ sơ bàn giao phiên 16–17/12/2026

## Điểm dừng và nguồn
User duyệt toàn bộ M11 theo phương án chat; nhánh `feature/m11-esp32-hmi-ai` kế thừa M10 `b66badd37c6ae302acec0e03c502b4129b79d082`. Đầu việc S03.1: UI V1.5.1 tạm ổn; USB TEST nhận dữ liệu được báo ở V1.5; chưa có full log V1.5.1 exact target, timeout/recovery. Không coi M10 hoàn thành. Baseline [V1.5.1](M11_BASELINE_V15_1.md) và [source](../../../firmware/esp32/HMI_V15_1_Landscape/README.md). Handoff toàn cục 17 mục ở root, hồ sơ này bổ sung chi tiết HMI. Nguồn chính: chat HMI đang truy cập, ZIP nguyên bản, log operator và repo; không có workspace người dùng, log full build/upload V1.5.1, ảnh giắc thật hoặc log phần cứng chi tiết. Không suy diễn.

## Bằng chứng đã có
- V1.3.1 build Arduino: 344976/1310720 byte chương trình, RAM tĩnh 24296/327680. V1.3.1 sửa lỗi .ino TouchResult và loop extern/static bằng tách .cpp; user báo UI nhìn chung ổn.
- Board nhận qua esptool v5.3.1: ESP32-S3 QFN56 rev0.2, 16MB Flash, 8MB PSRAM, USB-Serial/JTAG, Secure Boot/Flash Encryption disabled; COM3 tại phiên test (kiểm lại nếu đổi cổng). Model ES3C28P theo tài liệu và lựa chọn user, silkscreen/revision/giắc vẫn phải xác minh. Arduino IDE 2.3.11, Core 3.3.12, Python 3.13.15, Pillow 12.3.0. Times New Roman glyph tạo thành công (56781 byte ở V1.4), copy local V1.5/V1.5.1. ZIP mặc định chứa Liberation Serif.
- Sao lưu Xiaozhi đọc Flash thất bại hai lần tại 0x008A7000 / 54.1%, cả 460800 và 115200 baud; nguyên nhân chưa xác định. User chọn không cần backup, nạp HMI thay AI cũ; exact Xiaozhi restore chưa kiểm chứng. Không đưa flash dump, MAC, mật khẩu, credential lên repo.
- V1.4 thêm font, dữ liệu động, UART/USB, thời gian; user muốn LIVE dữ liệu thật. V1.5 bỏ ngày/giờ/NTP; Wi-Fi giữ tùy chọn. V1.5 chạy ổn, nút Quay viết tắt, USB TEST nhận dữ liệu (user-reported). V1.5.1 mở nút Quay lại 62px/hitbox, bỏ DEMO; user báo giao diện hiện tại tạm ổn. Không suy rằng mọi hạng mục acceptance đã pass.
- Host C/C++ hai test V1.5.1 chạy lại PASS; ngoại lệ GCC misleading-indentation, giữ nguyên source import. 19 Git blob đối chiếu SHA ZIP. Chưa có CI hoàn thành tại thời điểm soạn; đọc Actions đúng nhánh và SHA.
- AI placeholder chỉ đọc chữ, chưa Xiaozhi/TTS/voice navigation; web/Bluetooth chưa triển khai. Không có date/time trên LCD, giữ uptime tương đối, TLS/AI có thể cần giờ nội bộ sau này.
## Việc kế tiếp
1. Kiểm CI exact SHA, đối chiếu source baseline và log build/flash thật nếu có. Kiểm V1.5.1 USB TEST bằng Send-Hmi.ps1 -Port COM3 -Mode Test (đóng serial monitor, kiểm cổng); dừng Ctrl+C, xác nhận -- và mất link sau timeout; chạy lại, xác nhận phục hồi. Chuyển LIVE không nối STM32, USB không được hiện là telemetry thật; kiểm font/Quay lại/cài đặt, Wi-Fi/brightness/NVS nếu chưa.
2. Chỉ sau gate này, audit M11-S03.2 IOC/source và USART2, clock/DMA/NVIC; giữ mismatch I2C1/2 và an toàn M9/M10. Không tự Generate Code/flash/đấu nguồn hoặc test motor. M10 S01/02/03 còn mở.
3. Cập nhật [acceptance](M11_ACCEPTANCE.md), roadmap và handoff cùng source khi có kết quả, nêu phạm vi host/ARM/ESP build/flash/hardware/user.
## Quyết định đã thay thế
Dọc -> ngang; chỉ test tĩnh -> live; không dấu -> font serif tiếng Việt; DEMO mặc định -> LIVE -> xóa DEMO; Wi-Fi loại bỏ -> Wi-Fi tùy chọn; ngày giờ/RTC/NTP phục vụ UI -> bỏ; vẫn giữ uptime. Mockup setInterval từng gây kéo dài chat theo user, đổi sang không tự refresh; không kết luận root cause. Phát triển firmware V1.5.1 làm baseline, không sửa hồi tố; mọi cải tiến sau ở commit riêng.
