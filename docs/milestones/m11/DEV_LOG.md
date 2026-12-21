# Sổ Tiến hóa Phiên bản & Phản hồi Thực nghiệm M11 (`DEV_LOG.md`)

> **Quy tắc Trợ lý (khóa bởi CI [`verify_repo_architecture.py`](../../../tools/verify/verify_repo_architecture.py)):**
> 1. Mỗi bước phát triển `M11-Rk` phải ghi rõ **cải tiến từ bước nào (`SHA`)**, **làm gì / sửa gì**, và **kết quả thực tế người vận hành xác nhận (Được gì / Không được gì)**.
> 2. Ngay khi người vận hành báo kết quả thử mạch, trợ lý tự động khép sổ `PENDING_USER_TEST → USER_TESTED` trước hoặc cùng lúc với bước cải tiến kế tiếp. Chỉ duy nhất phiên bản mới nhất ở cuối sổ được phép mang trạng thái `PENDING_USER_TEST`.

---

## 0. Đúc kết Lũy kế & Các Hướng Đã Loại Bỏ (Cấm Lặp Lại)

- **Không nạp firmware Xiaozhi gốc (stock) đè lên ESP32:** Bản stock `78/xiaozhi-esp32` cho `ES3C28P` chưa hỗ trợ cảm ứng `FT6336G` và làm mất toàn bộ giao diện dashboard HMI + bộ nhận H1. Mọi phát triển AI phải tích hợp trên ứng viên tách riêng `firmware/esp32/HMI_V17_Xiaozhi` (giữ nguyên `HMI_V15_1_Landscape` làm mốc đối chiếu).
- **Không khởi tạo bus `I2C_NUM_0` hai lần:** Cảm ứng `FT6336G (0x38)` và codec âm thanh `ES8311 (0x18)` dùng chung `GPIO16` SDA / `GPIO15` SCL. `Arduino Wire` đã giữ bus; `BoardAudio` bắt buộc mượn handle qua `i2c_master_get_bus_handle(I2C_NUM_0, &bus)`.
- **Không đảo cấu hình chân `Serial0` theo nhãn tài liệu hãng:** Trên mạch và code thực tế đã chạy thông với STM32 bằng `Serial0.begin(115200, SERIAL_8N1, 44, 43)` (GPIO44 RX, GPIO43 TX). Giữ nguyên sơ đồ dây đã chạy, chỉ tháo dây UART lúc nạp flash ESP32.
- **Không để âm lượng DAC ES8311 ở mức `35`:** Giá trị `35/100` tương ứng khoảng `-32.5 dB`, làm tiếng loa thực tế bị nhỏ chỉ còn ~10–20% so với bản stock (`70`). Mức chuẩn mới là mặc định `80` lưu NVS và cho phép chỉnh nóng `VOL <0..100>`.
- **Không để CubeMX ghi đè `I2C1/2 Timing` hoặc xóa `Services`:** Mỗi lần chạm `.ioc` trên STM32 phải giữ `Timing = 0xB0420F13` và đường dẫn `Services` ở cả `Debug` lẫn `Release`.
- **Không lưu file tải về hay log ra ngoài thư mục `control_motor`:** Mọi gói nạp ESP32 đặt trong `firmware/esp32/HMI_V17_Xiaozhi/build/`, log đặt trong `logs/m11/`.

---

## [M11-R01] Commit `33962c1717ef` — Nhập baseline HMI V1.5.1 Landscape offline-first & kiểm thử H1
- **Cải tiến từ:** Khởi tạo nhánh `feature/m11-esp32-hmi-ai` từ nền M10 `b66badd37c6a` (giữ nguyên 100% STM32).
- **Commit này làm gì / thay đổi gì:**
  - Nhập nguyên vẹn 19 file baseline `firmware/esp32/HMI_V15_1_Landscape` (dashboard ngang `320x240`, mặc định `LIVE`, tách chế độ `USB TEST`, không cần Wi-Fi/NTP, lưu độ sáng NVS, kèm C sender tham chiếu `hmi_tx.c` và bộ unit test host C/C++).
  - Thiết lập pipeline CI `verify-m11-hmi.yml` kiểm tra host C/C++, cú pháp PowerShell `Send-Hmi.ps1` và biên dịch đích Arduino ESP32-S3 3.3.12 (run `49873658971` SUCCESS).
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `USER_TESTED` | Cấp bằng chứng: **`L2`**
  - ✅ **Được gì (Đạt):** 7/7 hạng mục thao tác trên màn hình thật đạt yêu cầu — `USB TEST` nhận dữ liệu mượt; dừng gửi >1s tự xóa số động về `--` và báo `Mất kết nối`; gửi lại tự phục hồi; chuyển về `LIVE` cách ly hoàn toàn dữ liệu giả từ USB; tắt Wi-Fi vẫn nhận dữ liệu bình thường; 4 mức độ sáng đổi tốt và giữ đúng mức 50% sau khi rút/cắm nguồn USB; khởi động lại mặc định vào `LIVE`.
  - ❌ **Không được gì (Hạn chế còn lại):** Mới kiểm bằng luồng dữ liệu từ PC qua USB, chưa nối dây UART với STM32 thật; trang AI mới là giao diện chờ bằng chữ, chưa có hội thoại giọng nói Xiaozhi.
  - 💡 **Nhận định & Hướng xử lý tiếp:** Giữ đóng băng `HMI_V15_1_Landscape` làm mốc hồi quy, chuyển sang `S03` mở `USART2` và viết bộ gửi H1 không chặn trên STM32.

