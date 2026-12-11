# Xe tăng cướp bóng — STM32F767ZI

Firmware điều khiển bốn bánh và hai trục lái, nhận lệnh từ PS2 và VC-02. Nhánh này phát triển giao tiếp Ethernet STM32 ↔ laptop ở milestone M10.

| Muốn xem | Mở tài liệu |
|---|---|
| Trạng thái toàn dự án và nhánh hiện hành | [docs/PROJECT_CURRENT.md trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_CURRENT.md) |
| Phần cứng chung và quy hoạch mới | [docs/HARDWARE_CURRENT.md trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md) |
| M10 dừng ở đâu, lần sau làm gì | [Hồ sơ M10](docs/milestones/m10/README.md) |
| Tìm quyết định và kết quả thử của mốc cũ | [Mục lục toàn dự án](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_MILESTONES.md) |
| Tiếp quản giữa hai phiên chat | [Lời nhắn tiếp quản](docs/CHAT_B_START_PROMPT.md) · [Hồ sơ 17 mục](CONTEXT_HANDOFF.md) |

## Firmware và công cụ

Mở project ở thư mục gốc bằng STM32CubeIDE. Tham khảo [control_motor.ioc](control_motor.ioc) cho cấu hình của chính phiên bản đang mở. [Core/](Core/) chứa mã ứng dụng và khởi tạo, [Drivers/](Drivers/) chứa HAL/CMSIS, [Services/](Services/) chứa Ethernet và logger.

| Thư mục | Nội dung |
|---|---|
| [docs/milestones/](docs/milestones/) | Kế hoạch, bàn giao và báo cáo theo milestone |
| [docs/results/](docs/results/) | Dữ liệu đo và biểu đồ có trong Git |
| [tests/host/](tests/host/) | Bài test firmware chạy trên host và fixture |
| [tools/build/](tools/build/) | Build ARM và đóng gói hồ sơ |
| [tools/capture/](tools/capture/) | Script PowerShell thu log và kiểm tra kết nối |
| [tools/verify/](tools/verify/) | Kiểm tra source, cấu hình và các điều kiện bàn giao |
| [tools/analysis/](tools/analysis/) · [tools/archive/](tools/archive/) | Phân tích dữ liệu và các công cụ lưu từ phiên bản cũ |

CubeIDE gọi [tools/stamp_firmware_build.ps1](tools/stamp_firmware_build.ps1) từ cấu hình Debug và Release. CI kiểm tra hợp đồng 17 mục, host regression, build ARM và cú pháp các script Windows tại commit đang xét. [Workflow M10](.github/workflows/context-handoff-release.yml)
