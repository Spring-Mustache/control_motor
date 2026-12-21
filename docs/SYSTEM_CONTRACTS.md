# Hợp đồng Hệ thống & Bất biến Liên Phân hệ (`SYSTEM_CONTRACTS.md`)

> **Tài liệu Bước 1 (Luật Cố định Toàn Xe):** Mọi chỉnh sửa ở bất kỳ Milestone nào (`M10`, `M11`, `M12+` hoặc khi quay lại bảo trì `M6–M9`) **bắt buộc** tuân thủ các hợp đồng dưới đây để tính năng mới không bao giờ phá hỏng các phân hệ đã hoạt động.

---

## 1. Hợp đồng An toàn & Phân quyền Điều khiển Động cơ (STM32F767ZI)

1. **Thứ tự ưu tiên cứng (từ cao xuống thấp):**
   `Cắt khẩn cấp STOP / Ngắt hành trình NC (EXTI) > Tay cầm PS2 > Khẩu lệnh VC-02 > Giữ vị trí M9 Active Hold > Idle (PWM = 0)`.
2. **Bảo vệ công tắc hành trình NC (`PD10`, `PD11`, `PF8`, `PF5`):**
   - Đấu kiểu **thường đóng nối GND (`NC -> GPIO Pull-up, COM -> GND`)**: trạng thái an toàn = `LOW`; chạm biên hoặc **đứt dây công tắc** = `HIGH` (kích cạnh `RISING` ngắt EXTI).
   - Khi chạm biên, tuyệt đối chặn chiều đi sâu vào biên; chỉ cho phép lệnh thoát ngược ra ngoài theo đúng cổng an toàn đã kiểm chứng ở M7/M8. Không bao giờ đảo cực tính hoặc tắt kiểm tra NC để "chạy thử nhanh".
3. **Cách ly tuyệt đối các kênh Giám sát / Mạng thử nghiệm khỏi Động cơ:**
   - **ESP32 HMI, Xiaozhi AI (MCP) và Web Dashboard (M11):** Chỉ đọc (`read-only`). Không có bất kỳ tập lệnh điều khiển động cơ hay lệnh `reboot` từ xa nào được phép đi từ ESP32/Cloud xuống STM32. Khi ESP32 treo, sập nguồn, mất Wi-Fi hoặc rút dây UART, STM32 phải tiếp tục vận hành và bảo vệ độc lập 100%.
   - **M10 Raw Ethernet (`192.168.10.20`):** Trong phạm vi M10 chỉ xử lý ARP, ICMP ping và UDP echo cổng `5005` (tối đa 1 khung/vòng lặp); không nhận lệnh PWM/motor.
4. **Bàn giao quyền M9 Active Hold ↔ Lệnh chuyển động mới:**
   - Khi có lệnh hợp lệ mới từ PS2 hoặc VC-02 (bao gồm `Rotate`), M9 HOLD phải nhường quyền ngay lập tức, xóa tích phân `I` và cắt lease trước khi bộ điều khiển mới ghi giá trị PWM đầu tiên. Khi `STOP`, lỗi cảm biến hoặc mất mẫu quá hạn, xóa `I` và đưa PWM về `0`.

---

## 2. Hợp đồng Thời gian thực, Bộ nhớ & CubeMX trên STM32F767ZI

1. **Không làm nghẽn vòng lặp điều khiển chính (`while (1)` trong `Core/Src/main.c`):**
   - Cấm dùng hàm truyền thông chờ nghẽn (như `HAL_UART_Transmit` blocking dài, chờ mạng TCP/HTTP, hoặc quét thêm giao dịch I2C dư thừa ngoài chu kỳ cảm biến) bên trong vòng lặp điều khiển bánh và lái.
   - Bộ gửi telemetry H1 (`Services/Src/m11_hmi_tx.c`) chỉ lấy bản chụp biến sẵn có trong vùng khóa ngắt cực ngắn (lưu/khôi phục `PRIMASK`), định dạng chuỗi ngoài vùng khóa ngắt, gửi qua **`HAL_UART_Transmit_IT` trên `USART2` ở 10 Hz**, và **bỏ lượt ngay nếu `gState != HAL_UART_STATE_READY`** (không dồn bù gây nghẽn).
