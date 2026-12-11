# M10 — Ethernet STM32 ↔ laptop

M10 nhằm kiểm tra Ethernet qua cổng RJ45 tích hợp của NUCLEO-F767ZI, bắt đầu trên Windows rồi chuyển sang Ubuntu. Mốc phần mềm trước đợt sắp xếp repo là [adb381c8](https://github.com/Spring-Mustache/control_motor/commit/adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d). Đọc [trạng thái trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_CURRENT.md) để lấy nhánh, HEAD và lần chạy CI hiện hành.

| Hạng mục | Điểm dừng đã ghi |
|---|---|
| Windows S01 | Người vận hành báo link 100 Mbps và đã kiểm tra IPv4 laptop. ARP, ICMP và UDP echo đã có trong source và host test. |
| CubeMX | Đã rà 9 bước qua ảnh và có bản vá bảo toàn vùng `USER CODE`. Việc thử Generate Code thực tế, rà diff và build trên Windows vẫn còn mở. |
| Trên MCU | Hồ sơ chưa ghi nhận flash M10, ping hay UDP echo trên xe. Ubuntu S02 và kiểm thử tổng thể S03 còn ở phía sau. |

Bước kỹ thuật tiếp theo đã ghi là chuẩn bị bản làm việc M10 riêng, bảo toàn checkout M9 trên Windows, rà chênh lệch `.ioc` với source rồi mới thử Generate Code và kiểm tra diff, guard, build. Chi tiết bằng chứng và các điều kiện thử nằm trong [hồ sơ bàn giao](M10_SESSION_HANDOFF_2026_11_13.md).

- [Kế hoạch Ethernet và các quyết định trong S01](M10_ETHERNET_PLAN_2026_11_13.md)
- [Báo cáo bản vá CubeMX](reports/M10_CUBEMX_SAFE_PATCH_2026_11_13.md)
- [Hồ sơ phần cứng dùng chung trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md)
