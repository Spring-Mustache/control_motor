# Xe tăng cướp bóng — STM32F767ZI

**17/12/2026 — S04 candidate V1.7-alpha:** Operator xác nhận loa đã cắm, microphone/loa/Xiaozhi stock đã từng test hoạt động trên module, tài khoản có thiết bị liên kết; bỏ test echo độc lập theo yêu cầu. ESP32 COM3, STM32 COM4, esptool 5.7.0, backup Flash 16 MiB đọc đủ 16777216 byte, hash operator `2E80A5A88846966DBD11752F6C11DC3FDF1C47DFFCCD52FDF8E9193A4C7B5747`, file nằm ngoài repo, chưa thử restore. Tạo candidate riêng `firmware/esp32/HMI_V17_Xiaozhi` dùng Arduino 3.3.12 as IDF5.5.5 component, esp_xiaozhi 0.2.0, codec 1.6.2/Opus 2.7.0, manual Talk/Stop/Cancel worker, HTTPS bootstrap/activation, read-only MCP snapshot H1 (fresh/valid/null, USB TEST bị chặn); giữ baseline STM32/Arduino HMI V1.5.1 nguyên byte. Shared Wire I2C0, ES8311/I2S candidate, GPIO1 mute ngoài phát, không tự OTA, không lệnh xe/remote reboot, không background mic. Chưa kiểm chứng build target/registry, hardware/heap/UART/touch/audio/account; CI candidate exact SHA pending, không flash. Chưa có wake word/AEC/voice navigation; AI data là H1 chứ không chứng nhận sensor thật. S04.2/3/4 vẫn OPEN theo candidate scope, S03 bench đã chốt, S03.5/7/8 hoãn. Không yêu cầu kiểm thử echo riêng nữa; bước kế review CI và flasher manifest trước nạp COM3.

