# Toàn cảnh Dự án Xe tăng cướp bóng (`PROJECT_OVERVIEW.md`)

> **Tài liệu Bước 1 (Cấp Toàn Dự Án):** Mọi phiên làm việc đọc tài liệu này cùng [`AGENTS.md`](../AGENTS.md) và [`SYSTEM_CONTRACTS.md`](SYSTEM_CONTRACTS.md) để nắm trọn ý tưởng cốt lõi, kiến trúc toàn xe và tiến độ thật sự từ `M0 → Mn` trước khi đi sâu vào từng Milestone.

---

## 1. Ý tưởng Cốt lõi & Kết quả Đầu ra Mong muốn của Toàn Dự án

**Xe tăng cướp bóng** là nền tảng robot cơ điện tử thi đấu có khả năng di chuyển đa hướng linh hoạt, chịu tải và kháng nhiễu cơ học trên sân thật, kết hợp **điều khiển thời gian thực an toàn cứng** với **giám sát trực quan & trợ lý giọng nói AI**:

1. **Cơ cấu chấp hành & Động học 6 động cơ DC 775:**
   - **4 bánh dẫn động độc lập (`LU`, `LD`, `RU`, `RD`):** Điều khiển vòng kín tốc độ (PI + Feedforward + S-curve) với phản hồi encoder phần cứng, chuẩn hóa chiều quay tiến/lùi đồng nhất.
   - **2 cụm bánh lái độc lập (`TURN LEFT`, `TURN RIGHT`):** Mỗi cụm có cảm biến góc từ tuyệt đối **AS5600** (I2C riêng biệt) và cặp công tắc hành trình thường đóng **NC** (`MIN`/`MAX`) cắt bảo vệ cứng qua ngắt ngoài EXTI. Hai trục lái vừa phải bám góc đồng bộ theo một thời gian chung (PS2 / Voice), vừa phải **giữ vị trí chủ động liên tục (Active Position Hold — M9)** tạo phản lực kháng ngoại lực trên sân mà không dao động săn góc (hunting).
2. **Đa nguồn điều khiển với phân quyền an toàn tuyệt đối:**
   - Hỗ trợ điều khiển tay **PS2**, điều khiển khẩu lệnh ngoại tuyến **VC-02** (2 kênh độc lập bánh chạy & góc lái + chuỗi lệnh xoay tại chỗ `Rotate`), và định hướng mở rộng nhận quỹ đạo/tự hành từ **máy tính trung tâm** qua Ethernet.
   - Mọi nguồn lệnh đều nằm dưới tầng phân xử an toàn cứng trên STM32 (`STOP / NC trip > PS2 > VC-02 > Active Hold > Idle`).
3. **Định vị, Cảm biến môi trường & Máy tính trung tâm (Quy hoạch tích hợp):**
   - Kết nối **Ethernet 100 Mbps** (`LAN8742A` onboard) giữa STM32F767ZI và Laptop (Windows/Ubuntu), phối hợp dữ liệu quét từ **LiDAR Hokuyo UTM-30LX-EW & SICK TiM571**, **RTK GNSS**, **IMU SPI** và đồng bộ mốc thời gian phần cứng micro-giây (`TIM5` 32-bit Input Capture) phục vụ SLAM/điều hướng.
4. **Màn hình HMI cảm ứng & Trợ lý AI Xiaozhi tách biệt an toàn:**
   - Bo **ESP32-S3 2.8" (`ES3C28P`)** hiển thị dashboard tiếng Việt thời gian thực (offline-first, nhận gói H1 từ STM32 mà không bao giờ làm trễ vòng điều khiển động cơ), tích hợp trợ lý giọng nói tiếng Việt **Xiaozhi AI** đọc trạng thái xe qua giao thức MCP chỉ-đọc (`read-only`) và hướng tới Web Dashboard giám sát từ xa.

---

## 2. Kiến trúc Phối hợp 3 Phân hệ