---

## [M11-R02] Commit `36aa4ce1d1df` — Tích hợp `USART2` (`PD5`/`PD6`) & bộ gửi H1 `10 Hz` không chặn trên STM32
- **Cải tiến từ:** `M11-R01` (`33962c1717ef`, qua bước cấu hình `.ioc` bảo toàn I2C timing tại `51645de4fe31`).
- **Vì sao phải cải tiến:** Cần đường truyền telemetry `H1` thực từ STM32F767ZI sang ESP32 HMI ở chế độ `LIVE` mà không gây trễ vòng điều khiển 6 động cơ hoặc làm lệch cấu hình M9/M10.
- **Commit này làm gì / thay đổi gì:**
  - Cấu hình `USART2` (`PD5` TX, `PD6` RX, `115200 8N1`, NVIC `15/0`, không DMA) trong `control_motor.ioc`, khôi phục `I2C1/I2C2 Timing = 0xB0420F13` và bảo toàn build `Services` cho Debug/Release (`51645de4fe31`).
  - Thêm `Services/Src/hmi_tx.c` và bộ lập lịch `Services/Src/m11_hmi_tx.c` gọi ở cuối vòng lặp chính: sao chép nhanh snapshot biến sẵn có (bảo toàn `PRIMASK`), định dạng khung `H1,...*CRC16` ngoài vùng khóa ngắt, phát qua `HAL_UART_Transmit_IT` ở `10 Hz`, tự bỏ lượt nếu UART đang bận, xóa bit `valid` cho nhóm dữ liệu quá hạn hoặc chưa có cảm biến. CI `49998014241` & `49998014242` SUCCESS.
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `USER_TESTED` | Cấp bằng chứng: **`L2`**
  - ✅ **Được gì (Đạt):** Build & chạy Debug trên STM32F767ZI thật (bo rời không gắn motor/cảm biến) nối sang ESP32 HMI V1.5.1 ở chế độ `LIVE`; màn hình nhận kết nối từ STM32, bấm `Suspend` trên STM32 thì màn hình báo mất kết nối và bấm `Resume` thì tự phục hồi ngay.
  - ❌ **Không được gì (Hạn chế còn lại):** Trên bàn test chưa gắn motor, encoder và cảm biến góc AS5600 nên chưa kiểm được độ chính xác số đo vật lý & jitter dưới tải (`S03.5/7/8` tạm hoãn); các biến đếm xem qua cửa sổ Live Expressions lúc debug có giá trị hiển thị bất thường chưa rõ nguyên nhân nên chưa dùng làm bằng chứng tốc độ phát; HMI vẫn chưa có giọng nói AI.
  - 💡 **Nhận định & Hướng xử lý tiếp:** Khóa yên mã nguồn STM32 tại `36aa4ce1d1df` để giữ nền ổn định; chuyển sang `S04` xây dựng ứng viên ESP32 `HMI_V17_Xiaozhi` tích hợp thoại Xiaozhi + âm thanh `ES8311` + MCP đọc H1.

---

