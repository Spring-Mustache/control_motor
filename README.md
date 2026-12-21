# Xe tăng cướp bóng — `control_motor` (`STM32F767ZI` + `ESP32-S3 HMI/AI`)

Repository hợp nhất toàn bộ mã nguồn, cấu hình phần cứng, công cụ kiểm chứng và hồ sơ phát triển của dự án **Xe tăng cướp bóng** xuyên suốt các Milestone `M0 → Mn` trong **một thư mục làm việc duy nhất (`control_motor`)**.

---

## 1. Lộ trình Đọc Chuẩn cho Mọi Phiên Làm Việc (Người & AI)

| Bước | Mục đích | Tài liệu cần mở |
|---|---|---|
| **0. Nội quy & Hướng dẫn Tiếp quản** | Quy trình đọc 2 bước, tự động ghi sổ `Commit A → B`, 1 thư mục `control_motor`, thang `L0..L4` | [`AGENTS.md`](AGENTS.md) · [`docs/HUONG_DAN_TIEP_QUAN_DU_AN.txt`](docs/HUONG_DAN_TIEP_QUAN_DU_AN.txt) |
| **1. Toàn cảnh & Trạng thái Hiện hành** | Ý tưởng toàn xe, bảng `M0 → Mn` & con trỏ nhánh/SHA hiện hành trên `main` | [`docs/PROJECT_OVERVIEW.md`](docs/PROJECT_OVERVIEW.md) · [`docs/PROJECT_CURRENT.md`](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_CURRENT.md) |
| **1b. Luật Hệ thống & Phần cứng** | Hợp đồng an toàn, timing/CubeMX/DMA, khung truyền `H1`/Ethernet & bảng chân toàn xe | [`docs/SYSTEM_CONTRACTS.md`](docs/SYSTEM_CONTRACTS.md) · [`docs/HARDWARE_CURRENT.md`](docs/HARDWARE_CURRENT.md) |
| **2. Milestone Đang Làm** | Đề bài, đầu ra mong muốn, hiện trạng bàn test & chuỗi tiến hóa `Commit A → B` kèm phản hồi thực tế | [`docs/milestones/`](docs/milestones/) *(hiện hành: [`m11/README.md`](docs/milestones/m11/README.md) · [`m11/DEV_LOG.md`](docs/milestones/m11/DEV_LOG.md))* |
| **Chuyển Phiên & Lịch sử** | Mẫu mở phiên chat mới, roadmap tích lũy & hồ sơ 17 mục bảo toàn lịch sử | [`docs/CHAT_B_START_PROMPT.md`](docs/CHAT_B_START_PROMPT.md) · [`docs/PROJECT_MILESTONES.md`](docs/PROJECT_MILESTONES.md) · [`CONTEXT_HANDOFF.md`](CONTEXT_HANDOFF.md) |

---

## 2. Cấu trúc Mã nguồn & Công cụ trong `control_motor`

> **Tương thích STM32CubeIDE:** Mở trực tiếp thư mục gốc `control_motor` làm project trong STM32CubeIDE ([`control_motor.ioc`](control_motor.ioc)). Mọi bản build tạm và log thực nghiệm đều nằm gọn trong các thư mục con thuộc `.gitignore` của `control_motor`, không tạo thư mục ngoài repo.

| Vùng thư mục | Phân hệ / Vai trò |
|---|---|
| [`Core/`](Core/) · [`Drivers/`](Drivers/) · [`control_motor.ioc`](control_motor.ioc) · `STM32F767ZITX_*.ld` | **STM32F767ZI gốc:** Khởi tạo HAL/CubeMX, vòng điều khiển chính, khóa an toàn STOP/NC/PS2/VC-02. |
| [`Services/`](Services/) | **STM32 nghiệp vụ tách khỏi CubeMX:** M9 Active Hold, M10 Raw Ethernet (`SRAM2` MPU), M11 non-blocking H1 sender (`USART2 IT`). |
| [`firmware/esp32/HMI_V15_1_Landscape/`](firmware/esp32/HMI_V15_1_Landscape/) | **ESP32-S3 Baseline đóng băng (`V1.5.1`):** Dashboard offline-first + `USB TEST` + đặc tả [`PROTOCOL.md`](firmware/esp32/HMI_V15_1_Landscape/PROTOCOL.md). |
| [`firmware/esp32/HMI_V17_Xiaozhi/`](firmware/esp32/HMI_V17_Xiaozhi/) | **ESP32-S3 Ứng viên `V1.7` (ESP-IDF 5.5.5 + Arduino 3.3.12):** Tích hợp Xiaozhi AI tiếng Việt, ES8311, MCP H1 chỉ-đọc, tự báo `fw=<sha>` qua `DIAG`. |
| [`tools/flash/`](tools/flash/) · [`tools/capture/`](tools/capture/) | **Thao tác mạch 1-lệnh:** Tự kiểm SHA-256 & nạp artifact CI (`flash_esp32_ci.ps1`), console tự reconnect & thu log vào `logs/mXX/`. |
| [`tools/verify/`](tools/verify/) · [`tools/build/`](tools/build/) · [`tests/host/`](tests/host/) | **Kiểm chứng & CI:** Unit test C/C++ trên host, guard `.ioc`/linker/baseline, kiểm tra chuỗi nhân quả `DEV_LOG.md` & hợp đồng bàn giao. |
| `build-ci/` · `firmware/esp32/*/build/` · `logs/` | **Vùng tạm local (`.gitignore`):** Chứa gói binary tải từ CI và log thực nghiệm ngay trong `control_motor`. |
