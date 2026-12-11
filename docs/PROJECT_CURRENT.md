# Trạng thái dự án Xe tăng cướp bóng

## 1. Trạng thái hiện hành

Ngày đối chiếu **12/12/2026**. Khi tiếp quản, kiểm tra lại HEAD thật của nhánh trên GitHub.

| Trường | Giá trị |
|---|---|
| Milestone hiện hành | M10 — Ethernet STM32F767ZI ↔ laptop (Windows → Ubuntu) |
| Nhánh phát triển được chỉ định | `feature/m10-ethernet-windows-ubuntu` |
| HEAD nhánh đã xác minh | `b66badd37c6ae302acec0e03c502b4129b79d082` |
| Mốc source firmware đã xác minh | `adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d` |
| Hồ sơ bàn giao | `docs/milestones/m10/M10_SESSION_HANDOFF_2026_11_13.md` |

Tham chiếu dự án gồm [nhánh M10](https://github.com/Spring-Mustache/control_motor/tree/feature/m10-ethernet-windows-ubuntu), [hồ sơ M10](https://github.com/Spring-Mustache/control_motor/tree/feature/m10-ethernet-windows-ubuntu/docs/milestones/m10) và [phần cứng toàn cục](HARDWARE_CURRENT.md). Dùng [mục lục milestone](PROJECT_MILESTONES.md) khi cần tra M6, M7, M8 hoặc M9.

## 2. Điểm dừng và bằng chứng

- **Công việc gần nhất trên GitHub** là sắp xếp hồ sơ, công cụ và kiểm thử. Lần cập nhật trước đó chuyển quy hoạch phần cứng ngày 11/12 về hồ sơ toàn cục. Cấu hình thực tế, cấu hình firmware tại từng SHA và quy hoạch tương lai có trạng thái riêng. [Hồ sơ phần cứng](HARDWARE_CURRENT.md) · [CI tại HEAD M10](https://github.com/Spring-Mustache/control_motor/actions/runs/48847725889)
- **M10-S01** đã rà 9 bước CubeMX qua ảnh, có bản vá bảo toàn source khi Generate Code và có kiểm thử ARP, ICMP, UDP trên host. Bản sửa source gần nhất `adb381c8` tắt checksum offload TX vì phần mềm tính checksum. Kết quả Windows link 100 Mbps và IPv4 laptop là **USER-REPORTED**. [Bản sửa source](https://github.com/Spring-Mustache/control_motor/commit/adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d) · [CI của mốc trước khi dọn repo](https://github.com/Spring-Mustache/control_motor/actions/runs/48768699823)
- **Việc còn mở** là rà `.ioc` với source của bản M10, chuẩn bị bản làm việc riêng, thử Generate Code và kiểm tra diff, guard, build trước thử nghiệm trên MCU. Chưa có bằng chứng Generate Code thực tế, flash hoặc ping/UDP trên MCU. Ubuntu S02 và kiểm thử tổng thể S03 còn ở phía sau. Bản ghi Windows cuối cùng là checkout M9 ở `b1c1e9c4` với hai tệp `.settings` có thay đổi cục bộ. Cần kiểm tra lại máy trước khi thao tác. [Bàn giao trước khi dọn repo](https://github.com/Spring-Mustache/control_motor/blob/e2c26b623531b3b79953a04c0b4675f177116ee2/docs/M10_SESSION_HANDOFF_2026_11_13.md)
- **M9 đã đóng băng** tại `7fd8ab82` với firmware Profile 4 `b1c1e9c4`. Người vận hành báo kết quả giữ góc định tính ngày 11/11. Nghiệm thu định lượng, động học tổng thể và phạm vi tải còn mở. SELECT tạm hoãn. [Hồ sơ M9](milestones/m09/README.md)

Các bảng ngày 13/11 và các bằng chứng trước bản sửa checksum còn trong [lịch sử trang trạng thái tại 19dbe564](https://github.com/Spring-Mustache/control_motor/blob/19dbe564329e8a8badb18cf46c9ea07c3751624f/docs/PROJECT_CURRENT.md).

## 3. Tiếp quản và làm tiếp

1. Đọc yêu cầu mới nhất rồi đọc trang này và `docs/HARDWARE_CURRENT.md` tại HEAD thực tế của `main`.
2. Xác định nhánh và SHA từ mục tiêu của người dùng và bằng chứng trên GitHub. Một yêu cầu về mốc cũ dùng nhánh hoặc phiên bản của chính mốc đó. Mở bản `.ioc` và source tương ứng khi đối chiếu phần cứng.
3. Đọc `CONTEXT_HANDOFF.md` đủ 17 mục (0–16), `docs/PROJECT_MILESTONES.md`, `docs/CHAT_B_START_PROMPT.md` và hồ sơ bàn giao của mốc cần làm. Đọc commit, diff và các lần thử liên quan. Với M10, xem thêm mục 17–18 của kế hoạch Ethernet và báo cáo CubeMX qua mục lục của nhánh.
4. Kiểm tra Actions theo cả nhánh và SHA. Ghi rõ kiểm thử host, build ARM/CubeIDE, flash, quan sát trên xe và phạm vi đã nghiệm thu.
5. Báo dự án đang ở đâu, đầu việc gần nhất ghi ở đâu, điều còn mở và bước kế tiếp. Khi chat cũ bị ngắt, đối chiếu phần người dùng bổ sung và nối việc trong phạm vi được phép. Khi hỏi lại milestone, dẫn các quyết định, những cách đã thử và kết quả tương ứng.

Khi HEAD nhánh phát triển thay đổi, cập nhật bảng trạng thái sau khi xác minh. Ghi riêng baseline source khi HEAD chỉ thay tài liệu hoặc công cụ. Khi chuyển milestone, ghi quyết định của người dùng, nhánh mới, hồ sơ bàn giao và kết quả kiểm tra. [Lời nhắn tiếp quản](CHAT_B_START_PROMPT.md) · [Chính sách CI và Release](CONTEXT_RELEASE_POLICY.md)
