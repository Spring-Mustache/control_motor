# Milestone M11 — Smart HMI & Xiaozhi AI Integration

> **Tài liệu Bước 2 (Đề bài & Hiện trạng M11):** Đọc file này cùng [`DEV_LOG.md`](DEV_LOG.md) sau khi đã đọc [`PROJECT_OVERVIEW.md`](../../PROJECT_OVERVIEW.md) và [`SYSTEM_CONTRACTS.md`](../../SYSTEM_CONTRACTS.md).

---

## 1. Mục tiêu & Kết quả Đầu ra Mong muốn của M11

Xây dựng hệ thống màn hình giám sát cảm ứng tiếng Việt trên bo **ESP32-S3 2.8" (`ES3C28P`)** kết nối với **STM32F767ZI**, tích hợp trợ lý giọng nói tiếng Việt **Xiaozhi AI** và hướng tới Web Dashboard chỉ-đọc, đảm bảo 4 đầu ra cốt lõi:

1. **Dashboard HMI Offline-first tin cậy (`S00–S02`):** Hiển thị 4 bánh dẫn động (`LU/LD/RU/RD`), 2 trục lái (`TL/TR`), nguồn, kết nối và thông tin hệ thống ở bố cục ngang `320x240`; mặc định khởi động ở `LIVE`, tách biệt hoàn toàn với `USB TEST`; mất gói quá `1000 ms` phải xóa số động về `--` / báo `Mất kết nối` và tự phục hồi ngay khi có gói hợp lệ mới; hoạt động 100% không cần Wi-Fi/Internet.
2. **Giao tiếp UART `H1` thực từ STM32 không chặn vòng điều khiển (`S03`):** STM32 gửi khung `H1,...*CRC16` qua `USART2` (`PD5` TX) bằng ngắt `115200 8N1` ở `10 Hz` (bỏ lượt nếu bận, không gọi I2C phát sinh, bảo toàn nguyên vẹn nền M9 Profile 4 & M10 Ethernet).
3. **Trợ lý giọng nói tiếng Việt Xiaozhi AI an toàn trên cùng HMI (`S04`):**
   - Dùng chung ổn định bus `I2C0` giữa cảm ứng `FT6336G` và codec âm thanh `ES8311` + loa ngoài `GPIO1` active-low.
   - Cơ chế bán song công chủ động (`Talk → Listening → Stop → AI speaking`, thu tối đa 12s, có `Cancel`), âm lượng loa rõ ràng (lưu NVS, chỉnh nóng được).
   - Cung cấp dữ liệu xe thời gian thực cho AI qua công cụ MCP chỉ-đọc `self.vehicle.read_telemetry` (kèm cờ `fresh`, `age_ms`, `null` cho trường không hợp lệ; chặn dữ liệu `USB TEST`), **tuyệt đối không có quyền điều khiển động cơ hoặc reboot từ xa**.
4. **Mở rộng & Hoàn thiện (`S05–S07`):** Web Dashboard chỉ-đọc tùy chọn (`S05`), đo kiểm tải RAM/PSRAM/FPS/jitter & chạy bền (`S06`), đóng gói bản phát hành `V2.0` kèm hướng dẫn phục hồi (`S07`).

---

## 2. Hiện trạng Bàn Test & Mạch Thật (`Bench & Flash Reality`)

| Hạng mục | Giá trị thực tế hiện tại |
|---|---|
| **Nhánh làm việc** | `feature/m11-esp32-hmi-ai` |
| **STM32F767ZI đang nạp (`COM4`)** | `36aa4ce1d1df8d47829fa5ca828ae96ab0086cdb` *(M11 H1 sender 10 Hz `USART2 IT` — giữ đóng băng suốt S04)* |
| **ESP32-S3 đang nạp (`COM3`)** | `e1f023e762997e2b0d228fd0d928d01248e4dece` *(Đã nạp bằng 1-lệnh `flash_esp32_ci.ps1` + `gh`; `DIAG` báo đúng `fw=e1f023e76299 vol=80`, nhưng bị tràn stack Core 0 lúc vào `listening` và `bootstrap` timeout sau reboot → chờ nạp bản sửa `M11-R06`)* |
| **Mốc lùi an toàn (Rollback)** | Baseline HMI V1.5.1 `33962c1717effb9c1c2f6ef9dc38c53084046bcc` + file backup flash 16 MiB local của người vận hành |
| **Phần cứng đang cắm trên bàn** | Bo ESP32-S3 `ES3C28P` (`COM3`) + loa cắm giắc HORN; bo NUCLEO-F767ZI (`COM4`). **Chưa gắn motor, encoder bánh và AS5600.** *(Lưu ý: rút dây UART `PD5/PD6 ↔ GPIO44/43` khi nạp flash ESP32, cắm lại khi thử `S04.4`)*. |

