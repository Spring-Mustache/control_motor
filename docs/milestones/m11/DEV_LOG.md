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
- **Không đặt stack task `hmi_ai` ở `20480` byte và không đặt buffer `pcm[3840]`/`encoded[1500]`/`Packet` trên stack:** `esp_opus_enc_process` (60 ms @ 16 kHz) tốn >20 KB stack; bản `M11-R05` đã bị tràn stack (`Core 0 LoadProhibited`, `A2/A3=0xa5a5a5a5`, `A11/A14=0xfffafffb`, `Backtrace CORRUPTED`) ngay lúc vào `listening`. Bắt buộc tách buffer sang heap và đặt stack `hmi_ai` ≥ `40960` byte.
- **Không truy cập bus `I2C_NUM_0` đồng thời từ 2 lõi không khóa:** Lõi 1 (`hmiLoop` đọc cảm ứng `FT6336G 0x38`) và lõi 0 (`BoardAudio` cấu hình `ES8311 0x18`) đụng nhau gây `I2C_If: Fail to write to dev 30` & `Wire Error 263 (ESP_ERR_TIMEOUT)`. Bắt buộc dùng mutex dùng chung `board_i2c::Guard`.
- **Không để `WIFI_PS_MIN_MODEM` mặc định khi chạy TLS Xiaozhi:** Chế độ tiết kiệm điện Wi-Fi (`pm start, type: 1`) dễ làm timeout bắt tay TLS (`esp-tls select() timeout`); gọi `WiFi.setSleep(false)` và cho phép timeout `15000 ms` + thử lại 1 lần khi `bootstrap` gặp lỗi mạng tạm thời.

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