**17/12/2026 — UART bench chốt phạm vi; mở M11-S04.1:** Firmware sender `36aa4ce1d1df8d47829fa5ca828ae96ab0086cdb` CI STM32/guard/handoff [49998014241](https://github.com/Spring-Mustache/control_motor/actions/runs/49998014241), HMI [49998014242](https://github.com/Spring-Mustache/control_motor/actions/runs/49998014242) SUCCESS. Người vận hành báo đã build, chạy Debug STM32 độc lập (không motor/encoder/AS5600/cảm biến), HMI LIVE báo nhận STM32 sau khi nối đủ TX/RX, Suspend mất link và Resume tự phục hồi. USER-REPORTED PASS phạm vi giao tiếp cơ bản; không có capture UART/đo thời gian/exact flashed SHA. Không kết luận dây RX thứ hai cần thiết hoặc nguyên nhân lần đầu chưa kết nối; H1 vẫn một chiều không ACK. Live Expressions sent/seq/gState bất thường chưa giải thích, không coi số đó là bằng chứng TX rate/độ ổn định. Availability bánh là cờ cấu hình, chưa xác minh sensor vật lý; RPM/encoder nhiễu/0 không là số đo xe. S03.5/7/8 và đo timeout chính xác còn mở, hoãn theo người vận hành tới khi có thiết bị. Giữ nguyên source STM32/HMI baseline và pin/thuật toán, không mở rộng H1 lúc này. Bắt đầu S04.1 audit Xiaozhi ES3C28P, không flash firmware stock đè HMI; chi tiết trong M11_S04_AI_INTEGRATION.md.

Firmware điều khiển bốn bánh và hai trục lái, nhận lệnh từ PS2 và VC-02. Nhánh `feature/m11-esp32-hmi-ai` phát triển M11 — Smart HMI & AI Integration trên nền M10 Ethernet, kế thừa M9 Profile 4. Hiện giữ AS5600; chưa triển khai thay encoder Koyo.

| Muốn xem | Mở tài liệu |
|---|---|
| Trạng thái toàn dự án và nhánh hiện hành | [docs/PROJECT_CURRENT.md trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_CURRENT.md) |
| Phần cứng chung và quy hoạch mới | [docs/HARDWARE_CURRENT.md trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md) |
| M11: HMI, AI, tiến độ và bước tiếp theo | [Hồ sơ M11](docs/milestones/m11/README.md) · [Nghiệm thu](docs/milestones/m11/M11_ACCEPTANCE.md) |
| ESP32 HMI V1.5.1 | [Source và hướng dẫn](firmware/esp32/HMI_V15_1_Landscape/README.md) · [Giao thức H1](firmware/esp32/HMI_V15_1_Landscape/PROTOCOL.md) |
| M10 dừng ở đâu, lần sau làm gì | [Hồ sơ M10](docs/milestones/m10/README.md) |
| Tìm quyết định và kết quả thử của mốc cũ | [Mục lục toàn dự án](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_MILESTONES.md) |
| Tiếp quản giữa hai phiên chat | [Lời nhắn tiếp quản](docs/CHAT_B_START_PROMPT.md) · [Hồ sơ 17 mục](CONTEXT_HANDOFF.md) |

## Điểm dừng và quy trình làm việc

**17/12/2026 — M11-S03.2, CubeMX Generate và sửa bảo toàn:** Người vận hành cấu hình USART2 asynchronous PD5 TX `TX_manhinh`, PD6 RX `RX_manhinh`, 115200 8N1 TX/RX, PCLK1 48 MHz, AF7/no pull/very high, không DMA, NVIC 15/0; PA3 giữ dự phòng SICK, cảnh báo các mode USART2 không dùng CK do PA4/PD7 PS2; không đổi clock. Ảnh I2C1/2 Standard 100 kHz, filter analog ON/digital 0 nhưng GUI tự tính 0x20303E5D. Generate thành công tại `D:\STM32 task\control_motor`; log Git dirty 9 file, full diff do người vận hành cung cấp. Tái tạo 6 blob source/IOC trên GitHub khớp 6 prefix hash trong diff (9519b9d, b7f80fb, a28e2e6, c79f902, 7aa3222, a1c4315). Giữ USART2 và MAC mặc định sinh code (override M10 trước HAL vẫn còn); phục hồi I2C1/2 Timing 0xB0420F13 trong C/IOC và comment, đưa extern huart3 vào USER CODE EV, giữ .cproject và .settings từ baseline a9207ec để không mất Services Debug/Release. Guard bổ sung USART3 EV/handler và USART2 pin/IRQ/config. Không sửa thuật toán điều khiển, không thay M9/M10 branch, chưa có sender H1. GUI vẫn có thể tính lại Timing lần sau, guard phát hiện nhưng không tự sửa. CI exact SHA bản sửa chưa kết luận; local vẫn dirty bản generate, cần stash -u với tên riêng (không pop/drop) và pull ff-only sau kiểm trạng thái. Chưa build CubeIDE, flash, đấu UART/cấp motor. Bước kế: xác minh CI/working tree, build CubeIDE, S03.3 sender H1 nonblocking.


**17/12/2026 — Điểm dừng hiện hành M11-S03.2:** Người vận hành chọn duy nhất thư mục `D:\STM32 task\control_motor`, workspace CubeIDE quen thuộc, quản lý các milestone bằng Git branch. Đã stash -u thay đổi M10 với nhãn `Backup M10 local before switching to M11` (không pop/drop; các stash trước vẫn giữ); fetch/switch/pull thành công, local M11 sạch tại `a251053f16267999aa3a835a7190abff72e5bc14` theo log người vận hành. Clone phụ `control_motor_M11` không dùng nữa, chưa xóa. I2C1/2 Standard `0xB0420F13` đã đồng bộ IOC/source, Services Debug/Release guard. CI đúng SHA a251053: [STM32/guard/handoff](https://github.com/Spring-Mustache/control_motor/actions/runs/49884476713) và [ESP32 HMI](https://github.com/Spring-Mustache/control_motor/actions/runs/49884476813) đều SUCCESS (Release tùy chọn skipped). M11-S03.1 7/7 thao tác USER-REPORTED, nghiệm thu đầy đủ còn mở. M9 Profile 4, M10 Ethernet và AS5600 giữ nguyên; Koyo/MCU/PCB hoãn. Tiếp theo cập nhật docs-only bằng ff-only trong thư mục chính, Refresh CubeIDE, kiểm I2C1/2 Parameter Settings giữ Timing trước cấu hình USART2; chưa Generate Code/flash/đấu UART/cấp motor. Các chỉ dẫn thư mục riêng hoặc checkout M9/M10 và CI pending cũ bên dưới là lịch sử, không còn áp dụng cho điểm dừng này.

## Firmware và công cụ

Mở project ở thư mục gốc bằng STM32CubeIDE. Tham khảo [control_motor.ioc](control_motor.ioc) cho cấu hình của chính phiên bản đang mở. [Core/](Core/) chứa mã ứng dụng và khởi tạo, [Drivers/](Drivers/) chứa HAL/CMSIS, [Services/](Services/) chứa Ethernet và logger.

| Thư mục | Nội dung |
|---|---|
| [firmware/esp32/](firmware/esp32/) | Firmware ESP32 HMI |
| [docs/milestones/](docs/milestones/) | Kế hoạch, bàn giao và báo cáo theo milestone |
| [docs/results/](docs/results/) | Dữ liệu đo và biểu đồ có trong Git |
| [tests/host/](tests/host/) | Bài test firmware chạy trên host và fixture |
| [tools/build/](tools/build/) | Build ARM và đóng gói hồ sơ |
| [tools/capture/](tools/capture/) | Script PowerShell thu log và kiểm tra kết nối |
| [tools/verify/](tools/verify/) | Kiểm tra source, cấu hình và các điều kiện bàn giao |
| [tools/analysis/](tools/analysis/) · [tools/archive/](tools/archive/) | Phân tích dữ liệu và các công cụ lưu từ phiên bản cũ |

CubeIDE gọi [tools/stamp_firmware_build.ps1](tools/stamp_firmware_build.ps1) từ cấu hình Debug và Release. CI kiểm tra hợp đồng 17 mục, host regression, build ARM và cú pháp các script Windows tại commit đang xét. [Workflow STM32 và bàn giao](.github/workflows/context-handoff-release.yml) · [CI M11 HMI](https://github.com/Spring-Mustache/control_motor/actions/runs/49884476813) (bằng chứng tại a251053; kiểm CI theo HEAD thực tế).
