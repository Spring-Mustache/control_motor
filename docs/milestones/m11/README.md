# M11 — Smart HMI & AI Integration

**17/12/2026 — M11-S03.2, CubeMX Generate và sửa bảo toàn:** Người vận hành cấu hình USART2 asynchronous PD5 TX `TX_manhinh`, PD6 RX `RX_manhinh`, 115200 8N1 TX/RX, PCLK1 48 MHz, AF7/no pull/very high, không DMA, NVIC 15/0; PA3 giữ dự phòng SICK, cảnh báo các mode USART2 không dùng CK do PA4/PD7 PS2; không đổi clock. Ảnh I2C1/2 Standard 100 kHz, filter analog ON/digital 0 nhưng GUI tự tính 0x20303E5D. Generate thành công tại `D:\STM32 task\control_motor`; log Git dirty 9 file, full diff do người vận hành cung cấp. Tái tạo 6 blob source/IOC trên GitHub khớp 6 prefix hash trong diff (9519b9d, b7f80fb, a28e2e6, c79f902, 7aa3222, a1c4315). Giữ USART2 và MAC mặc định sinh code (override M10 trước HAL vẫn còn); phục hồi I2C1/2 Timing 0xB0420F13 trong C/IOC và comment, đưa extern huart3 vào USER CODE EV, giữ .cproject và .settings từ baseline a9207ec để không mất Services Debug/Release. Guard bổ sung USART3 EV/handler và USART2 pin/IRQ/config. Không sửa thuật toán điều khiển, không thay M9/M10 branch, chưa có sender H1. GUI vẫn có thể tính lại Timing lần sau, guard phát hiện nhưng không tự sửa. CI exact SHA bản sửa chưa kết luận; local vẫn dirty bản generate, cần stash -u với tên riêng (không pop/drop) và pull ff-only sau kiểm trạng thái. Chưa build CubeIDE, flash, đấu UART/cấp motor. Bước kế: xác minh CI/working tree, build CubeIDE, S03.3 sender H1 nonblocking.