## [M11-R05] Commit `e1f023e76299` — Hoàn thiện kiến trúc chuẩn toàn repo, nhúng `FW_GIT_SHA` vào ESP32 `DIAG` & công cụ nạp 1-lệnh trong `control_motor`
- **Cải tiến từ:** `M11-R04` (`1a947277bcb4`).
- **Vì sao phải cải tiến:** Đáp ứng yêu cầu của người vận hành về tối ưu hóa quy trình làm việc liên phiên cho toàn bộ dự án (`M0 → Mn`), đóng dấu phiên bản firmware trực tiếp lên ESP32 và gom toàn bộ quy trình kiểm hash/nạp/thu log về đúng 1 lệnh gọn bên trong `control_motor`.
- **Commit này làm gì / thay đổi gì:**
  - **Firmware ESP32 V1.7 (`CMakeLists.txt`, `HmiAppV17.cpp`):** Kế thừa toàn bộ bản sửa âm lượng `vol=80` + `audioQueue` PSRAM 48 gói + lệnh USB của `M11-R04`, đồng thời nhúng hằng `HMI_FW_GIT_SHA` lúc build để lệnh `DIAG` in ra ngay `DIAG fw=<12-char-sha> ...` giúp mọi phiên chat xác thực chính xác bản firmware đang chạy trên bo.
  - **Công cụ 1-lệnh trong `control_motor` (`tools/flash/flash_esp32_ci.ps1`, `tools/capture/esp32_hmi_console.py`):** Tự động tải/nhận gói CI vào `firmware/esp32/HMI_V17_Xiaozhi/build/`, đối chiếu nghiêm ngặt `SOURCE_SHA.txt` & `SHA256SUMS.txt`, đọc `flasher_args.json` nạp `COM3` (giữ nguyên Wi-Fi/volume trong NVS) và mở console tự reconnect ghi log vào `logs/m11/`.
  - **Kiến trúc tri thức & Chốt chặn CI (`AGENTS.md`, `docs/PROJECT_OVERVIEW.md`, `docs/SYSTEM_CONTRACTS.md`, `docs/milestones/m11/README.md`, `DEV_LOG.md`, `tools/verify/verify_repo_architecture.py`):** Chuẩn hóa luồng đọc 2 bước và khóa tự động bằng CI buộc mọi commit mới phải khép sổ kết quả phản hồi của phiên bản trước.
  - **Bảo toàn tuyệt đối:** `Core/`, `Drivers/`, `Services/`, `control_motor.ioc`, `HMI_V15_1_Landscape` và bố cục giao diện LCD HMI không đổi một byte.
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `USER_TESTED` | Cấp bằng chứng: **`L2`**
  - ✅ **Được gì (Đạt):**
    - Quy trình nạp 1-lệnh qua `gh` + `tools/flash/flash_esp32_ci.ps1 -Port COM3` chạy thông suốt không cần tải tay; NVS Wi-Fi giữ nguyên qua lần nạp.
    - Lệnh `DIAG` tự báo chính xác mã firmware trên mạch: `DIAG fw=e1f023e76299 sha=e1f023e762997e2b0d228fd0d928d01248e4dece mode=LIVE ... vol=80 heap=227671 psram=8223608`.
    - Ở lần gọi `Talk` đầu tiên sau boot: `audioQueue PSRAM len=48` cấp phát thành công, Wi-Fi lên IP (`RSSI -50 dBm`), `NTP synced in 2700 ms`, `bootstrap ret=ESP_OK mqtt=1 ws=1 act=0`, `MCP initialize` thành công, mở codec `ES8311` (`Open codec device OK`) và vào trạng thái `listening vol=80 inBytes=1920`.
  - ❌ **Không được gì (Lỗi / Hạn chế phát sinh):**
    1. **Crash tràn stack trên lõi 0 ngay khi vào `listening`:** Ngay sau dòng `VoiceAgent: listening vol=80 inBytes=1920`, bo panic `Guru Meditation Error: Core 0 panic'ed (LoadProhibited)` (`A2=0xa5a5a5a5`, `A3=0xa5a5a5a5`, `A11=0xfffafffb`, `A14=0xfffafffb`, `EXCVADDR=0xfffb003f`, `Backtrace ... |<-CORRUPTED`) và tự reboot (`RTC_SW_CPU_RST`). Nguyên nhân gốc: task `hmi_ai` chỉ có stack `20480` byte, nhưng `run()` giữ `pcm[3840]` + `encoded[1500]` + `Packet` (~6.8 KB) ngay trên stack, chỉ còn ~12.5 KB cho `esp_opus_enc_process` nên mẫu PCM `-6/-5` (`0xfffafffb`) tràn xuống đè vùng nhớ hệ thống.
    2. **Đụng bus `I2C_NUM_0` giữa cảm ứng & codec âm thanh:** Khi `BoardAudio::open()` ghi `ES8311` (`dev 30`) trên lõi 0 cùng mili-giây lõi 1 polling `FT6336G` (`Wire`), log báo `E (24804) I2C_If: Fail to write to dev 30` và `i2cWriteReadNonStop returned Error 263 (ESP_ERR_TIMEOUT)`.
    3. **Lỗi `AI bootstrap failed` sau khi reboot:** Hai lần nhấn `Talk` sau reboot đều gặp `E esp-tls: [sock=54] select() timeout` đúng mốc `10000 ms` (`ret=ESP_ERR_HTTP_CONNECT`), trong khi Wi-Fi đang chạy chế độ tiết kiệm điện `pm start, type: 1` (`WIFI_PS_MIN_MODEM`) và chưa có cơ chế thử lại.
    4. **Trải nghiệm cửa sổ nạp:** Sau khi nạp xong, script tự mở console chờ lệnh khiến người vận hành tưởng lệnh nạp chưa kết thúc.
  - 📊 **Số đo kỹ thuật ghi nhận:** `heap=227671` (boot) / `205655` (session start); `psram=8223608` / `8149876`; `NTP=2700 ms`; `bootstrap timeout=10025 ms`; `RSSI=-50..-49 dBm`.
  - 💡 **Nhận định & Hướng xử lý tiếp:** Vá đồng bộ cả 4 vấn đề trong `M11-R06`: nâng stack `hmi_ai` lên `40960` byte + đưa `WorkBuf`/`rxStaging` khỏi stack + in `stackMin`; thêm mutex `I2cLock.h` khóa chung `I2C_NUM_0`; tắt `WiFi.setSleep(false)` + nâng timeout `15000 ms` + retry bootstrap 1 lần; và in banner console rõ ràng.

---