## [M11-R03] Commit `337ad8d60a0f` — Ứng viên `V1.7-alpha` tích hợp Xiaozhi AI tiếng Việt, ES8311/Opus & MCP H1 chỉ-đọc
- **Cải tiến từ:** `M11-R02` (`36aa4ce1d1df`, qua các bước dựng mã & sửa cảnh báo biên dịch `a39515c` → `607ddd2`).
- **Vì sao phải cải tiến:** Đưa hội thoại giọng nói tiếng Việt Xiaozhi và công cụ đọc snapshot H1 lên bo `ES3C28P` mà không đánh mất giao diện cảm ứng HMI và không vi phạm ranh giới an toàn motor.
- **Commit này làm gì / thay đổi gì:**
  - Tạo dự án độc lập `firmware/esp32/HMI_V17_Xiaozhi` trên nền **ESP-IDF 5.5.5 + Arduino 3.3.12 component**, dùng `esp_xiaozhi 0.2.0`, `esp_codec_dev 1.6.2`, `esp_audio_codec 2.7.0`.
  - Tái sử dụng chung model/font/parser H1 từ `HMI_V15_1_Landscape`; mượn bus `I2C_NUM_0` cho `ES8311`, điều khiển `AMP_EN` (`GPIO1` active-low), mã hóa/giải mã `Opus 16 kHz`, luồng thoại bấm tay `Talk / Stop / Cancel` (thu tối đa 12s) và đăng ký MCP tool chỉ-đọc `self.vehicle.read_telemetry` (chặn `USB TEST`).
  - Đóng gói đầy đủ 4 phân vùng flash theo `flasher_args.json` kèm `SHA256SUMS.txt` (`package_candidate.py`). CI 3/3 (`50014594651`, `50014594645`, `50014594613`) SUCCESS.
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `USER_TESTED` | Cấp bằng chứng: **`L2`**
  - ✅ **Được gì (Đạt):**
    - Đợt thử 1 (17/12): Nạp thành công lên ESP32 `COM3`, LCD khởi động mượt vào giao diện `V1.7-alpha`, cảm ứng vào trang `AI - Xiaozhi` và nút `Talk` phản hồi `AI needs LIVE + Wi-Fi` khi chưa có mạng.
    - Đợt thử 2 (21/12): Xác định đúng nguyên nhân chưa vào mạng là NVS chưa có SSID. Sau khi gửi `WIFI <SSID>|<mật khẩu>` qua `COM3`, máy kết nối **`Wi-Fi Online`** ngay (`IP 192.168.1.100`, `RSSI -54 dBm`, tự lưu NVS); tài khoản `xiaozhi.me` nhận diện khớp sẵn thiết bị (không yêu cầu nhập lại mã kích hoạt). Khi bấm `Talk` → nói câu tiếng Việt → bấm `Stop`, **đã nghe được Xiaozhi trả lời qua loa** (chứng minh toàn bộ chuỗi NTP → HTTPS bootstrap → MCP init → kênh âm thanh → micro MEMS/ES8311 → Opus → TTS → loa đã thông suốt).
  - ❌ **Không được gì (Lỗi / Hạn chế phát sinh):**
    1. **Âm lượng loa cực nhỏ:** Tiếng Xiaozhi phát ra chỉ đạt khoảng **10–20%** âm lượng bình thường trước đó của loa (nguyên nhân gốc trong code: `BoardAudio.cpp` đặt cứng `esp_codec_dev_set_out_vol(dev_, 35)` ~ `-32.5 dB`, thấp hơn rất nhiều so với mức mặc định `70` của bản stock).
    2. **Cổng USB `COM3` dễ rớt & thiếu điều khiển nóng:** Khi chạm tay lên màn hình dễ rung cáp gây ngắt `ClearCommError` trên script đọc thô, đồng thời chưa có lệnh USB để xem nhanh trạng thái (`DIAG`), chỉnh âm lượng nóng (`VOL`) hay kích `TALK`/`STOP` từ bàn phím.
    3. **Hàng đợi gói âm thanh TTS mỏng:** `audioQueue` chỉ cấp 12 gói trên DRAM nội (~0.72 giây), có nguy cơ tràn gói nếu server đẩy burst TTS nhanh.
  - 💡 **Nhận định & Hướng xử lý tiếp:** Nâng âm lượng mặc định lên `80` + lưu NVS + cho chỉnh nóng qua USB, đưa `audioQueue` 48 gói lên PSRAM, bổ sung lệnh `DIAG`/`TALK`/`STOP` kèm console tự reconnect.

---

