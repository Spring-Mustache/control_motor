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
4. **Hiển thị đầy đủ thông số xe offline trên màn hình (`S05` — Ưu tiên hàng đầu sau `S04`), tối ưu (`S06`) & phát hành (`S07`):** Vì thực địa test xe thường không có Wi-Fi (AI chỉ dùng tiện trước/sau khi test tại nơi có mạng), ưu tiên cao nhất là đưa toàn bộ trạng thái thực mà STM32 đã có (`STOP`, 4 công tắc `NC`, `control_mode`, `M9 HOLD`, `steer_safety_trip`, góc/RAW `AS5600` kể cả khi không có target, sức khỏe nam châm `AS5600`, `PS2`, `VC-02`, `Ethernet M10`) lên các màn hình HMI offline qua khung mở rộng tương thích ngược `H2` (giữ nguyên `H1`). Web Dashboard chỉ-đọc & AI hiệu chỉnh HMI là mục tùy chọn sau.

---

## 2. Hiện trạng Bàn Test & Mạch Thật (`Bench & Flash Reality`)

| Hạng mục | Giá trị thực tế hiện tại |
|---|---|
| **Nhánh làm việc** | `feature/m11-esp32-hmi-ai` |
| **STM32F767ZI đang nạp (`COM4`)** | `36aa4ce1d1df8d47829fa5ca828ae96ab0086cdb` *(M11 H1 sender 10 Hz `USART2 IT` — mở rộng khung `H2` ở `S05` vẫn giữ nguyên `H1`)* |
| **ESP32-S3 đang nạp (`COM3`)** | `a3907b00b06149b1bf4935f99eb211efece99b8f` *(`M11-R07` — **ĐÓNG `M11-S04` ĐẠT `L2`**: hội thoại ổn định, loa `vol=80`, đọc đủ 4 nhóm H1 ngắn gọn, qua đủ 4/4 bài chặn `USB TEST` & hồi quy `S04.5`)* |
| **Mốc lùi an toàn (Rollback)** | Baseline HMI V1.5.1 `33962c1717effb9c1c2f6ef9dc38c53084046bcc` + mốc `V1.7` đóng `S04` `a3907b00b06149b1bf4935f99eb211efece99b8f` + file backup flash 16 MiB local |
| **Phần cứng đang cắm trên bàn** | Bo ESP32-S3 `ES3C28P` (`COM3`) + loa cắm giắc HORN; bo NUCLEO-F767ZI (`COM4`), đã nối 3 dây UART `PD5/PD6/GND`. **Chưa gắn motor, encoder bánh và AS5600.** |

---

## 3. Tiến độ Từng Chặng của M11 (theo thang `L0 → L4`)

