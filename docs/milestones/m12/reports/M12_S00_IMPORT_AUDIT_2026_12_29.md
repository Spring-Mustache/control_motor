# M12-S00 — Audit project F103 do người vận hành cung cấp (29/12/2026)

## Nguồn / tính toàn vẹn

- ZIP `koyo_encoder_f103.zip` (17.339.304 byte, 914 file thường, 899 file dưới Drivers; kích thước giải nén toàn archive 68.687.802 byte), kiểm tra CRC ZIP không lỗi.
- SHA256 ZIP: `ad80f1dc41715415f7a2cd37d9bfbc2b8962a9c3b055a89f6eada86338c4af3a`.
- IOC 7066 byte, CRLF, SHA256 `ec6b8533b94e7e6c2a0af3f5988396133fc2bb90e0a79fd29450eab0b321ed56`; Git blob `ea7e8f0dbc8afd26cb997aa28058f4b457dc626f`. File trên Git giữ nguyên bytes.
- Generated main.c SHA256 `24339a363f012bdd5e8dda48c56b79434a5b802fb5ffefa9492fe8f9765819d3`; MSP SHA256 `5d7d6811b546860ca4e3d406e935b70c42a5dd7fb3333ef21cd479bfd5c01a33`. Generated Core/Drivers/EWARM chỉ audit từ ZIP, chưa đưa toàn bộ vào Git, không tuyên bố đã import full project.
- CubeMX 6.15.0 / DB 6.0.150, FW_F1 1.8.7, LQFP48, STM32F103C8T6.

## Kết quả đối chiếu SOURCE (file ZIP, không phải mạch thật)

- 20 bit được phân bổ đúng theo pin map đã chốt, ngoại trừ mode PB1/L_G9 và PB6/R_G1 là GPIO_EXTI rising (IOC GPXTI1/6 và main.c GPIO_MODE_IT_RISING); NVIC EXTI không bật. 18 bit còn lại input; mọi chân đọc No Pull. Phải sửa 2 chân về GPIO_Input.
- CAN remap `__HAL_AFIO_REMAP_CAN1_2()`, PB8 input no pull, PB9 AF push-pull high; clock APB1 36 MHz; Prescaler 2, BS1=15, BS2=2, SJW=1, 1 Mbps, sample 88,89%. Generated main.c AutoBusOff=ENABLE, AutoRetransmission=ENABLE; Normal. TX IRQ 2/0, RX0 1/0, SCE 1/0, RX1 chưa bật. SYS Serial Wire, HSE 8 MHz theo cấu hình, PLL x9; USART1 PA9/PA10 115200 8N1.
- ProjectManager.TargetToolchain=EWARM V8.32; CoupleFile=false, DeletePrevious=true, LastFirmware=true, LibraryCopy=0, KeepUserCode=true. Generated code nằm trong main.c và EWARM project; chưa có project CubeIDE. Cần chọn STM32CubeIDE, cố định FW_F1 1.8.7, chọn copy necessary, tách peripheral .c/.h, giữ USER CODE, không xóa file ngoài ý muốn.
- main.c mới init GPIO/CAN/UART/clock, vòng lặp trống; không có HAL_CAN_Start, filter, notification hoặc TX application. Không có bằng chứng đọc raw, Gray decode, giao tiếp, build hoặc flash.
- F767ZI IOC baseline M11 `f9cde4985d0a7eec10eed8f5225eca9c75605f57`: không có CAN1 đang cấu hình, PD0/PD1 chưa xuất hiện trong pin config, APB1 48 MHz, I2C1/I2C2 Timing=0xB0420F13. CAN1 PD0/PD1 vẫn PROPOSED theo HARDWARE_CURRENT, cần AF/connector/clock thực; không copy prescaler F103. Không đổi F767ZI tại R01.
- Không dùng bảng màu dây, nguồn Koyo, logic Gray hay offset từ trao đổi như dữ kiện hardware đã nghiệm thu; phải đối chiếu datasheet đúng model và bench. 5 V cho Blue Pill qua chân 5V (theo mạch thật), pull-up 2,2 kΩ về 3V3 chỉ khi xác minh output tương thích; không cấp điện áp công nghiệp vào GPIO; nguồn ngoài/USB không backfeed.

## Gate trước thử

Sửa IOC trong thư mục firmware con, xác nhận generated diff, thiết lập CI target F103 riêng và artifact hash/identity, không ghi đè root F767. Thử input không motor, xác minh điện áp và pin thực. Chưa có kết quả L1/L2; các chỉ tiêu thiết kế CAN/timeout còn cần duyệt.
