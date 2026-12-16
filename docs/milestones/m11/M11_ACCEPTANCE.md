# M11 — Tiêu chí và trạng thái nghiệm thu

**17/12/2026 — M11-S03.2, CubeMX Generate và sửa bảo toàn:** Người vận hành cấu hình USART2 asynchronous PD5 TX `TX_manhinh`, PD6 RX `RX_manhinh`, 115200 8N1 TX/RX, PCLK1 48 MHz, AF7/no pull/very high, không DMA, NVIC 15/0; PA3 giữ dự phòng SICK, cảnh báo các mode USART2 không dùng CK do PA4/PD7 PS2; không đổi clock. Ảnh I2C1/2 Standard 100 kHz, filter analog ON/digital 0 nhưng GUI tự tính 0x20303E5D. Generate thành công tại `D:\STM32 task\control_motor`; log Git dirty 9 file, full diff do người vận hành cung cấp. Tái tạo 6 blob source/IOC trên GitHub khớp 6 prefix hash trong diff (9519b9d, b7f80fb, a28e2e6, c79f902, 7aa3222, a1c4315). Giữ USART2 và MAC mặc định sinh code (override M10 trước HAL vẫn còn); phục hồi I2C1/2 Timing 0xB0420F13 trong C/IOC và comment, đưa extern huart3 vào USER CODE EV, giữ .cproject và .settings từ baseline a9207ec để không mất Services Debug/Release. Guard bổ sung USART3 EV/handler và USART2 pin/IRQ/config. Không sửa thuật toán điều khiển, không thay M9/M10 branch, chưa có sender H1. GUI vẫn có thể tính lại Timing lần sau, guard phát hiện nhưng không tự sửa. CI exact SHA bản sửa chưa kết luận; local vẫn dirty bản generate, cần stash -u với tên riêng (không pop/drop) và pull ff-only sau kiểm trạng thái. Chưa build CubeIDE, flash, đấu UART/cấp motor. Bước kế: xác minh CI/working tree, build CubeIDE, S03.3 sender H1 nonblocking.

**17/12/2026 — S03.2 bảo toàn nền M9/M10:** Người vận hành chốt tiếp tục M11 từ M10, giữ M9 Profile 4 `b1c1e9c4`, tạm hoãn thay AS5600 bằng hai Koyo TRD-NA720NWF5M + MCU/UART riêng (chưa CubeMX/PCB, chưa chốt pin hoặc giao thức). Lịch sử Git: initial `3f87cd7` dùng Fast 0x2010091A, `49c4699` thêm driver/Bus Recovery AS5600 và 0xB0420F13 trong main.c; không có A/B chứng minh nguyên nhân. M11 local clone sạch tại `D:\STM32 task\control_motor_M11`, `eaf62bb`; M10 cũ có diff I2C và .cproject mất Services Release, giữ nguyên thư mục đó. Bản vá này chỉ đồng bộ IOC I2C1/2 Standard 0xB0420F13 với source đang có (48 MHz), nâng guard kiểm IOC/source và Services riêng Debug/Release, không đổi firmware C, pin, clock, linker hay thuật toán. CI eaf62bb đã PASS hai run 49877014591/49877014496. CI bản vá, mở CubeMX xác minh không tự tính lại Timing, Generate Code và kiểm toàn bộ diff/build còn cần thực hiện; guard không tự sửa, không chứng minh CubeMX hoặc hardware PASS. Chưa flash, đấu UART/cấp motor. Tiếp tục USART2 HMI trên M11 sau khi cập nhật đúng SHA.

**17/12/2026 — S03.1, kết quả bổ sung:** Người vận hành xác nhận qua chat trên HMI được thử theo hướng dẫn V1.5.1: USB TEST nhận dữ liệu; Ctrl+C làm số liệu động thành `--` và báo mất kết nối; chạy lại tự phục hồi; chuyển LIVE khi USB vẫn gửi làm số thử biến mất; Wi-Fi tắt vẫn nhận USB; bốn mức sáng thay đổi và mức 50% giữ sau rút/cắm USB; reboot mặc định LIVE. 7/7 checklist thao tác USER-REPORTED PASS, không có log đo thời gian, exact flash SHA/font hoặc bằng chứng độc lập; Wi-Fi NVS qua reboot và font/Back chưa được xác nhận riêng. CI source `33962c1717effb9c1c2f6ef9dc38c53084046bcc` đúng nhánh M11: [HMI](https://github.com/Spring-Mustache/control_motor/actions/runs/49873658971) host C/C++, Windows PowerShell, ESP32-S3 Arduino 3.3.12 target build PASS; [hồi quy](https://github.com/Spring-Mustache/control_motor/actions/runs/49873658759) host/ARM build và handoff PASS, Release skipped. Có thể tiếp tục S03.2 audit chỉ đọc; chưa đóng nghiệm thu toàn bộ S03.1, chưa Generate Code, flash STM32, đấu UART hay cấp motor. Không thay source firmware. M10 còn mở.

**M11-S03.1 đang mở.** Không đánh dấu PASS dựa trên UI nhìn ổn chung. Bằng chứng chi tiết lưu theo SHA và phạm vi; log riêng tư chỉ lưu khi được phép.

| Tiêu chí | Trạng thái |
|---|---|
| V1.3.1 Arduino compile | USER LOG PASS (không phải V1.5.1) |
| V1.5 LCD và nhận USB | USER-REPORTED |
| V1.5.1 UI tạm ổn | USER-REPORTED, không có build/upload log exact source/font |
| V1.5.1 host nav/CRC/parser/validity/timeout/zero/C sender | HOST PASS |
| V1.5.1 target ESP32 CI | PASS — run 49873658971, exact source SHA |
| LIVE mặc định, không DEMO/ngày giờ, Quay lại, UTF-8 | SOURCE/HOST; kiểm riêng trên LCD nếu chưa có bằng chứng |
| USB TEST 10 Hz danh định, stop xóa số, resume phục hồi, LIVE cách ly USB | HOST PASS; USER-REPORTED PASS về hành vi, chưa đo thời gian |
| Wi-Fi off, brightness, NVS qua reboot | USER-REPORTED PASS Wi-Fi off, 4 mức sáng, giữ 50% và boot LIVE; Wi-Fi NVS chưa xác nhận riêng |
| UART STM32 thật, RPM/encoder/góc và validity | CHƯA |
| No blocking motor loop, safety/NC/STOP/HOLD regression | CHƯA tích hợp STM32 |
| Trợ lý Xiaozhi đọc dữ liệu hợp lệ, offline HMI | CHƯA |
| Web read-only, network optional | CHƯA |
| Heap/FPS/jitter/load/soak & recovery | CHƯA |

## Cách thử S03.1
Dùng đúng V1.5.1, ESP32 cấp USB riêng, chưa đấu STM32 hoặc motor. Mở Cài đặt kiểm LIVE mặc định. Chạy `powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Send-Hmi.ps1 -Port COM3 -Mode Test` ở source, đóng monitor và kiểm COM hiện tại. Quan sát nhãn USB TEST và dữ liệu cập nhật ở tổng quan/chi tiết. Ctrl+C, chờ >1 giây + lần vẽ kế tiếp, kiểm -- và Mất kết nối; chạy lại xác minh phục hồi. Về LIVE, kiểm không dùng số USB khi STM32 chưa nối. Ghi kết quả từng bước; không làm lại phần đã có bằng chứng riêng. Kiểm font dấu, Back, Wi-Fi tùy chọn, brightness lưu, reboot về LIVE. Không tự ghi thêm dữ liệu riêng tư.