```mermaid
flowchart LR
    subgraph SENS_ACT["CƠ CẤU & CẢM BIẾN TRÊN XE"]
        M4["4 Motor Bánh LU/LD/RU/RD<br/>+ 4 Encoder TIM1/2/3/8"]
        S2["2 Motor Lái TL/TR<br/>+ 2 AS5600 (I2C2/I2C1)<br/>+ 4 Công tắc NC (EXTI)"]
        INP["Tay cầm PS2 (SPI1)<br/>Voice offline VC-02 (USART6)"]
    end

    subgraph STM["PHÂN HỆ 1: STM32F767ZI (Real-Time Control & Safety)"]
        ARB["Phân quyền & Khóa an toàn<br/>STOP/NC > PS2 > VC-02 > HOLD"]
        CTRL["Điều khiển tốc độ 4 bánh (M6)<br/>Đồng bộ 2 trục lái (M7-M8)<br/>Giữ trục liên tục Profile 4 (M9)"]
        ETH["Bare-metal ETH RMII (M10)<br/>SRAM2 Non-cacheable DMA"]
        H1TX["USART2 IT 115200 10Hz (M11)<br/>Non-blocking H1 Telemetry TX"]
        TS["Quy hoạch sau M12: TIM5 1us Sync<br/>LiDAR SYNC / IMU SPI / INA3221"]
    end

    subgraph ESP["PHÂN HỆ 2: ESP32-S3 ES3C28P (Smart HMI & AI — M11)"]
        UI["ILI9341 320x240 + FT6336G<br/>Dashboard LIVE / USB TEST"]
        AI["Xiaozhi AI (vi-VN, Opus, ES8311)<br/>Manual Talk/Stop + Read-only MCP"]
        WEB["Web Dashboard Read-only<br/>(Quy hoạch S05)"]
    end

    subgraph PC["PHÂN HỆ 3: LAPTOP WINDOWS / UBUNTU (M10 & quy hoạch sau M12)"]
        NET["UDP Echo / Telemetry / ROS 2"]
        LID["Hokuyo + 2x SICK TiM571 (Switch)<br/>+ RTK GNSS (USB)"]
    end

    K["2 Koyo tuyệt đối LEFT/RIGHT<br/>M12: cấu hình, chưa nghiệm thu"] -.-> F103["STM32F103 sensor node<br/>M12 S00 OPEN"]
    F103 -.->|"UART 460800 TX Only (F767 RX quy hoạch)"| CTRL
    INP --> ARB --> CTRL
    CTRL <--> M4
    CTRL <--> S2
    CTRL --> H1TX -->|"TTL 3.3V 1 chiều (H1)"| UI
    UI <-->|"Snapshot H1 có kiểm tuổi/valid"| AI
    UI -.-> WEB
    ETH <-->|"RJ45 192.168.10.20 <-> .10"| NET
    LID --> NET
    TS -.->|"Xung SYNC cách ly"| LID
```

M12 bổ sung STM32F103 như node cảm biến phụ thuộc phân hệ điều khiển, không thêm quyền điều khiển motor; AS5600 giữ nguyên tới khi nghiệm thu và duyệt chuyển đổi. M11 vẫn mở ở S05; M12 là công việc đang tập trung, không đóng M11.

Chi tiết toàn bộ bảng chân GPIO, timer, ngoại vi và quy hoạch mở rộng nằm tại [`docs/HARDWARE_CURRENT.md`](HARDWARE_CURRENT.md).

---

## 3. Thang Cấp độ Bằng chứng Chuẩn (`L0 → L4`)

| Cấp | Nhãn | Ý nghĩa kỹ thuật bắt buộc |
|---|---|---|
| **`L0`** | `SOURCE / STATIC` | Đã có mã nguồn, vượt qua kiểm tra tĩnh / guard cấu hình `.ioc` / linker / hợp đồng tài liệu. |
| **`L1`** | `HOST / CI BUILD` | Vượt qua unit test trên máy chủ và biên dịch thành công binary đúng chip tại exact Git SHA trên CI. |
| **`L2`** | `BENCH / BO RỜI` | Đã nạp chạy trên vi điều khiển thật trên bàn test (bo rời hoặc thiếu cảm biến/cơ cấu/tải thực). |
| **`L3`** | `STAND / GIÁ TREO` | Đã chạy phối hợp đủ cơ cấu & cảm biến trên giá treo bánh (không tải mặt đất). |
| **`L4`** | `ON-VEHICLE / CÓ TẢI` | Đã nghiệm thu thực tế trên xe dưới tải mặt đất / ngoại lực thật. |

---

## 4. Bản đồ Tổng hợp Toàn bộ các Milestone (`M0 → M12 → Quy hoạch tiếp theo`)

