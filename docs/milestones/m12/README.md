# Milestone M12 — Distributed Steering Feedback System

> Hệ thống phản hồi góc lái phân tán. Đọc [AGENTS.md](../../../AGENTS.md), [PROJECT_OVERVIEW.md](../../PROJECT_OVERVIEW.md), [SYSTEM_CONTRACTS.md](../../SYSTEM_CONTRACTS.md) và [HARDWARE_CURRENT.md trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md) trước khi tiếp tục. Xem [DEV_LOG.md](DEV_LOG.md).

## 1. Mục tiêu & Kết quả Đầu ra Mong muốn

- Hai encoder tuyệt đối Koyo TRD-NA720NWF5M, LEFT/RIGHT, được đọc và giải mã độc lập bởi STM32F103C8T6 Blue Pill; dữ liệu góc, tính hợp lệ, số thứ tự và trạng thái lỗi truyền một chiều qua UART TTL 3,3 V đến STM32F767ZI. F103 chỉ phát dữ liệu, không nhận lệnh.
- F103 là firmware phụ độc lập trong `firmware/stm32/koyo_encoder_f103/`; F767ZI vẫn ở cấu trúc gốc. Không tạo repo hoặc clone thứ hai.
- F767ZI tiếp tục giữ quyền điều khiển motor và bảo vệ cứng; AS5600 và các chức năng M7/M8/M9 giữ nguyên cho tới khi có bằng chứng Koyo đạt và người vận hành duyệt chuyển đổi. H1/HMI M11 và Ethernet M10 giữ nguyên hợp đồng; không cho F103 gửi lệnh motor.
- Giao tiếp đã chốt USER-REPORTED/SOURCE: USART1 F103 PA9 TX, 460800 8N1, TX Only, DMA1 Channel 4 Normal, không transceiver, không dây RX. F767 UART7 PE7 RX (AF8) là **PROPOSED**, chưa sửa IOC F767; xác minh AF/connector/resource DMA/NVIC trước triển khai. Frame binary có CRC, sequence, validity và timeout; 500 Hz/20 ms chỉ là đề xuất sơ bộ chưa nghiệm thu. F767 nhận không blocking, phát hiện stale/invalid/sequence gap; không dùng lại dữ liệu quá hạn hoặc tự khôi phục chuyển động sau lỗi. CAN R01 đã bỏ để đơn giản hóa PCB, không coi là giao thức hiện hành.
- Độ phân giải danh nghĩa Koyo 720 vị trí/vòng (0,5°/vị trí), không đánh đồng độ phân giải với độ chính xác; phải xác nhận datasheet đúng hậu tố, màu dây, nguồn, kiểu ngõ ra, polarity, mã Gray/offset và cơ cấu truyền trước khi cấp nguồn hoặc tích hợp.

## 2. Hiện trạng Bàn Test & Mạch Thật (Bench & Flash Reality)

| Hạng mục | Giá trị thực tế / mức xác nhận |
|---|---|
| **Nhánh làm việc** | `feature/m12-distributed-steering` |
| **Baseline kế thừa M11** | `f9cde4985d0a7eec10eed8f5225eca9c75605f57` (HEAD M11 xác minh 29/12/2026, không đổi nhánh M11) |
| **STM32F767ZI đang nạp** | Hồ sơ M11 ghi `36aa4ce1d1df8d47829fa5ca828ae96ab0086cdb`, chưa tái xác minh trên bàn hiện tại |
| **ESP32-S3 đang nạp** | Hồ sơ M11 ghi `a3907b00b06149b1bf4935f99eb211efece99b8f`, chưa tái xác minh trong phiên M12 |
| **STM32F103 đang nạp** | UNKNOWN — chưa có log flash/DIAG/firmware SHA, không suy từ ZIP |
| **Mốc lùi an toàn (Rollback)** | Giữ nguyên nhánh M11 và hai SHA đã ghi trên; F103 chưa có baseline bench |
| **Phần cứng đang cắm trên bàn** | USER-REPORTED: có Blue Pill, làm CubeMX và gửi ZIP. Chưa xác nhận nguồn, đấu hai Koyo, dây UART hoặc thử góc thật. PA11/PA12 có lịch sử chập theo người dùng, không sử dụng; chưa kết luận nguyên nhân/chip còn tốt |
| **F103 source** | ZIP mới 29/12 generated STM32CubeIDE UART TX Only; IOC nguyên bản lưu Git, Core/Drivers/IDE generated đã audit ngoài Git, chưa import full project |
| **CI / bằng chứng** | S00 đã xong cấu hình F103 và audit generated code, **L0 một phần / OPEN** cho tổng chặng; chưa build F103, chưa L1, L2–L4. Không lấy CI F767/ESP32 thay cho F103 |
| **Điểm dừng hiện hành** | M12-S00: F103 đã Generate Code và audit tĩnh; tiếp theo xác minh và cấu hình UART RX F767ZI, hoàn thiện schematic và target build F103. Chưa build/flash/cấp nguồn motor |