## [M11-R06] Commit `b0fe91b0d0e3` — Vá tràn stack Opus (`40 KB` + heap `WorkBuf`), khóa mutex `I2C_NUM_0` & ổn định TLS bootstrap
- **Cải tiến từ:** `M11-R05` (`e1f023e76299`).
- **Vì sao phải cải tiến:** Khắc phục trực tiếp 3 lỗi phần cứng vừa lộ ra trên log thật của `M11-R05` (panic tràn stack lõi 0 khi mã hóa Opus, đụng bus `I2C_NUM_0` giữa `FT6336G`/`ES8311`, và `esp-tls select() timeout` gây `AI bootstrap failed`) cùng thông báo console sau nạp.
- **Commit này làm gì / thay đổi gì:**
  - **Chống tràn stack tuyệt đối (`VoiceAgent.cpp`):** Tăng stack task `hmi_ai` từ `20480` lên `40960` byte (40 KB); đưa `pcm[3840]`, `encoded[1500]` và `Packet` ra `WorkBuf` cấp phát động trên heap (giải phóng ~6.8 KB stack); tách `rxStaging` bảo vệ bằng mutex khỏi stack của callback `receive()` (giải phóng 1.5 KB stack cho task nhận của `esp_xiaozhi`); in `stackMin=` (`uxTaskGetStackHighWaterMark`) ở các mốc `session start`, `listen done`, `reply done`.
  - **Khóa đồng bộ bus `I2C_NUM_0` (`I2cLock.h`, `BoardAudio.cpp`, `HmiAppV17.cpp`):** Bổ sung mutex tĩnh `board_i2c::Guard` bọc quanh giao dịch `Wire` (`FT6336G`) trên lõi 1 và mọi lệnh cấu hình/đổi âm lượng/đóng `ES8311` trên lõi 0 (I2S `read`/`write` không chạm I2C nên cảm ứng vẫn mượt trong lúc thoại).
  - **Ổn định kết nối TLS bootstrap (`HmiAppV17.cpp`, `sdkconfig.defaults`, `VoiceAgent.cpp`):** Gọi `WiFi.setSleep(false)` tắt modem sleep; nâng `CONFIG_XIAOZHI_INFO_TIMEOUT_MS=15000`; tự thử lại 1 lần sau `400 ms` (vẫn tôn trọng `Cancel`) nếu `esp_xiaozhi_chat_get_info_with_config` trả lỗi mạng tạm thời.
  - **Làm rõ chế độ console (`tools/capture/esp32_hmi_console.py`):** In dòng `[CONSOLE MODE]` giải thích rõ đã nạp xong, cửa sổ giữ mở để xem log/gõ lệnh và nhấn `Ctrl+C` hoặc gõ `quit` để thoát.
  - **Bảo toàn tuyệt đối:** Không đổi âm lượng mặc định `80`/NVS, không đổi baseline STM32 `36aa4ce`, `HMI_V15_1_Landscape` hay bố cục giao diện LCD HMI.
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `USER_TESTED` | Cấp bằng chứng: **`L2`** *(ĐẠT chặng `M11-S04.3` hội thoại Xiaozhi đầu-cuối ổn định & âm lượng rõ trên bàn test)*
  - ✅ **Được gì (Đạt):**
    - Người vận hành xác nhận: **"loa đã lớn hơn, AI cũng đã trả lời được"** qua 4 phiên `Talk` liên tiếp (3 lượt hỏi–đáp hoàn chỉnh + 1 lượt hủy giữa chừng an toàn, không panic/reboot).
    - `DIAG` báo đúng SHA trên bo: `DIAG fw=b0fe91b0d0e3 sha=b0fe91b0d0e3c52d1cc8858f1ada3a89fd5ecbfd mode=LIVE ... vol=80 heap=227487 psram=8223608`.
    - **Chấm dứt triệt để 3 lỗi của `M11-R05`:**
      1. **Stack an toàn tuyệt đối:** `stackMin` giảm từ `37224` xuống `15128..15608` byte khi chạy `esp_opus_enc_process` (đỉnh sử dụng thực tế ~22.1 KB — chứng minh toán học lý do stack 20 KB cũ bị tràn, đồng thời khẳng định 40 KB còn dư >15 KB biên an toàn).
      2. **Không còn một lỗi đụng `I2C_NUM_0` nào** (`0` lần `I2C_If: Fail to write to dev 30`, `0` lần `Wire Error 263`) xuyên suốt 4 phiên mở/đóng `ES8311`.
      3. **Wi-Fi tắt ngủ (`pm start, type: 0`), `bootstrap` đạt 4/4 lần liên tiếp** (`ret=ESP_OK mqtt=1 ws=1 act=0`, không cần retry, UDP RTT `41.8–50.5 ms`), `MCP initialize` + `tools/list` đạt 4/4.
    - **Truyền phát TTS mượt tuyệt đối (`drop=0` trên 346/346 gói ở đợt 1 và 1114/1114 gói ở đợt 2):** Phiên dài nhất 50.5 s (`rx=796/dec=796/drop=0`), PSRAM đứng yên `8148368` byte.
    - **Đợt thử 2 (`S04.4` cắm dây UART STM32 `PD5/PD6 ↔ GPIO44/43`):** MCP `tools/call` `self.vehicle.read_telemetry` đã gọi thông suốt đầu-cuối 2/2 lần (`live=1 fresh=1 valid=0x0f age=24 ms` và `age=82 ms`), Xiaozhi đọc được dữ liệu H1 trực tiếp từ STM32.
  - ❌ **Không được gì (Hạn chế / Lỗi phát sinh):**
    1. **Cách AI đọc dữ liệu telemetry quá máy móc và dài dòng ("đọc khá ngu"):** Trả lời kéo dài tới `50.5 s` (`796` gói TTS) vì JSON của `VoiceSnapshot.h` dùng mảng vô danh `wheels: [...]`, đơn vị thô (`cdeg`, `mV`) và nhiều trường kỹ thuật (`seq`, `age_ms`, `valid_mask`, `other_devices`), đồng thời mô tả tool MCP chưa ép AI tóm tắt ngắn gọn theo cụm tiếng Việt nên LLM đọc lặp lại từng bánh `rpm/pwm/encoder = 0` bốn lần liền.
    2. Chưa xác nhận riêng bước thử chặn `USB TEST` trong `S04.4`.
    3. Sau một lần rung cáp reboot, lần gọi `Talk` đầu gặp `NTP timeout` ở mốc `10 s` (lần 2 đồng bộ được sau `3.2 s`), và `~BoardAudio()` vẫn in 2 dòng `i2s_channel_disable` vô hại khi đóng phiên.
  - 📊 **Số đo kỹ thuật ghi nhận:** `fw=b0fe91b0d0e3`; `vol=80`; `RSSI=-52..-46 dBm`; `pm type=0`; `UDP RTT=41.5..64.5 ms`; `stackMin=39896→37216→15128 B`; `MCP read_telemetry: live=1 fresh=1 valid=0x0f age=24/82 ms`; `rx/drop/dec=115/0/115, 67/0/67, 164/0/164, 318/0/318, 796/0/796`; `psram=8148368 B`; `heap=184955→183591 B`.
  - 💡 **Nhận định & Hướng xử lý tiếp:** Giữ nguyên toàn bộ nền ổn định của `M11-R06`; sang `M11-R07` tổ chức lại cấu trúc JSON `VoiceSnapshot.h` theo dạng ưu tiên giọng nói tiếng Việt có sẵn `tom_tat` + gom cụm (`truyen_dong`, `danh_lai`, `nguon_pin`, đổi sẵn sang `độ` và `V`), siết hướng dẫn trả lời ngắn gọn trong mô tả tool MCP, đồng thời dọn 2 dòng log `i2s_channel_disable` và thêm NTP server thứ 3.