| Chặng | Phiên bản | Nội dung | Cấp đạt | Trạng thái & Phần còn mở |
|---|---|---|---|---|
| **M11-S00..S02** | `V1.0–V1.5.1` | Giao diện ngang 320x240, font tiếng Việt, `LIVE`/`USB TEST`, NVS độ sáng, parser H1 | **`L2` ĐẠT** | 7/7 thao tác `USB TEST`/timeout/phục hồi/cách ly `LIVE`/độ sáng NVS đã được người vận hành xác nhận trên màn hình thật (`M11-R01`). |
| **M11-S03** | `V1.6` | STM32 `USART2` CubeMX-safe + H1 sender `10 Hz` sang HMI `LIVE` | **`L2` ĐẠT** | Nhận khung H1, Suspend mất kết nối & Resume phục hồi đã đạt trên bàn (`M11-R02`). Kiểm tra giá trị cảm biến thật & đo jitter (`S03.5/7/8`) tạm hoãn tới khi gắn cảm biến/motor (`L3/L4`). |
| **M11-S04.1–S04.3** | `V1.7` | Audit bo `ES3C28P`, tích hợp `esp_xiaozhi` + `ES8311` + `Opus`, hội thoại tiếng Việt | **`L2` ĐẠT** | Hoàn thành trên `M11-R06` (`b0fe91b0d0e3`): loa `vol=80` to rõ, 4/4 phiên bootstrap/MCP thành công, `drop=0` (346/346 gói), `stackMin≥15.1 KB`, không lỗi I2C0. |
| **M11-S04.4** | `V1.7` | Đọc dữ liệu H1 thật từ STM32 qua MCP `self.vehicle.read_telemetry` & cách ly `USB TEST` | **`L2` ĐẠT** | Hoàn thành trên `M11-R07` (`a3907b00b061`): AI đọc đủ 4 nhóm H1 từ STM32 ngắn gọn đúng trọng tâm và chặn `Talk` khi chuyển `USB TEST`. |
| **M11-S04.5** | `V1.7` | Hồi quy cảm ứng LCD, ngắt/bật Wi-Fi, mất UART khi đang thoại, theo dõi Heap/PSRAM | **`L2` ĐẠT** | Người vận hành xác nhận qua đủ bài hồi quy cảm ứng, tắt/bật Wi-Fi offline-first, ngắt/nối lại UART tự phục hồi trên `a3907b00b061` (đo tải dài hạn chuyển sang `S06`). |
| **M11-S05** | `V1.8` | **Hiển thị đầy đủ thông số xe offline trên màn hình HMI (`H2` mở rộng tương thích `H1`)** | **KẾ TIẾP** *(Ưu tiên #1)* | Người vận hành chốt ưu tiên hiển thị đầy đủ trạng thái xe offline (vì thực địa không có Wi-Fi): đưa `STOP`, 4 công tắc `NC`, `control_mode` (`IDLE/PS2/VOICE/STOP`), `M9 HOLD`, `steer_safety_trip` + mã lỗi, góc/RAW `AS5600` (cả khi không có target) + sức khỏe nam châm, `PS2`, `VC-02`, `Ethernet M10` từ STM32 sang các trang HMI hiện còn `--`/`Chưa tích hợp` (và tự động cấp thêm cho MCP AI khi có Wi-Fi). |
| **M11-S06..S07** | `V1.9–V2.0` | Tối ưu & chạy bền soak test (`S06`), phát hành cuối (`S07`) | **PLANNED** | Đo tải RAM/PSRAM/UART/FPS/jitter khi chạy bền offline & AI, rồi đóng gói phát hành `V2.0`. |
| **M11-OPT** | *(Tùy chọn)* | Web Dashboard chỉ-đọc qua Wi-Fi & AI hiệu chỉnh chức năng HMI | **OPTIONAL** | Làm sau khi xong hiển thị offline `S05` (hoặc hoãn nếu thực địa không cần Wi-Fi). |

---

## 4. Chỉ mục Hồ sơ trong `docs/milestones/m11/`

- **Sổ tiến hóa phiên bản & Phản hồi thực tế (ĐỌC CHÍNH):** [`DEV_LOG.md`](DEV_LOG.md)
- **Thiết kế & Kế hoạch chuyên sâu:** [`M11_HMI_AI_PLAN_2026_12_16.md`](M11_HMI_AI_PLAN_2026_12_16.md) · [`M11_S04_AI_INTEGRATION.md`](M11_S04_AI_INTEGRATION.md)
- **Tiêu chí nghiệm thu & Baseline:** [`M11_ACCEPTANCE.md`](M11_ACCEPTANCE.md) · [`M11_BASELINE_V15_1.md`](M11_BASELINE_V15_1.md)
- **Báo cáo & Điểm bàn giao lịch sử:** [`reports/M11_BASELINE_HOST_2026_12_17.md`](reports/M11_BASELINE_HOST_2026_12_17.md) · [`M11_SESSION_HANDOFF_2026_12_16.md`](M11_SESSION_HANDOFF_2026_12_16.md) · [`M11_AI_DEBUG_HANDOFF_2026_12_17.md`](M11_AI_DEBUG_HANDOFF_2026_12_17.md)