**17/12/2026 — Điểm dừng hiện hành M11-S03.2:** Người vận hành chọn duy nhất thư mục `D:\STM32 task\control_motor`, workspace CubeIDE quen thuộc, quản lý các milestone bằng Git branch. Đã stash -u thay đổi M10 với nhãn `Backup M10 local before switching to M11` (không pop/drop; các stash trước vẫn giữ); fetch/switch/pull thành công, local M11 sạch tại `a251053f16267999aa3a835a7190abff72e5bc14` theo log người vận hành. Clone phụ `control_motor_M11` không dùng nữa, chưa xóa. I2C1/2 Standard `0xB0420F13` đã đồng bộ IOC/source, Services Debug/Release guard. CI đúng SHA a251053: [STM32/guard/handoff](https://github.com/Spring-Mustache/control_motor/actions/runs/49884476713) và [ESP32 HMI](https://github.com/Spring-Mustache/control_motor/actions/runs/49884476813) đều SUCCESS (Release tùy chọn skipped). M11-S03.1 7/7 thao tác USER-REPORTED, nghiệm thu đầy đủ còn mở. M9 Profile 4, M10 Ethernet và AS5600 giữ nguyên; Koyo/MCU/PCB hoãn. Tiếp theo cập nhật docs-only bằng ff-only trong thư mục chính, Refresh CubeIDE, kiểm I2C1/2 Parameter Settings giữ Timing trước cấu hình USART2; chưa Generate Code/flash/đấu UART/cấp motor. Các chỉ dẫn thư mục riêng hoặc checkout M9/M10 và CI pending cũ bên dưới là lịch sử, không còn áp dụng cho điểm dừng này.

**17/12/2026 — S03.1, kết quả bổ sung:** Người vận hành xác nhận qua chat trên HMI được thử theo hướng dẫn V1.5.1: USB TEST nhận dữ liệu; Ctrl+C làm số liệu động thành `--` và báo mất kết nối; chạy lại tự phục hồi; chuyển LIVE khi USB vẫn gửi làm số thử biến mất; Wi-Fi tắt vẫn nhận USB; bốn mức sáng thay đổi và mức 50% giữ sau rút/cắm USB; reboot mặc định LIVE. 7/7 checklist thao tác USER-REPORTED PASS, không có log đo thời gian, exact flash SHA/font hoặc bằng chứng độc lập; Wi-Fi NVS qua reboot và font/Back chưa được xác nhận riêng. CI source `33962c1717effb9c1c2f6ef9dc38c53084046bcc` đúng nhánh M11: [HMI](https://github.com/Spring-Mustache/control_motor/actions/runs/49873658971) host C/C++, Windows PowerShell, ESP32-S3 Arduino 3.3.12 target build PASS; [hồi quy](https://github.com/Spring-Mustache/control_motor/actions/runs/49873658759) host/ARM build và handoff PASS, Release skipped. Có thể tiếp tục S03.2 audit chỉ đọc; chưa đóng nghiệm thu toàn bộ S03.1, chưa Generate Code, flash STM32, đấu UART hay cấp motor. Không thay source firmware. M10 còn mở.

Được người vận hành duyệt trong phiên 16–17/12/2026. Nhánh `feature/m11-esp32-hmi-ai`; nền STM32 M10 `b66badd37c6ae302acec0e03c502b4129b79d082`; source HMI V1.5.1 nhập nguyên byte. M10 Ethernet còn mở, M9 bất biến.

- [Trạng thái canonical trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_CURRENT.md)
- [Hồ sơ phần cứng chung](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md)
- [Kế hoạch và roadmap](M11_HMI_AI_PLAN_2026_12_16.md)
- [Bàn giao phiên 16–17/12](M11_SESSION_HANDOFF_2026_12_16.md)
- [Baseline và provenance](M11_BASELINE_V15_1.md)
- [Tiêu chí nghiệm thu](M11_ACCEPTANCE.md)
- [Báo cáo host test lần nhập repo](reports/M11_BASELINE_HOST_2026_12_17.md)
- [Source ESP32](../../../firmware/esp32/HMI_V15_1_Landscape/README.md) · [H1](../../../firmware/esp32/HMI_V15_1_Landscape/PROTOCOL.md)

**Snapshot lịch sử S03.1:** UI V1.5.1 tạm ổn (user-reported), nhận USB V1.5 (user-reported); timeout, recovery, Wi-Fi/NVS/brightness và target build exact SHA còn cần đối chiếu. Không lấy host/CI làm hardware PASS. Đọc HEAD/CI đúng nhánh và SHA trước tiếp tục.

| Mốc | Phiên bản | Tên | Trạng thái | Mục tiêu |
|---|---|---|---|---|
| M11-S00 | V1.0–V1.3.1 | UI Prototype | USER-REPORTED LCD; build V1.3.1 có log | Landscape, 4 bánh + 2 lái, điều hướng, cảm ứng |
| M11-S01 | V1.4 | Live Dashboard | SOURCE/HOST; font local tạo thành công | UTF-8, glyph, refresh, H1 |
| M11-S02 | V1.5–V1.5.1 | Offline-first Dashboard | USER-REPORTED UI/USB V1.5 và UI V1.5.1 tạm ổn; chưa đóng nghiệm thu | LIVE/USB TEST, không DEMO/ngày giờ, Wi-Fi tùy chọn |
| M11-S03 | V1.6 | Hardware Integration | OPEN: S03.2; S03.1 checklist USER-REPORTED 7/7 | UART thực, validity, mất link, phục hồi, không chặn motor |
| M11-S04 | V1.7 | AI Integration | PLANNED | Xiaozhi tương thích board, đọc telemetry thật, voice navigation, offline HMI |
| M11-S05 | V1.8 | Web Dashboard | PLANNED | Wi-Fi tùy chọn, dashboard read-only, phân biệt quyền truy cập |
| M11-S06 | V1.9 | System Optimization | PLANNED | Đo UART/DMA, RAM, refresh, jitter, soak và hồi quy |
| M11-S07 | V2.0 | Final Release | PLANNED | Nghiệm thu đầy đủ, artifact SHA-matched, hướng dẫn phục hồi |