---

## [M11-R07] Commit `a3907b00b061` — Tái cấu trúc JSON telemetry ưu tiên giọng nói tiếng Việt (`tom_tat` + gom cụm) & siết prompt MCP
- **Cải tiến từ:** `M11-R06` (`b0fe91b0d0e3`).
- **Vì sao phải cải tiến:** Người vận hành xác nhận ở `M11-R06` AI đã đọc được dữ liệu H1 từ STM32 qua MCP nhưng **"cách nó đọc khá ngu"** (dài tới 50 giây, đọc lặp lại từng bánh 0 RPM và đọc lẫn trường kỹ thuật thô). Cần sắp xếp lại schema dữ liệu và tiêu chí trả lời để AI đọc ngắn gọn, đúng trọng tâm và tự nhiên theo đúng các cụm trên màn hình HMI.
- **Commit này làm gì / thay đổi gì:**
  - **Tái cấu trúc `VoiceSnapshot.h` ưu tiên giọng nói tiếng Việt:**
    - Bổ sung trường `tom_tat` sẵn câu tiếng Việt ngắn gọn theo thứ tự cố định: `Kết nối STM32 → Truyền động 4 bánh → Đánh lái 2 trục → Nguồn pin`.
    - Tự động gom nhóm thông minh ở cụm `truyen_dong` (ví dụ cả 4 bánh bằng 0 → `"cả 4 bánh đang đứng yên (0 vòng/phút)"`; cả 4 bánh cùng tốc độ → `"cả 4 bánh đang quay X vòng/phút"`; khác nhau mới liệt kê `LU/LD/RU/RD`) và đặt rõ tên từng bánh (`truoc_trai_LU`, `sau_trai_LD`, `truoc_phai_RU`, `sau_phai_RD`) trong `chi_tiet`.
    - Đổi sẵn đơn vị thân thiện giọng nói ngay trên ESP32: góc lái `cdeg → độ (%.1f)` kèm `goc_dat_do`/`sai_so_do`, điện áp `mV → V (%.2f)`; loại bỏ các khóa thô gây nhiễu TTS (`seq`, `valid_mask`, `age_ms`, `other_devices`, `motor_safety:"unknown"`), vẫn giữ nguyên tính trung thực (`null` khi không hợp lệ, chặn tuyệt đối `USB TEST` và gói cũ >1s, kèm `luu_y` chưa xác minh cảm biến vật lý/an toàn).
  - **Siết hướng dẫn trả lời trong MCP tool & dọn buffer (`VoiceAgent.cpp`):** Mô tả `self.vehicle.read_telemetry` yêu cầu trả lời tiếng Việt tự nhiên trong 2–4 câu ngắn, đọc theo đúng ý người dùng hỏi hoặc dùng `tom_tat`/`trang_thai`, không lặp 4 bánh khi giống nhau, chỉ nêu `pwm/encoder/raw` khi được hỏi cụ thể, không đọc tên khóa JSON; chuyển buffer JSON sang tĩnh `mcpJson[1536]` có khóa mutex (không tốn stack task MCP); thêm NTP server `time.cloudflare.com` và tăng timeout NTP lên `12 s`.
  - **Dọn 2 dòng log lỗi giả khi đóng I2S (`BoardAudio.cpp`):** Chỉ gọi `i2s_channel_disable` trong `~BoardAudio()` khi `!opened_` (tránh gọi trùng sau `esp_codec_dev_close()`).
  - **Cập nhật unit test (`test_voice_snapshot.cpp`):** Kiểm đủ 9 kịch bản (`USB TEST`, chưa kết nối, mất kết nối >1s, wrap-around `millis()`, gom 4 bánh `0 RPM`, gom 4 bánh bằng tốc độ, mặt nạ `valid` một phần không rò số, trường hợp xấu nhất 8/8 valid vừa khít `1536 B`, buffer nhỏ).
  - **Bảo toàn tuyệt đối:** Không đổi baseline STM32 `36aa4ce`, `HMI_V15_1_Landscape`, bố cục LCD HMI, stack 40 KB, mutex `I2C0`, hay `vol=80`.
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `USER_TESTED` | Cấp bằng chứng: **`L2`** *(ĐẠT trọn chặng `M11-S04` gồm `S04.3`, `S04.4` và `S04.5` trên bàn test)*
  - ✅ **Được gì (Đạt):**
    - Đợt 1 (`S04.4` MCP): Người vận hành xác nhận AI trả lời đủ 4 nhóm H1 từ STM32 (kết nối STM32, truyền động 4 bánh, đánh lái 2 trục, nguồn pin), ngắn gọn và đúng trọng tâm.
    - Đợt 2 (4/4 bài chốt `S04.4` + hồi quy `S04.5`): Người vận hành xác nhận **thành công đủ 4/4 bài**: (1) chuyển `USB TEST` chặn `Talk` đúng quy tắc cách ly; (2) cảm ứng & chuyển trang HMI mượt sau khi thoại, không đơ/lệch; (3) tắt Wi-Fi vẫn nhận STM32 `LIVE` offline bình thường và bật lại tự phục hồi thoại; (4) ngắt UART báo mất kết nối (AI báo đúng mất kết nối, không đọc số cũ) và nối lại tự phục hồi.
  - ❌ **Không được gì (Hạn chế còn lại theo đúng cấp `L2`):**
    - Bằng chứng đợt 2 là xác nhận định tính trên bàn test bo rời (chưa kèm file log `DIAG` đo lại `heap`/`psram` cuối đợt và chưa gắn tải motor/encoder/AS5600/INA3221 để kiểm số đo vật lý `L3/L4`); đo tải dài hạn thuộc `M11-S06`.
  - 💡 **Nhận định & Hướng xử lý tiếp:** **Đóng chặng `M11-S04` (`V1.7`) ĐẠT `L2`** trên mốc ổn định `a3907b00b061` (STM32 giữ nguyên `36aa4ce1`). Theo chốt ưu tiên của người vận hành (thực địa test xe không có Wi-Fi, AI chỉ dùng trước/sau test), bước kế tiếp **`M11-S05` (`V1.8`)** tập trung **hiển thị đầy đủ mọi thông số xe offline trên màn hình HMI** qua khung mở rộng tương thích `H2` (`STOP`, 4 công tắc `NC`, `control_mode`, `M9 HOLD`, `steer_safety_trip`, góc/RAW/sức khỏe `AS5600` cả khi không có target, `PS2`, `VC-02`, `Ethernet M10`). Web Dashboard & AI hiệu chỉnh HMI chuyển thành mục tùy chọn sau.
