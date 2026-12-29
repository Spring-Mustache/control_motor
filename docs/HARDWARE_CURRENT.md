# HARDWARE CURRENT — Hồ sơ kết nối phần cứng toàn dự án

**Cập nhật 29/12/2026 — SOURCE IOC / USER-REPORTED / HARDWARE PLAN / DOCS ONLY.** Xem mục 9 cho M12; các trạng thái lịch sử ở phần dưới giữ nguyên. Hồ sơ giữ nguyên quy hoạch ngày 11/12 và bổ sung bằng chứng HMI tại mục 6; quy hoạch UART tại thời điểm 17/12 chưa triển khai trên STM32; xem cập nhật 21/12 ở cuối mục 8. Đây là tài liệu phần cứng toàn cục, độc lập với milestone; bản quy hoạch chưa phải sơ đồ nguyên lý nghiệm thu hoặc CubeMX đã triển khai.

- Repo: Spring-Mustache/control_motor. Nguồn chuẩn duy nhất của hồ sơ phần cứng hiện hành là `docs/HARDWARE_CURRENT.md` trên `main`; nhánh M10 chỉ là nơi đọc source baseline lúc lập hồ sơ.
- Source baseline đã đọc: [`adb381c8`](https://github.com/Spring-Mustache/control_motor/commit/adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d); [control_motor.ioc](https://github.com/Spring-Mustache/control_motor/blob/adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d/control_motor.ioc), blob `7b986efbe6e68ff98fec408c092ca8b83c025de0`.
- Đối chiếu thêm Core/Inc/main.h, Core/Src/stm32f7xx_hal_msp.c, UM1974 Rev 11 bảng 21 trang 70–71. Có 66 mục chân vật lý và 6 mục ảo trong IOC; 16 GPIO đề xuất dưới đây khác nhau và không có trong danh sách chân vật lý đã cấu hình. Đây là kiểm tra xung đột theo IOC, không thay thế kiểm tra alternate function, board revision/solder bridge, dây thật, DMA, clock và CubeMX.
- Quy ước LEFT/RIGHT theo dự án, không suy vị trí LiDAR từ số serial. SOURCE = đọc từ repo; USER-REPORTED = người vận hành báo hoặc ảnh SOPAS; PROPOSED = quy hoạch chưa triển khai.

## 0. Quy tắc toàn cục — áp dụng khi tiếp tục hoặc cải tiến bất kỳ milestone nào

1. Luôn đọc file này từ **main tại HEAD thực tế** trước khi đọc hoặc sửa milestone, kể cả khi được yêu cầu quay lại M6/M7/M8/M9. Không đọc bản copy trên nhánh cũ như cấu hình phần cứng mới nhất.
2. Phân biệt (a) phần cứng thực tế được người vận hành xác nhận, (b) cấu hình source/IOC của từng firmware tại SHA cụ thể, (c) quy hoạch phần cứng chưa triển khai. Bảng SOURCE dưới đây chỉ xác nhận baseline đã đọc, không xác nhận mọi nhánh hoặc firmware đang nạp có cùng cấu hình.
3. Khi cải tiến milestone cũ, đọc IOC/source và tài liệu lịch sử tại HEAD/SHA mục tiêu, đối chiếu file này. Nếu có khác biệt, báo rõ chân, ngoại vi, điện áp, thiết bị và tác động đến an toàn/tương thích; không tự áp quy hoạch mới vào firmware cũ hoặc thay phần cứng đã nghiệm thu. Chỉ sửa những phần được người vận hành cho phép.
4. Mọi cập nhật phần cứng chung ghi vào file này trên main, kèm ngày, nguồn bằng chứng và mức xác nhận. Milestone chỉ ghi các yêu cầu triển khai, ngoại lệ hoặc snapshot theo SHA cần tái lập, trỏ bằng URL tới main hoặc SHA lịch sử; không duy trì bản pin map toàn cục song song.
5. Cập nhật tài liệu phần cứng không tự chuyển milestone, không đồng nghĩa sửa IOC, firmware, nạp firmware hay hardware PASS. Giữ các nhánh lịch sử và bằng chứng kiểm thử; không merge main vào nhánh cũ chỉ để lấy tài liệu.

Nguồn lịch sử của bản quy hoạch đầu tiên: [snapshot 11/12/2026 tại commit 50c3e886](https://github.com/Spring-Mustache/control_motor/blob/50c3e886f602c8bd503a396813fc31bc01806598/docs/HARDWARE_CONNECTION_UPDATE_2026_12_11.md). Tài liệu này thay thế vai trò hồ sơ phần cứng hiện hành của snapshot đó, không xóa lịch sử.

## 1. Kết nối hiện hành — SOURCE, giữ nguyên

### Sáu động cơ DC 775 và encoder

| Motor | PWM | Timer PWM | DIR | Encoder A | Encoder B | Encoder peripheral |
|---|---|---|---|---|---|---|
| LEFT UP (LU) | PE5 | TIM9_CH1 | PE3 | PC6 | PC7 | TIM8 |
| LEFT DOWN (LD) | PF6 | TIM10_CH1 | PF13 | PA15 | PB3 | TIM2 |
| RIGHT UP (RU) | PF7 | TIM11_CH1 | PF12 | PE9 | PE11 | TIM1 |
| RIGHT DOWN (RD) | PE6 | TIM9_CH2 | PE4 | PB4 | PB5 | TIM3 |
| TURN LEFT (TL) | PB15 | TIM12_CH2 | PD14 | PD12 | PD13 | TIM4 |
| TURN RIGHT (TR) | PF9 | TIM14_CH1 | PF10 | PG12 | PE1 | LPTIM1 |

Hai cụm driver LEFT/RIGHT có đầu cấp nguồn riêng theo người vận hành. Giữ nguyên đường STOP, NC, quyền điều khiển, PWM/DIR, encoder, giới hạn bảo vệ và M9 HOLD. Không tự đổi mức điện áp tín hiệu encoder/driver khi chưa đối chiếu phần cứng.

### Cảm biến, điều khiển và giao tiếp

| Thiết bị | GPIO / chức năng |
|---|---|
| AS5600 LEFT | PB10 I2C2_SCL, PB11 I2C2_SDA |
| AS5600 RIGHT | PB8 I2C1_SCL, PB9 I2C1_SDA |
| LIMIT_L_MIN / MAX (NC) | PD10 EXTI10 / PD11 EXTI11 |
| LIMIT_R_MIN / MAX (NC) | PF8 EXTI8 / PF5 EXTI5 |
| PS2 | PA5 SPI1_SCK, PA6 SPI1_MISO, PD7 SPI1_MOSI, PA4 CS |
| VC-02 | PG14 USART6_TX, PG9 USART6_RX (hướng STM32) |
| Ethernet LAN8742A onboard | PA1 REF_CLK, PA2 MDIO, PC1 MDC, PA7 CRS_DV, PC4 RXD0, PC5 RXD1, PG11 TX_EN, PG13 TXD0, PB13 TXD1 |
| ST-LINK VCP | PD8 USART3_TX, PD9 USART3_RX |
| SWD | PA13 SWDIO, PA14 SWCLK |
| USB OTG FS | PA8 SOF, PA9 VBUS, PA10 ID, PA11 DM, PA12 DP; PG6 power switch, PG7 overcurrent |
| LED / USER | PB0 LD1, PB7 LD2, PB14 LD3, PC13 USER/EXTI13 |
| Clock | PH0/PH1 HSE, PC14/PC15 LSE |

Không tái phân bổ các chân hệ thống dù một số ngoại vi chưa dùng trong ứng dụng.

## 2. Bảng GPIO mở rộng — PROPOSED, chưa đưa vào IOC

| STM32 | CubeMX / peripheral dự kiến | Tín hiệu / hướng phía STM32 | ST Morpho |
|---|---|---|---|
| PA0 | TIM5_CH1 Input Capture | HOKUYO_SYNC_IN | CN11-28 |
| PA3 | TIM5_CH4 Input Capture | SICK_SYNC_IN | CN12-37 |
| PG3 | GPIO_EXTI3 | LIDAR_SYNC_AUX_IN (dự phòng thứ ba) | CN11-44 |
| PC10 | SPI3_SCK | IMU_SCK | CN11-1 |
| PC11 | SPI3_MISO | IMU_MISO | CN11-2 |
| PC12 | SPI3_MOSI | IMU_MOSI | CN11-3 |
| PD2 | GPIO_Output | IMU_CS | CN11-4 |
| PG2 | GPIO_EXTI2 | IMU_DRDY | CN11-42 |
| PF14 | I2C4_SCL | BAT_MON_SCL | CN12-50 |
| PF15 | I2C4_SDA | BAT_MON_SDA | CN12-60 |
| PD5 | USART2_TX | HMI_TX (ra ESP RX) | CN11-41 |
| PD6 | USART2_RX | HMI_RX (từ ESP TX) | CN11-43 |
| PD4 | USART2_RTS | HMI_RTS dự phòng | CN11-39 |
| PD3 | USART2_CTS | HMI_CTS dự phòng | CN11-40 |
| PD0 | CAN1_RX | CAN_RX dự phòng, từ transceiver | CN11-57 |
| PD1 | CAN1_TX | CAN_TX dự phòng, tới transceiver | CN11-55 |

Tổng 16 GPIO quy hoạch: 2 SYNC + 1 SYNC dự phòng + 5 IMU + 2 I2C4 + 4 USART2 + 2 CAN1. Chưa cần bật toàn bộ ngoại vi dự phòng. Không có xung đột tên chân trong IOC tại source baseline. Kiểm tra AF theo STM32F767 datasheet, xác nhận board/connector thực tế (đặc biệt PA0) và resource DMA/NVIC trước khi khóa schematic hoặc Generate Code. Không coi chân chưa phân bổ là chắc chắn sử dụng được.

## 3. LiDAR và timestamp

- Thiết bị có: Hokuyo UTM-30LX-EW và 2 SICK TiM571-2050101 (P/N 1075091). Vai trò/vị trí cuối cùng và số LiDAR dùng đồng thời chưa chốt; PA0 cho Hokuyo, PA3 cho một SICK; PG3 là dự phòng nếu dùng SICK còn lại.
- Hokuyo 40 Hz (25 ms), NPN open collector; SICK 15 Hz (~66,67 ms), PNP SYNC/device-ready, chân 2 của M12 nguồn. Hai SYNC đều là output, không nối chung và không cấp thẳng mức công nghiệp vào GPIO 3,3 V. Chọn mạch giao tiếp tương ứng, có bảo vệ/cách ly phù hợp, xác minh polarity, độ rộng xung và hành vi lỗi theo manual và đo thực tế. SICK nguồn pin 1 dương 9–28 VDC, pin 3 GND; pin 4/5 NC không đấu. Xác minh số chân/cáp trước cấp nguồn.
- TIM5 free-running 32 bit, clock APB1 timer dự kiến 96 MHz theo IOC (xác nhận clock runtime/TIMPRE), PSC=95, ARR=0xFFFFFFFF, 1 us/tick, tràn ~4294,967 s (~71,58 phút). CH1/CH4 capture độc lập, không reset timer theo SYNC. PG3 EXTI đọc TIM5: có latency/jitter khác Input Capture. IMU DRDY và odometry cũng cần timestamp cùng cơ sở thời gian. Xử lý wrap, cạnh xung, overcapture, lỗi SYNC và ghép đúng frame Ethernet. Không ép hai LiDAR quay cùng pha. Cần ánh xạ đồng hồ STM32 ↔ laptop; RTK nối laptop không tự tạo hardware time sync cho MCU.
- Dữ liệu scan đi qua Ethernet switch tới laptop (không qua STM32); RTK GNSS qua USB/serial trực tiếp laptop, 0 GPIO STM32. Không biến việc đồng bộ thành yêu cầu bắt buộc cho LiDAR hoạt động.

### Nhật ký kết nối LiDAR (USER-REPORTED / ảnh SOPAS)

| Thiết bị | S/N | MAC | Firmware | IP thử nghiệm | TCP |
|---|---|---|---|---|---|
| SICK #1 | 17170282 | 00:06:77:25:DB:D7 | V2.54-22.06.16 | 192.168.0.30 | 2112 |
| SICK #2 | 17190799 | 00:06:77:25:F4:1F | V2.54-22.06.16 | 192.168.0.31 | 2112 |

Laptop khi test LiDAR: 192.168.0.100/24. SICK #1 online và xem scan, RSSI được bật trong lần thử; đường dài biến mất khi dùng tay che hướng đo, chưa nghiệm thu tầm xa/vết trầy. SICK #2 nhận diện USB, Device OK, đổi IP bằng SOPAS, ping được qua Ethernet; người vận hành báo đã kết nối được sau hướng dẫn lưu IP. Chưa có nghiệm thu scan định lượng của #2 hoặc thử cả hai đồng thời. Driver SDD không phải firmware; không nâng cấp/reset khi chưa cần.

**Không nhầm subnet thử LiDAR với M10:** source M10 đang dùng STM32 192.168.10.20/24 và IP laptop mục tiêu lịch sử 192.168.10.10/24, UDP echo 5005. Chưa thống nhất lại IP cho mạng chung, chưa đổi firmware. Trước tích hợp phải chốt một subnet hoặc cấu hình định tuyến/multi-IP phù hợp, xác minh IP không trùng. Ping SICK không phải ping STM32 hay M10 HARDWARE PASS.

## 4. IMU

Dành SPI3 riêng, CS PD2 (mức idle theo model), DRDY PG2 (EXTI2). Model IMU, nguồn/logic, SPI mode/tốc độ, DRDY polarity, ODR, DMA, FIFO và hiệu chuẩn chưa chốt. Giữ AS5600 trên I2C1/I2C2 riêng. Ưu tiên lấy mẫu không chặn vòng motor; 100–1000 Hz chỉ là dải thiết kế tham khảo, không phải thông số đã nghiệm thu.

## 5. Giám sát hai pin — INA3221 hiện có

Người vận hành dự kiến pin chính LiFePO4 7S cho xe và pin Li-ion 6S cấp inverter/laptop. Chỉ theo dõi hai pin, không cần đo riêng bus driver LEFT/RIGHT hoặc 5 V lúc này; kênh còn lại để trống, dự phòng hàn sau.

| Kênh | Mục tiêu |
|---|---|
| CH1 | V_BAT_MAIN: LiFePO4 7S (22,4 V danh định; 25,55 V nếu 3,65 V/cell) |
| CH2 | V_BAT_PC: Li-ion 6S (21,6 V danh định; 25,2 V nếu 4,2 V/cell) |
| CH3 | Không lắp kết nối đo; dự phòng |

I2C4 PF14/PF15, logic 3,3 V, nguồn nuôi module dự kiến 3,3 V nếu module hỗ trợ, pull-up đúng mức và địa chỉ xác minh. **Chưa được đấu trực tiếp các đầu đo vào hai pack:** INA3221 giới hạn common-mode 26 V, dự phòng khi đầy chỉ 0,45/0,8 V; xung tái sinh có thể quá áp. Chọn front-end giảm áp/bảo vệ phù hợp và hiệu chuẩn hoặc cảm biến dải cao hơn; không cho dòng tổng sáu động cơ đi qua shunt/module nhỏ. Ba kênh chung GND, không cách ly. Không tự nối âm hai pack/BMS/inverter để đo; phải kiểm tra topology, hoặc đo cách ly/độc lập. Chỉ đo điện áp không cho SOC chính xác, đặc biệt LiFePO4: nếu mục tiêu % dung lượng cần Smart BMS/SOC hoặc coulomb counting đã hiệu chuẩn. Không tự chọn ngưỡng cắt pin/chức năng bảo vệ. Mạch đo và model BMS chưa chốt; có thể dự phòng I2C4 cho giải pháp thay thế.

## 6. HMI ESP32-S3 LCD 2.8 inch

Board người vận hành chọn theo ảnh sản phẩm: LCDWIKI/QDtech ES3C28P (cảm ứng điện dung, 240×320); model/revision silkscreen và giắc board thật vẫn cần đối chiếu. HMI xử lý LCD, web dashboard qua Wi-Fi, có thể dùng loa cảnh báo; không đảm nhiệm điều khiển motor trong giai đoạn đầu.

| STM32 | ESP32-S3 ES3C28P (theo tài liệu hãng, xác nhận giắc thật) |
|---|---|
| PD5 / USART2_TX | GPIO44 / UART0_RX |
| PD6 / USART2_RX | GPIO43 / UART0_TX |
| GND tín hiệu | GND tín hiệu |
| Nguồn HMI | 5 V ổn áp riêng qua USB-C, theo yêu cầu board; không cấp 5 V vào GPIO |

UART TTL 3,3 V, TX/RX nối chéo, dây ngắn tránh dây motor. UART0 cũng có thể dùng log/boot/programming; phân tách console và telemetry, không cho log làm hỏng protocol. Xác minh chân connector/rail trước hàn; không nối hai nguồn 5 V đang cấp độc lập gây backfeed. GPIO2/3/14/21 có mở rộng theo hãng (GPIO3 strapping), I2C GPIO15 SCL/16 SDA dùng chung ngoại vi onboard. LCD thuộc ESP32, không chiếm thêm GPIO STM32. Đề xuất UART 921600 8N1 + DMA STM32, kiểm nghiệm từ baud thấp trước; binary framing, CRC, sequence, timestamp, timeout/stale; gửi 256 byte × 50 Hz ~12,8 kB/s (ví dụ ~13,9% tải UART). Không chờ HMI trong vòng motor, khi ESP32 treo/reset/mất Wi-Fi STM32 vẫn bảo vệ độc lập. RTK/SLAM cần dữ liệu từ laptop nếu muốn hiển thị trên HMI. Chưa tích hợp sender USART2 vào STM32; HMI ESP32 đã có source baseline V1.5.1 trên nhánh M11, xem cập nhật bên dưới.

Dự phòng header AUX: 5V (chỉ nếu đúng nguồn board), GND, TX PD5, RX PD6, RTS PD4, CTS PD3, CAN_H, CAN_L. ES3C28P hiện chỉ dùng TX/RX/GND và cấp nguồn phù hợp; RTS/CTS không bắt buộc, CAN chưa dùng. PD0/PD1 là logic CAN1, **không phải CAN_H/L**; cần transceiver, termination/topology đúng, ESP32 TWAI cũng cần transceiver. Nếu dây dài/nhiễu, cân nhắc CAN hoặc RS485, không tự bật bus. HMI đã chọn nhưng chưa nghiệm thu kết nối UART giữa hai board.

### Cập nhật HMI 17/12/2026 — SOURCE / USER-REPORTED

- Người vận hành duyệt M11 từ M10; source Arduino HMI V1.5.1 tại [33962c17](https://github.com/Spring-Mustache/control_motor/tree/33962c1717effb9c1c2f6ef9dc38c53084046bcc/firmware/esp32/HMI_V15_1_Landscape), giữ 19 tệp gốc, không đổi IOC STM32. [Hồ sơ M11](https://github.com/Spring-Mustache/control_motor/tree/33962c1717effb9c1c2f6ef9dc38c53084046bcc/docs/milestones/m11).
- USER-REPORTED (log esptool): ESP32-S3 QFN56 rev0.2, Flash 16 MB quad 3.3 V, embedded PSRAM 8 MB, USB-Serial/JTAG, Secure Boot và Flash Encryption disabled; COM3 trong phiên thử. Model ES3C28P theo lựa chọn/tài liệu hãng, silkscreen/giắc thật vẫn cần xác minh. Không lưu MAC, Wi-Fi credential hay dump.
- SOURCE LCD ILI9341V: CS10 DC46 SCK12 MOSI11 MISO13 BL45; FT6336G SDA16 SCL15 RST18 INT17, I2C addr 0x38; AMP_EN GPIO1. Đây là chân trong HmiApp.cpp của baseline, không phải đo độc lập. Landscape 320x240, font serif có dấu, LIVE mặc định + USB TEST, bỏ DEMO/ngày giờ/NTP, giữ uptime, Wi-Fi tùy chọn. V1.5 LCD/USB receipt và V1.5.1 UI tạm ổn USER-REPORTED; chưa exact target build/flash hoặc timeout trên LCD.
- H1 ban đầu thử 115200 8N1, 10 Hz, ASCII CRC-16/CCITT-FALSE, validity mask, sequence, timeout >1000ms; GPIO44 nhận UART0, GPIO43 TX chưa nối; PD5 CN11-41 -> GPIO44 và GND chung phù hợp, USB cấp nguồn riêng; không nối 5V. 921600/DMA là quy hoạch tối ưu sau khi đo. USART2 chưa có trong IOC, chưa đấu nối/flash/telemetry thật từ STM32. H1 chưa có heartbeat/fault từng module; không suy timeout là motor hỏng. AI và web chưa tích hợp. Không thêm RTC chỉ cho màn hình.

## 7. Kiến trúc tổng thể và bước tiếp theo

- STM32: motor, encoder, AS5600, NC, PS2, VC-02, odometry, IMU, SYNC, đo pin; Ethernet tới laptop; telemetry tới HMI.
- Laptop: LiDAR qua switch, RTK trực tiếp, SLAM/sensor fusion/điều hướng; không bật quyền điều khiển motor qua mạng trong M10 bring-up hiện tại.
- ESP32-S3: LCD/Web/Wi-Fi, giám sát read-only trước.
- Tải CPU/jitter, RAM, DMA, loss/timeout chưa đo; chưa cần MCU phụ để san tải điều khiển motor; M12 bổ sung node F103 chuyên đọc Koyo, ESP32 vẫn là HMI.
- Trước khóa PCB: đối chiếu connector/board thật, AF CubeMX, clock/DMA/NVIC, mạch level shifting SYNC, power/ground/EMI và đầu đo pin; chốt IMU; chốt network; cập nhật schematic và tài liệu sau khi có bằng chứng. Trước code/flash: theo gate M10 trong PROJECT_CURRENT và handoff; giữ M9 và dữ liệu local. Không dùng bản quy hoạch này để tự flash hoặc thử motor.

## 8. Nguồn tham chiếu

- [IOC tại baseline](https://github.com/Spring-Mustache/control_motor/blob/adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d/control_motor.ioc), [main.h](https://github.com/Spring-Mustache/control_motor/blob/adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d/Core/Inc/main.h), [HAL MSP](https://github.com/Spring-Mustache/control_motor/blob/adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d/Core/Src/stm32f7xx_hal_msp.c).
- ST UM1974 Rev 11, Table 21 (tài liệu dự án); [STM32F767ZI](https://www.st.com/en/microcontrollers-microprocessors/stm32f767zi.html) datasheet và alternate functions cần đối chiếu lại trước sản xuất.
- [SICK TiM571-2050101](https://www.sick.com/media/pdf/4/44/444/dataSheet_TiM571-2050101_1075091_en.pdf); [SICK operating instructions](https://www.sick.com/media/docs/2/02/602/operating_instructions_tim55x_56x_57x_58x_2d_lidar_sensors_en_im0097602.pdf).
- [TI INA3221](https://www.ti.com/product/INA3221).
- [LCDWIKI ES3C28P](https://www.lcdwiki.com/2.8inch_ESP32-S3_Display), [schematic](https://www.lcdwiki.com/res/ES3C28P/2.8inch_ESP32-S3_Display_Schematic.pdf).
- Nguồn USER: trao đổi về kết nối GPIO, ảnh sản phẩm HMI, ảnh SOPAS/tem LiDAR và kết quả ping được báo trong phiên làm việc tháng 12/2026. Không nâng kết quả này thành nghiệm thu phần cứng toàn xe.

### Cập nhật M11 21/12/2026 — USART2 H1 & Audio ES8311 (`L2` Bench)

- **STM32 `USART2` (`PD5` TX, `PD6` RX, AF7, 115200 8N1, NVIC 15/0, không DMA):** Đã tích hợp vào `control_motor.ioc` và `Services/Src/m11_hmi_tx.c` tại `51645de4` / `36aa4ce1` (vẫn bảo toàn `I2C1/I2C2 Timing = 0xB0420F13`). Bench `L2` giữa hai bo xác nhận HMI LIVE nhận khung H1, ngắt kết nối khi Suspend và tự phục hồi khi Resume.
- **ESP32-S3 `ES3C28P` Audio & Shared `I2C0`:** Cấu hình `I2C_NUM_0` dùng chung (`SDA=16`, `SCL=15`: `Wire` sở hữu cho cảm ứng `FT6336G 0x38`, `BoardAudio` mượn handle cho `ES8311 0x18`), `I2S0` (`MCLK=4`, `BCLK=5`, `WS=7`, `DOUT=8`, `DIN=6`) và `AMP_EN=GPIO1` active-low đã chạy hội thoại Xiaozhi tiếng Việt đầu-cuối trên mạch thật tại `337ad8d6` (`L2`, Wi-Fi 2.4 GHz Online); âm lượng mặc định ES8311 nâng từ `35` lên `80` (NVS `vol`) ở bản cập nhật kế tiếp.


## 9. Lịch sử 29/12/2026 — M12-R01 CAN (SUPERSEDED_BEFORE_FLASH; không dùng làm pin map hiện hành)

> Phần dưới giữ lịch sử R01. Cấu hình hiệu lực cho M12 là mục 10 UART R02.

- SOURCE: [IOC gốc F103 tại M12-R01](https://github.com/Spring-Mustache/control_motor/blob/17cfabf064cb0358cd69fb565efa0848e6d005e1/firmware/stm32/koyo_encoder_f103/koyo_encoder_f103.ioc), CubeMX 6.15.0 FW_F1 1.8.7, Git blob ea7e8f0dbc8afd26cb997aa28058f4b457dc626f, audit generated main.c/MSP từ ZIP 28/12. [Hồ sơ M12](https://github.com/Spring-Mustache/control_motor/tree/feature/m12-distributed-steering/docs/milestones/m12). L0 một phần, chưa build hoặc bench. Không ghi đè cấu hình F767ZI và AS5600 đã có.
- USER-REPORTED: lựa chọn STM32F103C8T6 Blue Pill, 2 Koyo TRD-NA720NWF5M, CAN liên MCU, 5 V nguồn ngoài cho Blue Pill; PA11/PA12 từng được báo chập đường USB, không dùng cho CAN. Chưa kiểm chứng đấu dây/cấp nguồn/flash, nguyên nhân lỗi USB, trạng thái encoder/cáp/transceiver.

| Bit GPIO F103 | LEFT | RIGHT |
|---|---|---|
| G0 | PA0 | PB5 |
| G1 | PA1 | PB6 (EXTI6 trong IOC gốc, cần Input) |
| G2 | PA2 | PB7 |
| G3 | PA3 | PA8 |
| G4 | PA4 | PB15 |
| G5 | PA5 | PB10 |
| G6 | PA6 | PB11 |
| G7 | PA7 | PB12 |
| G8 | PB0 | PB13 |
| G9 | PB1 (EXTI1 trong IOC gốc, cần Input) | PB14 |

- 18 GPIO Input + 2 GPIO EXTI rising, toàn bộ No Pull trong source. Mục tiêu 20 GPIO Input No Pull, pull-up ngoài 2,2 kΩ về 3V3 mỗi tín hiệu chỉ sau khi xác nhận NPN open-collector và mức điện đúng datasheet. Kiểm chứng chính xác nguồn và màu dây, polarity, Gray code/offset, mốc góc cơ khí trước cấp nguồn. Độ phân giải danh nghĩa 720 vị trí/vòng (0,5°) chưa kiểm nghiệm độ chính xác. Nguồn Blue Pill 5V/GND theo board thật, tránh backfeed USB; không cấp 5 V vào 3V3 hay điện áp công nghiệp vào GPIO. Không chốt nguồn encoder chỉ từ trao đổi chưa đo.

| Ngoại vi F103 | Chân / thông số SOURCE |
|---|---|
| CAN1 | PB8 RX (Input No Pull), PB9 TX (AF PP High), remap AFIO; APB1 36 MHz, 1 Mbps, Prescaler=2, BS1=15, BS2=2, SJW=1, sample 88,89%; Normal, ABOM và AutoRetransmission Enable |
| CAN NVIC | TX 2/0, RX0 1/0, SCE 1/0, RX1 không bật |
| USART1 debug | PA9 TX, PA10 RX, 115200 8N1 |
| SWD | PA13/PA14, Serial Wire |
| Clock | PD0/PD1 HSE 8 MHz theo cấu hình, PLL x9, SYSCLK/APB2 72 MHz, APB1 36 MHz |
| USB | PA11/PA12 không sử dụng |

- PROPOSED F767ZI: CAN1 PD0 RX (CN11-57), PD1 TX (CN11-55) theo mục 2; baseline IOC M11 f9cde498 chưa bật CAN, APB1 48 MHz; tính timing riêng, kiểm AF/board revision; cần CAN transceiver mỗi node, 120 Ω tại hai đầu bus, dây CANH/CANL xoắn và ground reference phù hợp thiết kế. Không nối logic RX/TX trực tiếp sang CANH/L. Frame ID/validity/sequence, 500 Hz, timeout 20 ms mới là thiết kế sơ bộ; phải đo độ trễ, lỗi và stale. F103 không nhận quyền motor; F767 bảo toàn STOP/NC, AS5600, H1 và vòng điều khiển không chặn. Chưa chuyển nguồn phản hồi góc lái.
- Project F103 giữ độc lập dưới `control_motor/firmware/stm32/koyo_encoder_f103/`; IOC gốc EWARM, cần đổi STM32CubeIDE và các tùy chọn generator trước build. Không thay IOC gốc F767ZI.


## 10. Cập nhật 29/12/2026 — M12-R02: STM32F103 + hai Koyo + UART TX Only (SOURCE IOC / PROPOSED / USER-REPORTED)

**Ưu tiên mục 10 thay mục 9 cho PCB và firmware M12.** CAN R01 không còn dùng trong M12; PD0/PD1 F767 vẫn là chân dự phòng chưa triển khai CAN. Không dùng CAN transceiver/termination cho UART TTL. [IOC R02](https://github.com/Spring-Mustache/control_motor/blob/3d745b513a39589aa3d98524f6a59f0465b38c3d/firmware/stm32/koyo_encoder_f103/koyo_encoder_f103.ioc), Git blob `4b7cf2a505e3e6629513a92738320b0a982c5627`; [audit ZIP](https://github.com/Spring-Mustache/control_motor/blob/3d745b513a39589aa3d98524f6a59f0465b38c3d/docs/milestones/m12/reports/M12_S00_UART_AUDIT_2026_12_29.md). SOURCE kiểm tra IOC/generated C từ ZIP, chưa build/bench.

| Bit encoder F103 | LEFT | RIGHT |
|---|---|---|
| G0 | PA0 | PB5 |
| G1 | PA1 | PB6 |
| G2 | PA2 | PB7 |
| G3 | PA3 | PA8 |
| G4 | PA4 | PB15 |
| G5 | PA5 | PB10 |
| G6 | PA6 | PB11 |
| G7 | PA7 | PB12 |
| G8 | PB0 | PB13 |
| G9 | PB1 | PB14 |

20 GPIO Input No Pull, PB1/PB6 đã sửa EXTI. Giữ quy hoạch pull-up 2,2 kΩ về 3,3 V từng ngõ ra Koyo sau xác minh đúng model NPN open-collector, dây/nguồn/mức điện thực tế. Không cấp điện áp công nghiệp vào GPIO.

| Ngoại vi F103 | SOURCE / kết nối dự kiến |
|---|---|
| USART1 TX | PA9 AF Push Pull High, 460800 8N1, asynchronous, UART_MODE_TX, no flow control |
| PA10 | IOC vẫn gán USART1_RX, receiver tắt; không nối PCB |
| DMA TX | DMA1 Channel 4, Memory To Peripheral, Normal High, MemInc Enable, PeriphInc Disable, Byte/Byte |
| NVIC | DMA1 Channel4 và USART1 IRQ 2/0; SysTick 15 |
| CAN | Bỏ hoàn toàn khỏi F103 IOC; PB8/PB9 dự phòng |
| SWD | PA13 SWDIO, PA14 SWCLK |
| Clock | HSE PD0/PD1, PLL x9, SYSCLK/APB2 72 MHz, APB1 36 MHz |
| USB | PA11/PA12 không sử dụng |
| Nguồn | 5 V vào Blue Pill theo board thật; 3V3 cho pull-up; GND tham chiếu; tránh USB backfeed |

- **USER-REPORTED:** F103 node chỉ phát dữ liệu, không nhận lệnh hay điều khiển. Hai dây truyền thông dự kiến: F103 PA9 TX → F767 RX TTL 3,3 V và GND chung phù hợp thiết kế. Đi dây ngắn cùng GND, tránh nguồn/motor, kiểm nhiễu trước nghiệm thu. Không cần transceiver hoặc termination trong phương án UART TTL này.
- **PROPOSED F767ZI:** UART7 PE7 RX (AF8) chưa phân bổ trong IOC nền M11; chưa cấu hình hoặc kiểm chân connector/DMA/IRQ. Không đổi USART2 H1, USART3 VCP, USART6 voice, I2C AS5600, STOP/NC hoặc PWM. Chốt frame/CRC/seq/validity/timeout và đo jitter/age; 500 Hz và timeout 20 ms mới là đề xuất. F767 RX không blocking, từ chối dữ liệu stale/invalid; không tự phục hồi motor sau mất dữ liệu. Chưa thay feedback AS5600.
- Project con `control_motor/firmware/stm32/koyo_encoder_f103/` sử dụng STM32CubeIDE FW_F1 V1.8.7. R02 lưu IOC, generated source audit ngoài Git; chưa nhập full project/Drivers, chưa build hoặc nạp. Không tự Generate Code trên IOC F767 root.
