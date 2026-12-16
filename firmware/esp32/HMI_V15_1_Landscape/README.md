# HMI V1.5.1 Landscape — LIVE mặc định, không ngày giờ

Nâng cấp từ V1.5 (LCDWIKI ES3C28P, ESP32-S3 16MB/8MB, ILI9341V / FT6336G). Giữ pin, rotation, touch mapping, canvas 320×240, sơ đồ 4 motor + 2 trục lái, tiếng Việt và font serif. Không đổi source STM32, không ghi GitHub, không gửi lệnh điều khiển xe. Đây là bản firmware Arduino độc lập, chưa tích hợp Xiaozhi thực.

**V1.5.1:** bỏ hẳn nguồn dữ liệu giả lập nội bộ; chỉ LIVE và USB TEST. Mở rộng nút Quay lại lên 62 px, vùng chạm dùng cùng hình chữ nhật với vùng vẽ. Thanh trạng thái hiển thị nguồn đang chọn (STM32 hoặc USB); USB có dữ liệu thử được đánh dấu vàng. Hai ô chế độ ở hàng trên và ba ô Wi-Fi/Độ sáng/Thiết bị ở hàng dưới. Giữ namespace NVS `hmi15` để không mất cấu hình đã lưu.

## 1. Nâng cấp trên máy Windows

1. Giải nén ZIP vào thư mục mới `C:\Users\Home\Downloads\HMI_V15_1_Landscape` (nếu giải nén ở nơi khác, đổi đường dẫn bên dưới). Không ghi đè V1.5.
2. **Giữ font Times New Roman đã tạo**: `UiGlyphs.h` của V1.5 dùng đúng cùng cấu trúc với V1.5.1. Copy file từ thư mục V1.5 trên laptop vào thư mục V1.5.1 (không cần chạy lại Pillow). File mặc định trong ZIP là glyph Liberation Serif có dấu, không phải Times New Roman bản quyền.

```powershell
Copy-Item "$env:USERPROFILE\Downloads\HMI_V15_Landscape\UiGlyphs.h" "$env:USERPROFILE\Downloads\HMI_V15_1_Landscape\UiGlyphs.h" -Force
```

Lệnh chỉ ghi đè bảng glyph trong thư mục V1.5.1, không sửa V1.5. Nếu muốn tạo lại bằng font Windows, chạy tại thư mục V1.5.1: `py .\tools\generate_font.py C:\Windows\Fonts\times.ttf C:\Windows\Fonts\timesbd.ttf`. Không chia sẻ font bản quyền.

3. Mở `HMI_V15_1_Landscape.ino` bằng Arduino IDE. Giữ ESP32 Core 3.3.12, ESP32S3 Dev Module, CPU 240 MHz, Flash 16MB, OPI PSRAM, USB CDC On Boot Enabled, USB Mode Hardware CDC and JTAG, DFU Disabled, Core Debug Level None, Erase All Flash Disabled. Giữ partition scheme trước nếu đủ dung lượng ứng dụng. COM3 hoặc kiểm tra cổng thực tế. Thư viện Adafruit GFX/ILI9341/BusIO như cũ.
4. Verify. Nếu thành công, Upload theo quyết định người vận hành, ESP32 chỉ cấp nguồn USB, chưa nối STM32/motor. Bản Xiaozhi trước đã bị thay bằng HMI; chưa có backup đã xác minh. Không erase toàn flash.

## 2. Hành vi và kiểm thử