## [M11-R04] Commit `1a947277bcb4` — Nâng âm lượng loa ES8311 lên `80`, hàng đợi PSRAM 48 gói & lệnh USB `DIAG/VOL/TALK`
- **Cải tiến từ:** `M11-R03` (`337ad8d60a0f`).
- **Vì sao phải cải tiến:** Khắc phục trực tiếp lỗi tiếng loa nhỏ 10–20%, chống tràn hàng đợi TTS và bổ sung điều khiển/chẩn đoán qua USB `COM3` không cần chạm tay.
- **Commit này làm gì / thay đổi gì:**
  - `BoardAudio.h/.cpp`: nâng âm lượng mặc định `open(int outVol=80)` và thêm `setVolume(int)` chỉnh trực tiếp thanh ghi DAC ES8311.
  - `VoiceAgent.h/.cpp`: cấp phát `audioQueue` tĩnh **48 gói trên PSRAM** (~2.9s audio, fallback 16 gói DRAM), áp dụng đổi âm lượng ngay trong vòng phát TTS, thêm log từng chặng + mức đỉnh micro `micPeak` + đếm gói `rx/drop/dec` + log gọi MCP (không in bất kỳ bí mật nào).
  - `HmiAppV17.cpp` + `m11_ai_console.py`: lưu `vol` trong NVS (`hmi15`), thêm lệnh USB `DIAG`, `VOL <0..100>`, `TALK`, `STOP`, `CANCEL`, `AI`, `HOME` và script console tự kết nối lại khi `COM3` chập chờn. CI 3/3 (`50774763058`, `50774763056`, `50774763143`) SUCCESS.
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `SUPERSEDED_BEFORE_FLASH` | Cấp bằng chứng: **`L1`**
  - ⏸️ **Lý do thay thế trước khi nạp:** Trước khi nạp `1a947277bcb4`, người vận hành yêu cầu quy hoạch và triển khai đồng bộ luôn **kiến trúc chuẩn toàn repo (`M0 → Mn`)** để mọi thao tác nạp/lưu log nằm gọn 100% trong `control_motor`, firmware tự khai báo mã Git SHA qua `DIAG`, và CI tự khóa quy trình ghi sổ `DEV_LOG.md`. Toàn bộ cải tiến âm thanh/PSRAM/USB của `M11-R04` được gộp nguyên vẹn sang `M11-R05` để người vận hành chỉ cần nạp một lần.

---

## [M11-R05] Commit `HEAD` — Hoàn thiện kiến trúc chuẩn toàn repo, nhúng `FW_GIT_SHA` vào ESP32 `DIAG` & công cụ nạp 1-lệnh trong `control_motor`
- **Cải tiến từ:** `M11-R04` (`1a947277bcb4`).
- **Vì sao phải cải tiến:** Đáp ứng yêu cầu của người vận hành về tối ưu hóa quy trình làm việc liên phiên cho toàn bộ dự án (`M0 → Mn`), đóng dấu phiên bản firmware trực tiếp lên ESP32 và gom toàn bộ quy trình kiểm hash/nạp/thu log về đúng 1 lệnh gọn bên trong `control_motor`.
- **Commit này làm gì / thay đổi gì:**
  - **Firmware ESP32 V1.7 (`CMakeLists.txt`, `HmiAppV17.cpp`):** Kế thừa toàn bộ bản sửa âm lượng `vol=80` + `audioQueue` PSRAM 48 gói + lệnh USB của `M11-R04`, đồng thời nhúng hằng `HMI_FW_GIT_SHA` lúc build để lệnh `DIAG` in ra ngay `DIAG fw=<12-char-sha> ...` giúp mọi phiên chat xác thực chính xác bản firmware đang chạy trên bo.
  - **Công cụ 1-lệnh trong `control_motor` (`tools/flash/flash_esp32_ci.ps1`, `tools/capture/esp32_hmi_console.py`):** Tự động tải/nhận gói CI vào `firmware/esp32/HMI_V17_Xiaozhi/build/`, đối chiếu nghiêm ngặt `SOURCE_SHA.txt` & `SHA256SUMS.txt`, đọc `flasher_args.json` nạp `COM3` (giữ nguyên Wi-Fi/volume trong NVS) và mở console tự reconnect ghi log vào `logs/m11/`.
  - **Kiến trúc tri thức & Chốt chặn CI (`AGENTS.md`, `docs/PROJECT_OVERVIEW.md`, `docs/SYSTEM_CONTRACTS.md`, `docs/milestones/m11/README.md`, `DEV_LOG.md`, `tools/verify/verify_repo_architecture.py`):** Chuẩn hóa luồng đọc 2 bước và khóa tự động bằng CI buộc mọi commit mới phải khép sổ kết quả phản hồi của phiên bản trước.
  - **Bảo toàn tuyệt đối:** `Core/`, `Drivers/`, `Services/`, `control_motor.ioc`, `HMI_V15_1_Landscape` và bố cục giao diện LCD HMI không đổi một byte.
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `PENDING_USER_TEST` | Cấp bằng chứng hiện tại: **`L1`** *(chờ CI exact-SHA & nạp thử trên `COM3`)*
  - ✅ **Được gì (Đạt):** *(Chờ người vận hành xác nhận âm lượng loa mức `80`, dòng `DIAG fw=...` và hội thoại tiếng Việt sau khi nạp)*
  - ❌ **Không được gì (Lỗi / Hạn chế còn lại):** *(Chờ người vận hành phản hồi)*
  - 💡 **Bước thử kế tiếp ngay sau khi nạp:** Chạy `tools/flash/flash_esp32_ci.ps1` trong `control_motor` → gõ `diag` kiểm `fw=` & `vol=80` → gõ `talk` / nói / `stop` kiểm độ to rõ của loa → nếu âm thanh đạt thì nối lại dây UART STM32 để nghiệm thu luôn `S04.4` (hỏi Xiaozhi đọc dữ liệu H1 qua MCP).