---

## 3. Tiến độ Từng Chặng của M11 (theo thang `L0 → L4`)

| Chặng | Phiên bản | Nội dung | Cấp đạt | Trạng thái & Phần còn mở |
|---|---|---|---|---|
| **M11-S00..S02** | `V1.0–V1.5.1` | Giao diện ngang 320x240, font tiếng Việt, `LIVE`/`USB TEST`, NVS độ sáng, parser H1 | **`L2`** | 7/7 thao tác `USB TEST`/timeout/phục hồi/cách ly `LIVE`/độ sáng NVS đã được người vận hành xác nhận trên màn hình thật (`M11-R01`). |
| **M11-S03** | `V1.6` | STM32 `USART2` CubeMX-safe + H1 sender `10 Hz` sang HMI `LIVE` | **`L2`** | Nhận khung H1, Suspend mất kết nối & Resume phục hồi đã đạt trên bàn (`M11-R02`). Kiểm tra giá trị cảm biến thật & đo jitter (`S03.5/7/8`) tạm hoãn tới khi gắn cảm biến/motor (`L3/L4`). |
| **M11-S04.1–S04.3** | `V1.7-alpha` | Audit bo `ES3C28P`, tích hợp `esp_xiaozhi` + `ES8311` + `Opus`, hội thoại tiếng Việt | **`L2`** *(đang vá ổn định `R06`)* | Đã chứng minh thoại đầu-cuối (`M11-R03`, loa `vol=35` nhỏ) và nạp 1-lệnh + `DIAG fw=` (`M11-R05`). `M11-R05` lộ lỗi tràn stack Opus encoder + đụng `I2C0` + timeout TLS `bootstrap`; đã vá toàn bộ trong `M11-R06` (stack 40 KB + tách buffer heap + mutex `I2C0` + tắt Wi-Fi sleep + retry bootstrap), chờ nạp thử. |
| **M11-S04.4** | `V1.7-alpha` | Đọc dữ liệu H1 thật từ STM32 qua MCP `self.vehicle.read_telemetry` & cách ly `USB TEST` | **`L1`** *(chờ thử `L2`)* | Mã nguồn & unit test `VoiceSnapshot` đã PASS CI; ngay sau khi xác nhận loa `M11-R05` sẽ cắm lại UART STM32 để thử hỏi AI trạng thái kết nối/telemetry trên bàn. |
| **M11-S04.5** | `V1.7` | Hồi quy cảm ứng LCD, ngắt/bật Wi-Fi, mất UART khi đang thoại, theo dõi Heap/PSRAM | **OPEN** | Thực hiện nối tiếp ngay sau `S04.4` trên cùng bản firmware. |
| **M11-S05..S07** | `V1.8–V2.0` | Web Dashboard chỉ-đọc (`S05`), tối ưu & soak test (`S06`), phát hành cuối (`S07`) | **PLANNED** | Triển khai sau khi đóng `S04`. |

---

## 4. Chỉ mục Hồ sơ trong `docs/milestones/m11/`

- **Sổ tiến hóa phiên bản & Phản hồi thực tế (ĐỌC CHÍNH):** [`DEV_LOG.md`](DEV_LOG.md)
- **Thiết kế & Kế hoạch chuyên sâu:** [`M11_HMI_AI_PLAN_2026_12_16.md`](M11_HMI_AI_PLAN_2026_12_16.md) · [`M11_S04_AI_INTEGRATION.md`](M11_S04_AI_INTEGRATION.md)
- **Tiêu chí nghiệm thu & Baseline:** [`M11_ACCEPTANCE.md`](M11_ACCEPTANCE.md) · [`M11_BASELINE_V15_1.md`](M11_BASELINE_V15_1.md)
- **Báo cáo & Điểm bàn giao lịch sử:** [`reports/M11_BASELINE_HOST_2026_12_17.md`](reports/M11_BASELINE_HOST_2026_12_17.md) · [`M11_SESSION_HANDOFF_2026_12_16.md`](M11_SESSION_HANDOFF_2026_12_16.md) · [`M11_AI_DEBUG_HANDOFF_2026_12_17.md`](M11_AI_DEBUG_HANDOFF_2026_12_17.md)
