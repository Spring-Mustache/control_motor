# M11 — Tiêu chí và trạng thái nghiệm thu

**M11-S03.1 đang mở.** Không đánh dấu PASS dựa trên UI nhìn ổn chung. Bằng chứng chi tiết lưu theo SHA và phạm vi; log riêng tư chỉ lưu khi được phép.

| Tiêu chí | Trạng thái |
|---|---|
| V1.3.1 Arduino compile | USER LOG PASS (không phải V1.5.1) |
| V1.5 LCD và nhận USB | USER-REPORTED |
| V1.5.1 UI tạm ổn | USER-REPORTED, không có build/upload log exact source/font |
| V1.5.1 host nav/CRC/parser/validity/timeout/zero/C sender | HOST PASS |
| V1.5.1 target ESP32 CI | CHƯA XÁC MINH, kiểm Actions |
| LIVE mặc định, không DEMO/ngày giờ, Quay lại, UTF-8 | SOURCE/HOST; kiểm riêng trên LCD nếu chưa có bằng chứng |
| USB TEST 10 Hz, stop >1s xóa số, resume phục hồi, LIVE cách ly USB | HOST phần logic; HARDWARE chưa nghiệm thu riêng |
| Wi-Fi off, brightness, NVS qua reboot | SOURCE; chưa nghiệm thu riêng |
| UART STM32 thật, RPM/encoder/góc và validity | CHƯA |
| No blocking motor loop, safety/NC/STOP/HOLD regression | CHƯA tích hợp STM32 |
| Trợ lý Xiaozhi đọc dữ liệu hợp lệ, offline HMI | CHƯA |
| Web read-only, network optional | CHƯA |
| Heap/FPS/jitter/load/soak & recovery | CHƯA |

## Cách thử S03.1
Dùng đúng V1.5.1, ESP32 cấp USB riêng, chưa đấu STM32 hoặc motor. Mở Cài đặt kiểm LIVE mặc định. Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Send-Hmi.ps1 -Port COM3 -Mode Test` ở source, đóng monitor và kiểm COM hiện tại. Quan sát nhãn USB TEST và dữ liệu cập nhật ở tổng quan/chi tiết. Ctrl+C, chờ >1 giây + lần vẽ kế tiếp, kiểm -- và Mất kết nối; chạy lại xác minh phục hồi. Về LIVE, kiểm không dùng số USB khi STM32 chưa nối. Ghi kết quả từng bước; không làm lại phần đã có bằng chứng riêng. Kiểm font dấu, Back, Wi-Fi tùy chọn, brightness lưu, reboot về LIVE. Không tự ghi thêm dữ liệu riêng tư.