- Khởi động hoặc reset luôn LIVE, kể cả đã từng chọn USB TEST. UART chưa nhận: STM32 chưa kết nối, các giá trị `--`; không tự sinh số giả. Góc lái, pin, encoder, PWM chỉ có khi bit validity tương ứng được set và frame còn fresh. `0 RPM` chỉ khi bit hợp lệ và giá trị đúng 0. Chấm xanh chỉ có nghĩa có dữ liệu/cục bộ hợp lệ, không phải chứng nhận motor an toàn. Nếu mất frame hợp lệ >1000 ms, giá trị biến mất ở lần vẽ tiếp theo (mục tiêu 200 ms). Nếu frame hợp lệ nhưng clear bit, nhóm báo Không hợp lệ; module chưa có trong H1 báo Chưa tích hợp.
- 8 tab: Tổng quan, Truyền động, Đánh lái, Cảm biến, Nguồn điện, Kết nối, Cảnh báo, Cài đặt. Giữ swipe ngang, nhấn module, vuốt dọc ở chi tiết, AI/Back. AI hiện đọc bằng chữ (không gọi LLM, không phát tiếng), dữ liệu và trạng thái cùng model; chế độ thử luôn có nhãn vàng USB TEST.
- Bỏ ngày, giờ, nguồn thời gian và NTP, bỏ lệnh TIME/Clock. Chạm vùng uptime để xem thời gian ESP32 hoạt động, UART và Wi-Fi online. Uptime từ timer đơn điệu, không cần mạng. Chạm vùng kết nối để xem chi tiết. Thời gian online của từng cảm biến riêng chưa khả dụng vì H1 không truyền heartbeat riêng.
- Nhấn Cài đặt ở thanh dưới hoặc nhãn chế độ ở góc trên. 5 ô: LIVE / USB TEST (chọn riêng, không tự chuyển), Wi-Fi bật/tắt, độ sáng (25/50/75/100%), Thiết bị (RAM/PSRAM trống, phiên bản, tình trạng lưu cấu hình, AI/Bluetooth chưa tích hợp). Home về tổng quan. Chế độ kiểm thử không lưu qua reset. Độ sáng và lựa chọn Wi-Fi lưu NVS namespace hmi15; Wi-Fi mặc định tắt lần đầu. Độ sáng PWM cần xác minh trên LCD thật.
- Wi-Fi độc lập với HMI/UART, không NTP. Chưa làm bàn phím/chọn danh sách SSID trên LCD, Bluetooth, web dashboard, âm lượng/TTS. Dữ liệu an toàn/HOLD/NC/lỗi chưa được H1 cung cấp; không tự hiện OK. H1 không đủ để phân biệt mất riêng từng thiết bị nếu UART vẫn gửi; cần mở rộng sender/protocol khi tích hợp hệ thống.

## 3. Kiểm thử USB (CDC Enabled)

Đóng Serial Monitor, mở PowerShell tại thư mục V1.5.1:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Send-Hmi.ps1 -Port COM3 -Mode Test
```

Màn hình chuyển USB TEST (dữ liệu thử), nhận H1 có CRC mỗi ~100 ms. Dừng Ctrl+C, quan sát `--` sau timeout, trở lại LIVE bằng màn hình hoặc `-Mode Live`. Không còn chế độ sinh dữ liệu giả bên trong ESP32. H1 không nhận lệnh motor, sender C tham chiếu không đổi.

## 4. Wi-Fi tùy chọn

Không cần Wi-Fi để làm bài test. Khi muốn cấu hình mạng, dùng lệnh (tại thư mục V1.5.1, đóng Serial Monitor):

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Send-Hmi.ps1 -Port COM3 -Mode WiFi
```

Script yêu cầu xác nhận YES trước khi lưu, sau đó hỏi SSID/mật khẩu tại laptop. Mật khẩu không in ra, không gửi chat, nhưng được lưu cục bộ trong NVS **không mã hóa** trên thiết bị này. Không dùng mật khẩu nhạy cảm hoặc chia sẻ bản dump Flash. Chỉ Wi-Fi 2.4GHz tương thích ESP32-S3; không hỗ trợ portal/enterprise trong bản này. Chưa có xác nhận lệnh USB ngoài quan sát LCD. Tắt/bật lại ở Cài đặt hoặc `-Mode WiFiOff` / `-Mode WiFiOn`; khi có mạng đã lưu và Wi-Fi bật, firmware thử kết nối lại khi boot. `-Mode ForgetWiFi` tắt Wi-Fi và xóa khóa mạng của ứng dụng (không phải xóa an toàn toàn bộ flash hoặc dữ liệu các firmware trước). Không NTP và không truy cập dịch vụ AI. Mất Wi-Fi không làm HMI đổi nguồn dữ liệu.

## 5. UART thật (giai đoạn sau)

Xem PROTOCOL.md. 115200 8N1, STM32 PD5 CN11-41 TX -> GPIO44 ESP RX, GND chung phù hợp, nguồn riêng qua USB. Chưa nối ESP TX GPIO43 vào STM32; có thể phát log boot. Không nối 5V giữa board. Kiểm tra đúng giắc và logic 3,3 V; không cấp motor. USART2 chưa tích hợp vào STM32, giữ nguyên gate M10/I2C timing; không tự Generate Code hay flash firmware điều khiển xe.

## 6. Kiểm thử và giới hạn

Kiểm thử host C/C++: 8 tab, nút Quay lại mở rộng và hitbox đồng bộ, 5 ô cài đặt, font width, tách receiver USB/UART, module, AI/HMI, CRC, parser, duplicate, timeout, validity, 0 vs --, trạng thái trước/sau mất link, Unicode, uptime, C sender tương thích. Chưa Verify thật với ESP32 Core 3.3.12, chưa có BIN/HEX, chưa chạy LCD/Wi-Fi/PWM/NVS/USB thật, không xác nhận heap/FPS hoặc cảm ứng. Không phải bản Final toàn hệ thống. Không tự cập nhật ngày giờ hay NTP; sau này Xiaozhi/TLS có thể cần thời gian nội bộ, độc lập với giao diện.