## 3. Tiến độ Từng Chặng (S00..S07) theo Thang L0 → L4

| Chặng | Nội dung | Cấp đạt | Trạng thái & Phần còn mở / tiêu chí |
|---|---|---|---|
| M12-S00 | Kiến trúc, phần cứng, CubeMX F103 | L0 một phần | OPEN: F103 IOC + generated source audit xong (PB1/PB6 Input, STM32CubeIDE, UART TX DMA); tiếp theo UART RX F767/PCB và target build F103 riêng. FW_F1 V1.8.7 hiện trong IOC nhưng LastFirmware=true; giữ USER CODE |
| M12-S01 | Đọc/giải mã 2 encoder | PLANNED | Unit test mapping/Gray/biên/hai encoder độc lập; L1 build, L2 đọc raw & góc bằng tay, không nối motor |
| M12-S02 | Hiệu chuẩn | PLANNED | L2: xác minh polarity, offset, chiều, wrap, tâm và biên, lặp mẫu tĩnh/động; xác nhận độ chính xác và lắp cơ khí |
| M12-S03 | UART F103 → F767 | PLANNED | Chốt frame sync/length/CRC, byte order, scale, validity/seq, timeout; test parser/loopback rồi hai node thật TTL 3,3 V TX/GND; không lệnh motor |
| M12-S04 | Độ trễ / độ bền | PLANNED | Đo rate/jitter/age, lỗi UART/framing/CRC, reset, mất dây và sequence, stale/invalid; không tắc vòng điều khiển F767; tiêu chí số lượng mẫu và ngưỡng sẽ duyệt trước test |
| M12-S05 | Tích hợp phản hồi lái | PLANNED | Shadow compare Koyo với AS5600; chỉ chuyển nguồn feedback sau khi duyệt hiệu chuẩn, interlock và fail-safe; không tự động chuyển nguồn khi lỗi |
| M12-S06 | Hồi quy | PLANNED | L3 giá treo: M7 NC/STOP, M8 Rotate, M9 HOLD, M10 Ethernet, M11 H1/H2 đã có; kiểm tra không thay quyền điều khiển; sensor timeout PWM an toàn |
| M12-S07 | Nghiệm thu xe | PLANNED | L4 dưới tải thật, đủ điều kiện an toàn; dữ liệu định lượng và báo cáo, chỉ khi người vận hành duyệt |

## 4. Hồ sơ / bước tiếp quản

- [DEV_LOG](DEV_LOG.md): M12-R02 UART TX Only, R01 CAN SUPERSEDED_BEFORE_FLASH. Chưa test mạch.
- [Audit ZIP UART hiện hành](reports/M12_S00_UART_AUDIT_2026_12_29.md); [audit ZIP CAN lịch sử](reports/M12_S00_IMPORT_AUDIT_2026_12_29.md).
- [IOC UART hiện hành](../../../firmware/stm32/koyo_encoder_f103/koyo_encoder_f103.ioc) và [hướng dẫn firmware](../../../firmware/stm32/koyo_encoder_f103/README.md).
- M11 vẫn mở tại S05 HMI offline; không sửa tiến độ hoặc source của M11. Chỉ đồng bộ tài liệu toàn dự án lên main. Các mốc LiDAR/IMU/pin/tự hành vẫn quy hoạch sau M12, chưa đánh số/chốt.