| Milestone | Phân hệ chính | Nhánh / Mốc SHA chuẩn | Cấp đạt | Đã đạt được gì & Giới hạn / Việc còn mở | Hồ sơ chi tiết |
|---|---|---|---|---|---|
| **M0** | STM32 nền tảng | Tích hợp trong nhánh chính (`Core/`, `.ioc`) | **`L3`** | Nguồn E5V (`JP3 1-2`, tháo `JP1`), cấu hình 6 PWM/DIR, 6 timer encoder, khung vòng lặp chính. | [`HARDWARE_CURRENT.md`](HARDWARE_CURRENT.md) |
| **M1–M4** | STM32 PS2 + VC-02 + Arbiter | Tích hợp kế thừa vào M6–M9 | **`L3`** | Giải mã PS2 16 phím, parser UART VC-02, bộ ghép lệnh thoại 2 kênh, phân quyền `STOP > PS2 > Voice > Idle`, chạy bánh open-loop nền. | [`m08/README.md`](milestones/m08/README.md) |
| **M6** | STM32 Vòng kín 4 bánh + RAM Log | `feature/m6-s02-fixed-scurve` (`fbaa452e`), `m6-s03` (`4697e11f`) | **`L3`** (`S03b` OPEN `L4`) | **Đạt `L3`:** PI + FF + S-curve 1s, chuẩn hóa dấu 4 bánh ±40 RPM sai số plateau ±0.5 RPM trên giá treo; giữ 6.000 mẫu log `.noinit` qua RESET + CRC. **Còn mở:** `M6-S03b` chạy dưới tải mặt đất (`L4`). | [`m06/`](https://github.com/Spring-Mustache/control_motor/tree/main/docs/milestones/m06) |
| **M7** | STM32 Công tắc NC + Lái cơ bản | Chuỗi `feature/m7-*` (kế thừa vào M8/M9) | **`L3`** | **Đạt `L3`:** Đọc ổn định 4 công tắc hành trình NC (`PD10/11`, `PF8/5`) chống dội + ngắt EXTI cắt bảo vệ, thoát biên NC an toàn, lái tay PS2 & biên mềm. | [`m07/README.md`](milestones/m07/README.md) |
| **M8** | STM32 Đồng bộ 2 trục lái + VC-02 Rotate | Kế thừa đầy đủ trong nền M9 (`b382354e`) | **`L3`** | **Đạt `L3`:** Phối hợp 2 trục lái AS5600 cùng thời gian đích, tinh chỉnh vùng gần đích `R1`, hoàn tất chuỗi lệnh thoại `Rotate` (`R2 → L1/L2` đủ 5s/10s không bị hủy nhầm bởi RPM bánh thụ động). **Tạm hoãn:** SELECT tự học biên & động học toàn xe. | [`m08/README.md`](milestones/m08/README.md) |
| **M9** | STM32 Giữ góc lái liên tục (Active Hold) | `feature/m9-steering-active-position-hold` — source `b1c1e9c4` (HEAD `7fd8ab82`) | **`L4` định tính** | **Đạt:** Profile 4 (PI vị trí + D vận tốc lọc 60ms) giữ phản lực liên tục tại đích, triệt hiện tượng săn góc (hunting) sau khi ghì rồi thả (người vận hành xác nhận trên xe). **Còn mở:** Chưa có log đo định lượng dòng/nhiệt dài hạn trên MCU. | [`m09/README.md`](milestones/m09/README.md) |
| **M10** | STM32 ↔ PC Raw Ethernet (Win/Ubuntu) | `feature/m10-ethernet-windows-ubuntu` — source `adb381c8` (HEAD `b66badd3`) | **`L1`** (NIC PC `L2`) | **Đạt `L1`:** Bare-metal ARP/ICMP/UDP echo 5005, ETH DMA đặt tại SRAM2 16 KiB MPU non-cacheable, CubeMX-safe patch, link vật lý RJ45 phía Windows lên 100 Mbps (`192.168.10.10/24`). **Còn mở (ĐANG MỞ):** Nạp MCU thật để nghiệm thu ping/UDP Windows (`S01`), Ubuntu (`S02`) và hồi quy (`S03`). | [`m10/README.md`](milestones/m10/README.md) |
| **M11** *(đang mở)* | STM32 USART2 H1/H2 + ESP32-S3 HMI Offline & Xiaozhi AI | `feature/m11-esp32-hmi-ai` (STM32 `36aa4ce1`, ESP32 V1.7 `a3907b00`, HMI baseline `33962c17`) | **`L2`** (`S00–S04` ĐẠT, tiếp `S05`) | **Đạt `L2` (`S00–S04`):** HMI V1.5.1 offline-first; STM32 USART2 IT 10Hz gửi H1; Xiaozhi AI V1.7 (`a3907b00`) hội thoại ổn định, loa `vol=80`, đọc đủ 4 nhóm H1 ngắn gọn & qua đủ 4/4 bài hồi quy `S04.5`. **Kế tiếp (`S05` — Ưu tiên #1):** mở rộng hiển thị **đầy đủ thông số xe offline trên màn hình HMI** (`STOP`, `NC`, `control_mode`, `HOLD`, lỗi an toàn, góc/RAW/sức khỏe `AS5600` cả khi không có target, `PS2`, `VC-02`, `Ethernet M10`) qua khung `H2` tương thích ngược `H1`, sau đó `S06` (tối ưu/soak) & `S07` (release `V2.0`). Web Dashboard & AI hiệu chỉnh HMI để tùy chọn sau. | [`m11/README.md`](milestones/m11/README.md) · [`m11/DEV_LOG.md`](milestones/m11/DEV_LOG.md) |
| **M12** *(đang mở song song M11)* | Distributed Steering Feedback — STM32F103, 2 Koyo, UART một chiều | `feature/m12-distributed-steering` | **L0 một phần (S00 OPEN)** | R02 F103 UART TX 460800 DMA, sửa PB1/PB6 và STM32CubeIDE; audit IOC/generated code xong, tiếp UART RX F767/PCB; chưa build F103, flash, UART link hoặc thay AS5600. | [M12 README](https://github.com/Spring-Mustache/control_motor/tree/feature/m12-distributed-steering/docs/milestones/m12) |
| **Sau M12** *(quy hoạch, chưa đánh số)* | LiDAR/IMU sync, pin, động học & tự hành | Quy hoạch trong `HARDWARE_CURRENT.md` | **PLANNED** | TIM5 1 µs, SPI3 IMU, INA3221, tích hợp điều hướng; không suy đã triển khai. | [`HARDWARE_CURRENT.md`](HARDWARE_CURRENT.md) |