2. ** Rào chắn STM32CubeMX (`.ioc` & Sinh mã):**
   - **I2C1 & I2C2 (2 cảm biến góc AS5600):** Phải giữ chuẩn **Standard Mode 100 kHz với thanh ghi `Timing = 0xB0420F13`** (ở PCLK1 48 MHz) cùng cơ chế Bus Recovery. *Cảnh báo:* Giao diện CubeMX GUI khi mở lại thường tự tính lại thành `0x20303E5D` hoặc `0x2010091A` — nếu chạy `Generate Code`, bắt buộc đối chiếu `git diff` và khôi phục `0xB0420F13` (được khóa tự động bởi CI guard).
   - **Thư mục `Services/` & cấu hình `.cproject`:** Toàn bộ module người dùng viết thêm (M10 Ethernet `m10_eth_*`, M11 H1 sender `hmi_tx.*`, `m11_hmi_tx.*`...) đặt trong `Services/Inc` và `Services/Src`, chỉ gắn các lời gọi ngắn bên trong cặp thẻ `/* USER CODE BEGIN ... */` của `main.c`. Khi CubeMX sinh lại code, phải đảm bảo `.cproject` giữ nguyên đường dẫn build `Services` ở **cả hai cấu hình `Debug` và `Release`**, và `extern UART_HandleTypeDef huart3;` nằm trong `USER CODE BEGIN EV`.
3. **Vùng nhớ Ethernet DMA & Bộ đệm RAM Log:**
   - **ETH DMA (`M10`):** Các descriptor và buffer RX/TX Ethernet bắt buộc đặt tại **`SRAM2` (16 KiB, non-cacheable qua cấu hình `M10_ETH_ConfigMPU()` trước `MX_ETH_Init()`)** theo đúng `STM32F767ZITX_FLASH.ld`, tránh lỗi sai lệch dữ liệu do D-Cache hoặc DTCM.
   - **RAM Log (`M6-S03`):** Vùng `.noinit` lưu 6.000 mẫu + CRC phục vụ xuất CSV sau `RESET`; không ghi đè vùng section này.
4. **Định danh Firmware nhúng trên STM32:**
   - Mọi bản build STM32 đều nhúng `Core/Inc/firmware_build_id_generated.h` (sinh bởi `tools/stamp_firmware_build.ps1`, kiểm tra bởi [`verify_firmware_build_identity.py`](../tools/verify/verify_firmware_build_identity.py)) để xuất dòng `M8S00_FW,proto=1,sha=<40-hex>,...` khi disarm.

---

## 3. Hợp đồng Phần cứng & Kiến trúc Phần mềm trên ESP32-S3 (`ES3C28P`)

1. **Chia sẻ duy nhất một chủ sở hữu Bus `I2C_NUM_0` (`GPIO16` SDA, `GPIO15` SCL):**
   - Cảm ứng điện dung **FT6336G (`0x38`)** và chip giải mã âm thanh **ES8311 (`0x18`)** nằm chung trên cùng một đường dây I2C vật lý.
   - `Arduino Wire` khởi tạo và giữ quyền sở hữu `I2C_NUM_0` suốt vòng đời chạy để quét cảm ứng màn hình; `BoardAudio` **chỉ mượn handle có sẵn** qua `i2c_master_get_bus_handle(I2C_NUM_0, &bus)`, tuyệt đối không khởi tạo bus I2C lần thứ hai và không hủy bus khi đóng phiên thoại.
2. **Đường âm thanh ES8311 & Khuếch đại loa (`GPIO1`):**
   - I2S0 chuẩn Philips Stereo 16-bit / 16 kHz local: `MCLK = GPIO4`, `BCLK = GPIO5`, `WS = GPIO7`, `DOUT = GPIO8`, `DIN = GPIO6`.
   - Chân bật công suất loa **`AMP_EN = GPIO1` là mức thấp tích cực (active-low)**: luôn kéo `HIGH` (tắt tiếng/mute) khi rảnh và khi đang thu micro để tránh ù/vọng; chỉ kéo `LOW` khi thực sự giải mã và phát gói âm thanh TTS, kéo lại `HIGH` ngay khi phát xong hoặc hủy.
