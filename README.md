# Xe tăng cướp bóng — STM32F767ZI

Firmware STM32F767ZI điều khiển bốn bánh và hai trục lái qua PS2 hoặc VC-02. Dùng các đường dẫn dưới đây để tiếp quản dự án hoặc tra lại một milestone.

| Muốn xem | Mở tài liệu |
|---|---|
| Dự án đang ở đâu, nhánh nào đang phát triển | [docs/PROJECT_CURRENT.md](docs/PROJECT_CURRENT.md) |
| Xe đang dùng gì và đang quy hoạch gì | [docs/HARDWARE_CURRENT.md](docs/HARDWARE_CURRENT.md) |
| M6–M10 đã chốt gì, từng gặp lỗi gì, còn việc nào | [Mục lục milestone](docs/PROJECT_MILESTONES.md) |
| Phiên chat mới nên đọc gì trước | [Lời nhắn tiếp quản](docs/CHAT_B_START_PROMPT.md) |

## Phiên bản firmware

Trang trạng thái chỉ tới nhánh phát triển, commit mã nguồn và hồ sơ tương ứng. Khi mở project từ một nhánh hoặc SHA cụ thể, dùng `.ioc` và source của chính phiên bản đó. [Cấu hình CubeMX của snapshot trên main](control_motor.ioc)

Hồ sơ bàn giao tại gốc giữ lịch sử 17 mục. Workflow kiểm tra nhánh, HEAD và bàn giao. Release ZIP là tùy chọn. [Hồ sơ bàn giao](CONTEXT_HANDOFF.md) · [Kiểm tra trạng thái](.github/workflows/verify-project-current.yml) · [Chính sách CI và Release](docs/CONTEXT_RELEASE_POLICY.md)