3. **Tách biệt hoàn toàn Cổng Telemetry `UART0` và Cổng Chẩn đoán `USB CDC/JTAG`:**
   - **Telemetry H1 từ STM32:** Đi qua `Serial0` tại **`RX = GPIO44, TX = GPIO43`** (`115200 8N1`). *Lưu ý quan trọng:* Mapping thực chạy trong code/mạch là `Serial0.begin(115200, SERIAL_8N1, 44, 43)` — giữ nguyên sơ đồ dây đã chạy thực tế, không đảo dây theo nhãn in khác nhau của tài liệu hãng; tháo dây UART khi nạp flash ESP32. Tuyệt đối không in log debug ra `UART0`.
   - **Log hệ thống & Lệnh chẩn đoán/cấu hình (`WIFI`, `DIAG`, `VOL`, `TALK`, `STOP`, `LIVE`, `USB`):** Chỉ đi qua cổng **USB Serial/JTAG / CDC (`COM3` trên máy vận hành)**.
4. **Quyền riêng tư, Chế độ Offline-first & Định danh Firmware ESP32:**
   - Không có Wi-Fi hoặc không có Internet, toàn bộ giao diện HMI và đọc H1 từ STM32 vẫn hoạt động bình thường 100%; mặc định khởi động ở chế độ `LIVE`.
   - Không thu âm nền, không tự động đẩy luồng telemetry xe lên đám mây, không tự động OTA. Chỉ khi người vận hành ở chế độ `LIVE` + `Wi-Fi Online` và chủ động kích hoạt `Talk`, một phiên làm việc tạm thời mới mở và cung cấp công cụ MCP chỉ-đọc `self.vehicle.read_telemetry`. Khi đang ở chế độ `USB TEST`, MCP từ chối cấp dữ liệu thử như dữ liệu xe thật.
   - Mọi bản build V1.7 nhúng hằng `HMI_FW_GIT_SHA` và tự báo cáo qua lệnh `DIAG` (`DIAG fw=<sha> ...`) mà không bao giờ in mật khẩu Wi-Fi, token hay mã kích hoạt.

---

## 4. Hợp đồng Khung truyền Dữ liệu Liên Phân hệ

### 4.1 Giao thức `H1 v1` (STM32 `USART2 PD5` → ESP32 `UART0 GPIO44`)
- **Vật lý & Tần suất:** `115200 8N1`, TTL 3.3 V, một chiều, danh định `10 Hz`, tối đa `255` byte trước `LF`.
- **Khung ASCII & CRC:**
  ```text
  H1,seq,valid,rpmLU,rpmLD,rpmRU,rpmRD,pwmLU,pwmLD,pwmRU,pwmRD,encLU,encLD,encRU,encRD,angleL,angleR,targetL,targetR,rawL,rawR,mVmain,mVpc*CCCC\n
  ```
  - `CCCC`: `CRC-16/CCITT-FALSE` (`init=0xFFFF`, `poly=0x1021`, `xorout=0x0000`, không đảo bit) tính trên toàn bộ chuỗi ASCII trước dấu `*`.
  - `valid` (`0..255`): `bit0..3` = `LU, LD, RU, RD`; `bit4` = lái Trái + AS5600 L; `bit5` = lái Phải + AS5600 R; `bit6` = pin chính; `bit7` = pin PC. Nhóm nào thiếu cảm biến/hết hạn mẫu phải xóa bit về `0` và điền giá trị `0` (HMI hiển thị `--`, MCP trả `null`, không bịa số giả).
  - **Timeout phía HMI:** Quá `1000 ms` không nhận khung hợp lệ mới → đánh dấu stale (`Mất kết nối`, xóa toàn bộ số động thành `--`); nhận khung hợp lệ mới → tự động phục hồi.
  - Đặc tả đầy đủ và vector kiểm thử cố định: [`firmware/esp32/HMI_V15_1_Landscape/PROTOCOL.md`](../firmware/esp32/HMI_V15_1_Landscape/PROTOCOL.md) (file nguồn C/C++ của sender `Services/Src/hmi_tx.c` phải khớp byte-for-byte với bản tham chiếu được kiểm trong CI).

### 4.2 Giao thức `M10 Raw Ethernet` (STM32 `CN14 RJ45` ↔ Laptop)
- **Địa chỉ tĩnh:** Laptop `192.168.10.10/24` ↔ STM32 `192.168.10.20/24`, MAC cục bộ `02:6D:31:30:00:01` (ghi đè trong `USER CODE BEGIN MACADDRESS` trước `HAL_ETH_Init`), gọi `HAL_ETH_SetMDIOClockRange` và tính checksum ICMP/UDP bằng phần mềm.
- **Dịch vụ M10:** Trả lời ARP, ICMP Echo (ping) và UDP Echo tại cổng `5005` (kiểm thử qua `tools/capture/m10_udp_echo_test.ps1`).
