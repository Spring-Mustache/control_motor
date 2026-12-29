**29/12/2026 — M12-R02 / S00 OPEN (L0 một phần):** Người vận hành đổi CAN sang UART TTL 3,3 V một chiều để bỏ transceiver; F103 USART1 PA9 TX 460800 8N1, DMA1 Ch4 Normal High, IRQ 2/0; 20 GPIO Input, PB1/PB6 và STM32CubeIDE đã sửa. ZIP mới audit IOC/generated source; IOC byte-for-byte nhập Git, chưa nhập full generated project, chưa build/flash/bench. R01 SUPERSEDED_BEFORE_FLASH. F767 UART7 PE7 RX đề xuất, chưa sửa firmware F767/ESP32, giữ AS5600/M11. Xem [M12](https://github.com/Spring-Mustache/control_motor/tree/feature/m12-distributed-steering/docs/milestones/m12). 

**29/12/2026 — M12-S00 (M12-R01, L0 một phần / OPEN):** Khởi tạo hệ thống phản hồi góc lái phân tán F103 + 2 Koyo + Classical CAN 1 Mbps, nhánh `feature/m12-distributed-steering` từ M11 `f9cde498`. Snapshot IOC gốc kiểm SHA, audit ZIP phát hiện PB1/PB6 EXTI và EWARM V8.32 cần sửa; chưa build/flash/bench, chưa tích hợp F767, giữ AS5600 và M11 S05 mở. Tham chiếu `docs/milestones/m12/README.md`, `DEV_LOG.md`, `reports/`. Không chuyển quyền motor hoặc nâng cấp hardware PASS. 

**21/12/2026 — M11-S04.4 MCP đọc H1 thật thông 2/2 (`b0fe91b0`) → M11-R07 sắp xếp lại dữ liệu telemetry để Xiaozhi đọc ngắn gọn đúng tiêu chí:** Trên `b0fe91b0d0e3`, cắm lại dây UART STM32 xác nhận MCP `self.vehicle.read_telemetry` chạy thông 2/2 (`live=1 fresh=1 valid=0x0f age=24/82 ms`, `796/796` gói TTS `drop=0`), nhưng AI đọc dài dòng theo cấu trúc JSON thô. Bản **M11-R07** tổ chức lại `VoiceSnapshot.h` theo dạng ưu tiên giọng nói tiếng Việt (`tom_tat`, gom nhóm 4 bánh, đổi đơn vị `độ`/`V`, tên bánh/trục rõ ràng, bỏ trường nội bộ), siết mô tả tool MCP đọc ngắn 2–4 câu trong `VoiceAgent.cpp`, chuyển JSON sang buffer tĩnh `1536 B`, thêm NTP thứ 3 và dọn 2 dòng log `i2s_channel_disable` ở `BoardAudio.cpp`. Chi tiết tại [`milestones/m11/DEV_LOG.md`](milestones/m11/DEV_LOG.md).

**21/12/2026 — M11-R05 phản hồi mạch thật (`e1f023e76299`) → M11-R06 vá tràn stack Opus, khóa mutex `I2C0` & ổn định TLS bootstrap:** Bản `M11-R05` nạp 1-lệnh qua `gh` + `flash_esp32_ci.ps1` thành công và `DIAG` báo đúng `fw=e1f023e76299 vol=80`, nhưng trên bo thật gặp 3 lỗi: (1) panic lõi 0 (`LoadProhibited`) ngay sau `listening` do tràn stack `hmi_ai` 20 KB trong `esp_opus_enc_process`, (2) đụng bus `I2C_NUM_0` giữa cảm ứng `FT6336G` và `ES8311`, và (3) `esp-tls select() timeout` sau reboot gây `AI bootstrap failed`. Bản **M11-R06** nâng stack `hmi_ai` lên `40960` byte + tách `WorkBuf`/`rxStaging` khỏi stack + log `stackMin`, thêm mutex `I2cLock.h` dùng chung trên `I2C_NUM_0`, tắt `WiFi.setSleep(false)` + nâng timeout bootstrap `15000 ms` + thử lại 1 lần, và làm rõ thông báo thoát console. Chi tiết tại [`milestones/m11/DEV_LOG.md`](milestones/m11/DEV_LOG.md).

**21/12/2026 — M11-R05 Chuẩn hóa kiến trúc toàn repo (`M0 → Mn`), đóng dấu `HMI_FW_GIT_SHA` & script nạp 1-lệnh trong `control_motor`:** Bắt đầu từ bản này, toàn cảnh dự án & thang bằng chứng `L0..L4` xem tại [`PROJECT_OVERVIEW.md`](PROJECT_OVERVIEW.md), hợp đồng liên phân hệ xem tại [`SYSTEM_CONTRACTS.md`](SYSTEM_CONTRACTS.md), và sổ tiến hóa nhân quả `Commit A → B` kèm phản hồi thực tế của M11 xem tại [`milestones/m11/DEV_LOG.md`](milestones/m11/DEV_LOG.md) (khóa tự động bởi CI `verify_repo_architecture.py`). Bản build V1.7 mới kế thừa âm lượng `vol=80` + PSRAM queue 48 gói của `1a94727`, nhúng `HMI_FW_GIT_SHA` vào lệnh `DIAG` và bổ sung `tools/flash/flash_esp32_ci.ps1` + `tools/capture/esp32_hmi_console.py` thao tác gọn 100% trong `control_motor`.

**21/12/2026 — M11-S04.3 Xiaozhi hội thoại đầu-cuối USER-REPORTED PASS (âm lượng nhỏ); cập nhật candidate V1.7 volume/PSRAM/diag:** Trên `337ad8d`, cấu hình Wi-Fi 2.4 GHz qua USB COM3 đã đưa HMI lên Wi-Fi Online (`192.168.1.100`, RSSI `-54 dBm`), tài khoản xiaozhi.me khớp sẵn (không hỏi mã kích hoạt), và người vận hành đã nghe được Xiaozhi trả lời qua loa sau thao tác Talk → nói → Stop. Nguyên nhân tiếng nhỏ (~10–20% stock) là `BoardAudio.cpp` đặt `esp_codec_dev_set_out_vol(dev_, 35)` (~−32.5 dB, so với mặc định 70 của upstream). Bản candidate mới cập nhật riêng `firmware/esp32/HMI_V17_Xiaozhi`: âm lượng mặc định `80` (lưu NVS `vol`, chỉnh nóng `VOL <0..100>`), `audioQueue` 48 gói trên PSRAM tránh tràn burst TTS, log stage/MCP sạch bí mật, lệnh USB `DIAG`/`VOL`/`TALK`/`STOP`/`CANCEL`/`AI`/`HOME` và script `tools/m11_ai_console.py` tự nối lại khi COM3 chập chờn. Giữ nguyên baseline STM32 `36aa4ce`, HMI V1.5.1 và giao diện HMI. Chờ CI exact SHA mới PASS rồi mới nạp thử âm lượng và kiểm S04.4 (UART H1 + MCP)/S04.5.

**17/12/2026 — ĐIỂM DỪNG MỚI NHẤT: M11-S04 V1.7-alpha đã boot HMI, AI chưa hội thoại.** Source firmware `337ad8d60a0f9472596d137586c980de1e9f06dd` exact CI 3/3 SUCCESS (50014594651 STM32/handoff, 50014594645 HMI, 50014594613 IDF build/package). Operator tải artifact 17096992971, hash app `07e1695ff7d39216cf7731ebc40fd3f986ada715603bfbe89047a9ce57061956` khớp log; ảnh LCD thật xác nhận HMI V1.7-alpha boot, trang AI - Xiaozhi có nút Talk và LIVE, STM32 chưa kết nối, Wi-Fi tắt, thông báo `AI needs LIVE + Wi-Fi` (nhánh voice::tap() đã thực thi ít nhất một lần). Sau hướng dẫn bật Wi-Fi, operator báo đã bật nhưng vẫn không Talk được; chưa có ảnh trạng thái mới, chưa xác nhận WL_CONNECTED/Internet, trạng thái sau tap, log flash/USB hay nguyên nhân. Không coi nút Talk là hình dán, cũng không kết luận chỉ do Wi-Fi hoặc phần cứng. S04.3 BLOCKED hội thoại thực tế; S04.4/5 chưa nghiệm thu. Không nạp lại, không đổi STM32, không reset liên kết Xiaozhi trước chẩn đoán. Xem [bàn giao debug AI](milestones/m11/M11_AI_DEBUG_HANDOFF_2026_12_17.md); ghi chú cũ bên dưới chỉ là lịch sử. Commit tài liệu mới không thay đổi binary đã build.

**17/12/2026 — UART bench chốt phạm vi; mở M11-S04.1:** Firmware sender `36aa4ce1d1df8d47829fa5ca828ae96ab0086cdb` CI STM32/guard/handoff [49998014241](https://github.com/Spring-Mustache/control_motor/actions/runs/49998014241), HMI [49998014242](https://github.com/Spring-Mustache/control_motor/actions/runs/49998014242) SUCCESS. Người vận hành báo đã build, chạy Debug STM32 độc lập (không motor/encoder/AS5600/cảm biến), HMI LIVE báo nhận STM32 sau khi nối đủ TX/RX, Suspend mất link và Resume tự phục hồi. USER-REPORTED PASS phạm vi giao tiếp cơ bản; không có capture UART/đo thời gian/exact flashed SHA. Không kết luận dây RX thứ hai cần thiết hoặc nguyên nhân lần đầu chưa kết nối; H1 vẫn một chiều không ACK. Live Expressions sent/seq/gState bất thường chưa giải thích, không coi số đó là bằng chứng TX rate/độ ổn định. Availability bánh là cờ cấu hình, chưa xác minh sensor vật lý; RPM/encoder nhiễu/0 không là số đo xe. S03.5/7/8 và đo timeout chính xác còn mở, hoãn theo người vận hành tới khi có thiết bị. Giữ nguyên source STM32/HMI baseline và pin/thuật toán, không mở rộng H1 lúc này. Bắt đầu S04.1 audit Xiaozhi ES3C28P, không flash firmware stock đè HMI; chi tiết trong M11_S04_AI_INTEGRATION.md.

**17/12/2026 — S04 target CI fix #2:** Exact 607ddd2 run [50008485880](https://github.com/Spring-Mustache/control_motor/actions/runs/50008485880) FAIL cuối target compile (2007/2013), toàn bộ error log chỉ có 2 vị trí formatting `Telemetry.h:14,16` bị IDF nâng `-Werror=misleading-indentation` trong hai TU VoiceAgent/HmiAppV17; chưa link/flash. Host, baseline guard và regression CI 50008485967/50008485925 PASS. Operator log local đúng 607ddd2. Scope GCC diagnostic warning quanh duy nhất include parser frozen ở VoiceSnapshot.h, đổi include order HmiAppV17 để không include parser trước wrapper; host strict flags giữ nguyên trừ pragma đó, không sửa H1 parser/STM32/V1.5.1. CI timeout 60 phút (run trước 31m); package_candidate.py lấy đủ file theo IDF flasher_args, bao gồm OTA initial nếu manifest có, bảo toàn relative path, kiểm chip/offset/size/overlap và hash, chưa thử nạp. Không công nhận target build PASS trước CI exact SHA mới; không tự flash/erase.

**17/12/2026 — S04 candidate CI fix:** Run 50008270211 của a39515c dừng ở host compile do -Werror=format-security với lambda snprintf không đối số. Sửa nhánh literal dùng format "%s", giữ format kiểm soát nội bộ cho numeric fields; không hạ cờ kiểm thử. Checkout full history thay fetch rời, tránh yêu cầu credentials. Không đổi STM32/HMI baseline. Sửa vị trí status khi AI local read để không chồng field. CI commit sửa chưa kết luận, chưa target build/flash.

**17/12/2026 — S04 candidate V1.7-alpha:** Operator xác nhận loa đã cắm, microphone/loa/Xiaozhi stock đã từng test hoạt động trên module, tài khoản có thiết bị liên kết; bỏ test echo độc lập theo yêu cầu. ESP32 COM3, STM32 COM4, esptool 5.7.0, backup Flash 16 MiB đọc đủ 16777216 byte, hash operator `2E80A5A88846966DBD11752F6C11DC3FDF1C47DFFCCD52FDF8E9193A4C7B5747`, file nằm ngoài repo, chưa thử restore. Tạo candidate riêng `firmware/esp32/HMI_V17_Xiaozhi` dùng Arduino 3.3.12 as IDF5.5.5 component, esp_xiaozhi 0.2.0, codec 1.6.2/Opus 2.7.0, manual Talk/Stop/Cancel worker, HTTPS bootstrap/activation, read-only MCP snapshot H1 (fresh/valid/null, USB TEST bị chặn); giữ baseline STM32/Arduino HMI V1.5.1 nguyên byte. Shared Wire I2C0, ES8311/I2S candidate, GPIO1 mute ngoài phát, không tự OTA, không lệnh xe/remote reboot, không background mic. Chưa kiểm chứng build target/registry, hardware/heap/UART/touch/audio/account; CI candidate exact SHA pending, không flash. Chưa có wake word/AEC/voice navigation; AI data là H1 chứ không chứng nhận sensor thật. S04.2/3/4 vẫn OPEN theo candidate scope, S03 bench đã chốt, S03.5/7/8 hoãn. Không yêu cầu kiểm thử echo riêng nữa; bước kế review CI và flasher manifest trước nạp COM3.

**17/12/2026 — S03.3 source candidate:** 51645de CI STM32/guard/handoff 49907951438 và ESP32 49907951343 SUCCESS; operator xác nhận local HEAD/working tree sạch và đã build CubeIDE (USER-REPORTED, chưa có console số errors/warnings). Không cần Generate lại. Thêm sender H1 read-only vào Services và một hook USER CODE cuối vòng main, USART2 IT 115200 8N1 10Hz danh định, buffer static 257 byte, chỉ format/gửi khi gState READY, bỏ lượt busy/error, không burst catch-up; không RX/ACK/lệnh motor, không HAL_UART_Transmit blocking, không DMA, không thêm I2C. Snapshot copy ngắn lưu/khôi phục PRIMASK, format ngoài critical section. LU/LD/RU/RD: measured RPM làm tròn, timer CCR và encoder total có dấu, availability + sample age <=100ms, không chứng minh encoder physically connected. Steering dùng cache PositionReadOne, sample seq/comm/magnet/age <=150ms, strict raw envelope, góc proxy theo Steering_AngleFromRaw; target từ owner position 1/2/4 hoặc M9 HOLD thực, clear bit cả nhóm khi manual/idle không target/NC-only hoặc invalid. Pin nguồn chưa đo => bit6/7 clear, không tạo số giả. Test scheduler host bổ sung; CI exact SHA mới chưa kết luận; thời gian snapshot/format/IRQ và validity thực cần đo, không flash/đấu dây/cấp motor. S03.3 vẫn OPEN; M9/M10 không sửa, HMI V1.5.1 wire format giữ nguyên. Sau CI, pull và build CubeIDE, S03.4 bench an toàn.

**17/12/2026 — M11-S03.2, CubeMX Generate và sửa bảo toàn:** Người vận hành cấu hình USART2 asynchronous PD5 TX `TX_manhinh`, PD6 RX `RX_manhinh`, 115200 8N1 TX/RX, PCLK1 48 MHz, AF7/no pull/very high, không DMA, NVIC 15/0; PA3 giữ dự phòng SICK, cảnh báo các mode USART2 không dùng CK do PA4/PD7 PS2; không đổi clock. Ảnh I2C1/2 Standard 100 kHz, filter analog ON/digital 0 nhưng GUI tự tính 0x20303E5D. Generate thành công tại `D:\STM32 task\control_motor`; log Git dirty 9 file, full diff do người vận hành cung cấp. Tái tạo 6 blob source/IOC trên GitHub khớp 6 prefix hash trong diff (9519b9d, b7f80fb, a28e2e6, c79f902, 7aa3222, a1c4315). Giữ USART2 và MAC mặc định sinh code (override M10 trước HAL vẫn còn); phục hồi I2C1/2 Timing 0xB0420F13 trong C/IOC và comment, đưa extern huart3 vào USER CODE EV, giữ .cproject và .settings từ baseline a9207ec để không mất Services Debug/Release. Guard bổ sung USART3 EV/handler và USART2 pin/IRQ/config. Không sửa thuật toán điều khiển, không thay M9/M10 branch, chưa có sender H1. GUI vẫn có thể tính lại Timing lần sau, guard phát hiện nhưng không tự sửa. CI exact SHA bản sửa chưa kết luận; local vẫn dirty bản generate, cần stash -u với tên riêng (không pop/drop) và pull ff-only sau kiểm trạng thái. Chưa build CubeIDE, flash, đấu UART/cấp motor. Bước kế: xác minh CI/working tree, build CubeIDE, S03.3 sender H1 nonblocking.

**17/12/2026 — Điểm dừng hiện hành M11-S03.2:** Người vận hành chọn duy nhất thư mục `D:\STM32 task\control_motor`, workspace CubeIDE quen thuộc, quản lý các milestone bằng Git branch. Đã stash -u thay đổi M10 với nhãn `Backup M10 local before switching to M11` (không pop/drop; các stash trước vẫn giữ); fetch/switch/pull thành công, local M11 sạch tại `a251053f16267999aa3a835a7190abff72e5bc14` theo log người vận hành. Clone phụ `control_motor_M11` không dùng nữa, chưa xóa. I2C1/2 Standard `0xB0420F13` đã đồng bộ IOC/source, Services Debug/Release guard. CI đúng SHA a251053: [STM32/guard/handoff](https://github.com/Spring-Mustache/control_motor/actions/runs/49884476713) và [ESP32 HMI](https://github.com/Spring-Mustache/control_motor/actions/runs/49884476813) đều SUCCESS (Release tùy chọn skipped). M11-S03.1 7/7 thao tác USER-REPORTED, nghiệm thu đầy đủ còn mở. M9 Profile 4, M10 Ethernet và AS5600 giữ nguyên; Koyo/MCU/PCB hoãn. Tiếp theo cập nhật docs-only bằng ff-only trong thư mục chính, Refresh CubeIDE, kiểm I2C1/2 Parameter Settings giữ Timing trước cấu hình USART2; chưa Generate Code/flash/đấu UART/cấp motor. Các chỉ dẫn thư mục riêng hoặc checkout M9/M10 và CI pending cũ bên dưới là lịch sử, không còn áp dụng cho điểm dừng này.

**17/12/2026 — M11-S03.2 baseline preservation:** Giữ M10 kế thừa M9 Profile 4, giữ AS5600, hoãn Koyo/MCU UART/PCB. Commit `dc58ee8` đồng bộ IOC I2C1/2 Standard 0xB0420F13 và tăng guard Timing/Services Debug/Release, không sửa C firmware. CI 49883936620 ARM build/link PASS, Windows PASS, context gate FAIL vì thiếu cập nhật roadmap trong chính commit; guard I2C chưa được chạy tại run đó. Bổ sung roadmap này để hoàn tất tài liệu, không nới gate. CI mới cần kiểm exact SHA; chưa Generate Code, flash, đấu dây. M11 local sạch trước patch ở `eaf62bb`, thư mục riêng. Tiếp tục kiểm CubeMX giữ Timing rồi USART2.

**17/12/2026 — M11 đã được người vận hành duyệt khởi tạo: Smart HMI & AI Integration.** Nhánh `feature/m11-esp32-hmi-ai` kế thừa M10 `b66badd37c6ae302acec0e03c502b4129b79d082`; baseline ESP32 V1.5.1 nguyên byte. M10 Ethernet vẫn mở, M9 giữ nguyên. Đọc [mục lục M11](milestones/m11/README.md), [kế hoạch](milestones/m11/M11_HMI_AI_PLAN_2026_12_16.md), [bàn giao](milestones/m11/M11_SESSION_HANDOFF_2026_12_16.md) và canonical main. S03.1 là bước kế tiếp; không tự nâng hardware PASS.

**17/12/2026 — S03.1, kết quả bổ sung:** Người vận hành xác nhận qua chat trên HMI được thử theo hướng dẫn V1.5.1: USB TEST nhận dữ liệu; Ctrl+C làm số liệu động thành `--` và báo mất kết nối; chạy lại tự phục hồi; chuyển LIVE khi USB vẫn gửi làm số thử biến mất; Wi-Fi tắt vẫn nhận USB; bốn mức sáng thay đổi và mức 50% giữ sau rút/cắm USB; reboot mặc định LIVE. 7/7 checklist thao tác USER-REPORTED PASS, không có log đo thời gian, exact flash SHA/font hoặc bằng chứng độc lập; Wi-Fi NVS qua reboot và font/Back chưa được xác nhận riêng. CI source `33962c1717effb9c1c2f6ef9dc38c53084046bcc` đúng nhánh M11: [HMI](https://github.com/Spring-Mustache/control_motor/actions/runs/49873658971) host C/C++, Windows PowerShell, ESP32-S3 Arduino 3.3.12 target build PASS; [hồi quy](https://github.com/Spring-Mustache/control_motor/actions/runs/49873658759) host/ARM build và handoff PASS, Release skipped. Có thể tiếp tục S03.2 audit chỉ đọc; chưa đóng nghiệm thu toàn bộ S03.1, chưa Generate Code, flash STM32, đấu UART hay cấp motor. Không thay source firmware. M10 còn mở.

| Mốc | Phiên bản | Tên | Trạng thái | Mục tiêu |
|---|---|---|---|---|
| M11-S00 | V1.0–V1.3.1 | UI Prototype | USER-REPORTED LCD; build V1.3.1 có log | Landscape, 4 bánh + 2 lái, điều hướng, cảm ứng |
| M11-S01 | V1.4 | Live Dashboard | SOURCE/HOST; font local tạo thành công | UTF-8, glyph, refresh, H1 |
| M11-S02 | V1.5–V1.5.1 | Offline-first Dashboard | USER-REPORTED UI/USB V1.5 và UI V1.5.1 tạm ổn; chưa đóng nghiệm thu | LIVE/USB TEST, không DEMO/ngày giờ, Wi-Fi tùy chọn |
| M11-S03 | V1.6 | Hardware Integration | UART BENCH USER-REPORTED PASS; physical telemetry/status/timing OPEN | UART thực, validity, mất link, phục hồi, không chặn motor |
| M11-S04 | V1.7 | AI Integration | OPEN S04.3/S04.4: Wi-Fi + Xiaozhi voice round-trip USER-REPORTED PASS (vol 35 low); candidate vol 80 + PSRAM queue + USB diag pending CI | Xiaozhi tương thích board, đọc telemetry thật, voice navigation, offline HMI |
| M11-S05 | V1.8 | Web Dashboard | PLANNED | Wi-Fi tùy chọn, dashboard read-only, phân biệt quyền truy cập |
| M11-S06 | V1.9 | System Optimization | PLANNED | Đo UART/DMA, RAM, refresh, jitter, soak và hồi quy |
| M11-S07 | V2.0 | Final Release | PLANNED | Nghiệm thu đầy đủ, artifact SHA-matched, hướng dẫn phục hồi |

**12/12/2026 — MỤC LỤC MILESTONE.** Tiếp quản M10 qua [hồ sơ M10](milestones/m10/README.md). Tra mốc cũ qua [mục lục trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_MILESTONES.md) hoặc báo cáo kế thừa trong [M7](milestones/m07/README.md), [M8](milestones/m08/README.md) và [M9](milestones/m09/README.md). Các khối trong tài liệu này giữ lịch sử và trạng thái theo từng ngày. Công việc M10 còn mở nằm trong hồ sơ bàn giao.

**M10 CUBEMX-SAFE SOURCE PATCH — 13/11/2026 (MỚI NHẤT):** Người vận hành cho phép sửa M10 để tránh CubeMX Generate Code làm mất code. M10 HEAD được cập nhật: gọi MPU/MAC và hai M9 safety/debug hooks đã vào USER CODE, module Ethernet do người dùng viết chuyển vào Services, .ioc M10 bật Backup/tắt Delete/tắt Latest FW (gói F7 V1.17.4), có baseline linker + CI guard. M9 giữ nguyên, Windows local chưa chuyển branch, chưa Generate Code/flash. Kết quả CI phải đối chiếu exact SHA. Xem `docs/milestones/m10/reports/M10_CUBEMX_SAFE_PATCH_2026_11_13.md`, kế hoạch M10 mục 18.

**M10 CUBEMX REVIEW 13/11/2026 — CẬP NHẬT MỚI NHẤT.** User đã gửi đủ ảnh 9 bước CubeMX và xác minh đúng cấu hình cơ bản RMII/polling/9 GPIO/HSE BYPASS; project gốc `D:\STM32 task\control_motor` local M9 `b1c1e9c4` có hai .settings modified. M10 candidate CI PASS `2b96e0ea` chưa nạp; M10 .ioc = M9. Code Generator chỉ Keep User Code ON, backup OFF và xóa file không generate ON, trong khi M10 sửa ngoài USER CODE (MAC `00:80:E1:00:00:00` trong CubeMX vs `02:6D:31:30:00:01` runtime). **DỪNG trước Generate Code/flash**; bước kế tiếp audit/sửa M10 CubeMX-safe theo chỉ thị của user, không tự ghi code khi chưa được phép. Full evidence: `docs/milestones/m10/M10_ETHERNET_PLAN_2026_11_13.md` mục 17.

**M10 source ZIP direct delivery — 13/11/2026:** Khi chuyển bản firmware mới cho operator phải đưa ZIP toàn source STM32CubeIDE cùng HEX/BIN trực tiếp trong chat. Cập nhật CI tạo source ZIP từ exact SHA qua `git archive`, lưu checksum và version trong artifact cùng binary; bảo toàn M9, hardware test chưa PASS.

**M10 validated source / binary naming — 13/11/2026:** commit \`752569d6\` đã đạt host regression, full ARM compile/link, Windows PowerShell syntax (CI run43313758582). Đang đổi script CI output sang \`control_motor_M10_ethernet.*\` để tránh nhầm file với M9; chưa hardware PASS/FLASHED. M10 branch only, M9 unchanged.\n\n**M10 CI + MDIO review — 13/11/2026:** candidate source SHA \`a6951d45\` đã PASS 3 job GitHub Actions run43313309315. Review sau CI tìm thiếu MDIO CSR clock divider trong HAL; bổ sung HAL_ETH_SetMDIOClockRange trước đọc PHY và CI mới. Không nâng CI thành hardware PASS; Ethernet Windows chưa ping/UDP. Bản build M10 đặt artifact tên M10-ethernet-SHA để không nhầm hồ sơ M9. Nhánh M9 không đổi.\n\n**M10 SOURCE/CI CANDIDATE — 13/11/2026:** Thêm bare-metal ARP/ICMP ping/UDP echo5005, PHY monitor LAN8742A, eth DMA descriptors và fixed buffers trong SRAM2 16KiB noncacheable MPU, Windows PowerShell UDP echo script và C host regression; không thêm LwIP/TCP hay motor control. IP M10 \`192.168.10.20/24\`, Windows đã xác nhận \`192.168.10.10/24\`. Milestone S01 chưa đạt cho đến khi CI exact-SHA và test ping/UDP thật trên NUCLEO an toàn. Không ghi đè M9. Chi tiết \`docs/milestones/m10/M10_ETHERNET_PLAN_2026_11_13.md\`.

**M10-S01 Windows host config USER-REPORTED — 13/11/2026:** Ethernet 2 `192.168.10.10/24`, `Preferred`, không gateway, link Up/100 Mbps. Không đổi IP Windows/Wi-Fi. Mục tiêu STM32 `192.168.10.20/24` chưa được cài trong firmware; chưa có ping/UDP. Source audit: HAL_ETH_Init có nhưng thiếu tầng protocol và DMA descriptor section chưa được linker chỉ rõ địa chỉ. Bước phát triển tiếp theo là firmware M10 IP/ARP/ICMP/UDP echo + ETH DMA/linker/cache + CI, chỉ thử phần cứng khi đã cô lập motor và có rollback M9.


**M10-S01.1 USER-REPORTED LINK — 13/11/2026:** Windows adapter `Ethernet 2` báo `Up / 100 Mbps` khi thử RJ45 onboard NUCLEO-F767ZI. Đây là link vật lý ở đầu PC, chưa xác minh IP/ARP/ICMP/UDP hoặc firmware mạng; không đánh dấu S01 hoàn thành. Kế tiếp đọc `Get-NetIPConfiguration` trên `Ethernet 2` để biết IP hiện tại trước khi thay đổi cấu hình. Wi-Fi không sửa; nhánh M9 bất biến.

**M10 RJ45 CONFIRMED — 13/11/2026:** Người dùng xác nhận dùng RJ45 onboard NUCLEO-F767ZI (ST UM1974: CN14, U9 LAN8742A RMII, JP6/JP7 ON). M10-S00 cập nhật lựa chọn phần cứng; chưa có bằng chứng link, IP, ping, UDP hoặc flash. M10-S01 Windows bắt đầu bằng cáp RJ45 và quan sát trạng thái Ethernet NIC chỉ-đọc. Ubuntu M10-S02 sau Windows. Kế hoạch tại `docs/milestones/m10/M10_ETHERNET_PLAN_2026_11_13.md`; M9 giữ nguyên.

**CẬP NHẬT M10 — 13/11/2026.** Người dùng quyết định tách Ethernet giữa laptop và STM32F767ZI thành milestone mới **M10** để không ảnh hưởng M9. Nhánh `feature/m10-ethernet-windows-ubuntu` được tách từ exact M9 HEAD `7fd8ab82552efb59de12d12e6960eaeda8149d16`. M9 Profile4 source baseline `b1c1e9c4d8f7d191b21123a328ee1dea550595da` giữ nguyên; mọi xác nhận M9 trước đó giữ đúng mức chứng cứ.

**Roadmap M10:** S00 audit ETH RMII/LAN8742A/HAL/DMA/cache, phần cứng và an toàn (đang lập tài liệu); S01 kết nối Windows bằng IPv4/ICMP/UDP echo; S02 thử lại Ubuntu với cùng protocol; S03 hồi quy và bàn giao. M10 hiện chỉ có branch/tài liệu: không có firmware IP mới, không có build/flash M10, chưa có Windows/Ubuntu network PASS. Kết quả GitHub CI của M9 không đồng nghĩa Ethernet PASS. Tài liệu: [M10 plan](milestones/m10/M10_ETHERNET_PLAN_2026_11_13.md) và [M10 handoff](milestones/m10/M10_SESSION_HANDOFF_2026_11_13.md). Chỉ đọc `docs/PROJECT_CURRENT.md` từ main để xác định nhánh hiện hành, không dùng snapshot M9 cũ.

**CẬP NHẬT 11/11/2026 — NGƯỜI VẬN HÀNH XÁC NHẬN KẾT QUẢ TRÊN XE.** Trong bối cảnh bản bàn giao `b1c1e9c4`/profile4, người dùng xác nhận bánh tạo phản lực khi bị tác động và không còn quay qua lại nhiều lần để dò góc trong lần thử. Đây là **USER-REPORTED định tính**, chưa kèm log SHA MCU, lực/góc/thời gian/dòng/nhiệt hoặc phạm vi từng trục/tải. CI firmware run42759998485 có ba job kiểm tra/build thành công. Động học tổng thể chưa tích hợp, SELECT tạm hoãn. Bản bàn giao hai phiên và nội dung báo cáo mới nằm tại [hồ sơ 11/11](milestones/m09/M9_SESSION_HANDOFF_2026_11_11.md). Các khối có ngày cũ bên dưới giữ trạng thái tại thời điểm đã ghi.

# Milestones — Xe tăng cướp bóng (STM32F767ZI)

**CẬP NHẬT 10/11/2026 — GHÌ RỒI THẢ BỊ HUNTING.** Người dùng báo phản lực có nhưng dò góc lâu/quay qua lại. Lần báo chưa có SHA MCU; mốc đã giao c9fd47fd, profile4 trước đó chỉ là nháp chưa push. Bản sửa gộp giữ tải liên tục với tốc độ Q8 lọc60ms, ngừng tích lũy I khi đang về đích, xả I đẩy sai chiều khi quá đích, Kp8/4 thay16/8. I vẫn giữ khi đúng goal/đứng yên; không thêm timer nghỉ.216 fixture bỏ tải/trễ có tiêu chí quá độ PASS,36 fixture giữ tải và600s exact-goal I retention PASS, UBSan và41 regression PASS. Đây là HOST, chưa kết luận hardware hunting đã hết. Xem [báo cáo giảm hunting](milestones/m09/reports/M9_RELEASE_SETTLING_2026_11_10.md).


**HIỆN HÀNH — M9 GIỮ TRỤC LIÊN TỤC, PROFILE4 (2026-11-10, giờ Việt Nam).** Người dùng nhắc lại đây là bài toán chính của M9. Bản c9fd47fd/profile3 hồi vị có nghỉ không đáp ứng đầy đủ yêu cầu; gọi hoàn thiện là kết luận quá mức. Đã thay cấu hình mặc định bằng PI vị trí + D vận tốc: giữ I/lực bù tại goal, không NO_PROGRESS/cooldown định kỳ khi bị ghì, bỏ ngưỡng8RAW (bỏ nhiễu±1RAW), anti-windup và xóa I khi STOP/NC/owner/fault. Giữ sampler20ms/trục, lease50ms và hai fix Rotate.41 kiểm tra local,36 mô hình tải/ma sát, giữ output tại goal600s giả lập và UBSan PASS; CI/ARM phải kiểm đúng SHA. Logic liên tục đã thực hiện; mô-men/nhiệt và độ lệch thật **CHƯA KIỂM CHỨNG**. [Hồ sơ sửa đúng yêu cầu M9](milestones/m09/reports/M9_CONTINUOUS_HOLD_CORRECTION_2026_11_10.md). Các chỉ dẫn profile3/“final hồi vị” bên dưới là lịch sử đã được thay thế.


**BẢN BÀN GIAO M9 FINAL — 2026-11-09 UTC.** Người dùng yêu cầu chốt trong một lượt, không thêm vòng thử mẫu. Bản hiện hành thay profile xung thử bằng **profile3 phục hồi vị trí hai trục**: dải M8 LEFT175..300/RIGHT50..100CCR, bù ma sát giữ qua tiến triển, dừng theo phản hồi góc; poll10ms luân phiên, lease50ms, sensor80ms; kẹt/hết đợt nghỉ riêng từng trục rồi tự phục hồi. STOP/NC/sensor/owner vẫn thu hồi; không có ngưỡng lệch32RAW. Hai fix Rotate và handoff HOLD→Rotate từ nền `a944da4f` được giữ.40 lệnh hồi quy local,162 mô hình giả lập và UBSan PASS; CI/ARM phải được kiểm ở đúng SHA. **Phần mềm đã triển khai; hardware profile3 CHƯA KIỂM CHỨNG**, commissioned vẫn0 (không khóa profile3). Không yêu cầu Live Expressions hoặc vòng thử trung gian để nhận mã final. Hồ sơ hiện hành: [M9_FINAL_DELIVERY_2026_11_09.md](milestones/m09/reports/M9_FINAL_DELIVERY_2026_11_09.md). Các khối “hiện hành/pending/next” cũ bên dưới là lịch sử, không thay thế chỉ thị final này.


**HIỆN HÀNH 2026-11-09 — TIẾP TỤC M9 TRÊN NỀN ROTATE ĐÃ FIX.**
Theo chỉ thị mới, M9 đã được tiếp tục trên `feature/m9-steering-active-position-hold`.
Nền firmware là `b382354ec1592589843f4b579643e5b1abbbecf0`, đã có xác nhận Rotate
RIGHT5s/LEFT10s; hồ sơ nền là `22e7eb5cd18c2441e89af1170831efe39fbc38a8`.
Tích hợp toàn bộ M9 mới nhất từ `3df43edde8f53b5e84561704189a83ac8286a56b`.
Commit tích hợp dùng22e7eb5 làm parent thứ nhất và3df43ed làm parent thứ hai,
giữ cả lịch sử, không force-push và không đổi nhánh M8 đã thử thành công.
Các ghi chú M9 tạm dừng bên dưới là lịch sử đã được chỉ thị này thay thế.
Cả hai fix Rotate được giữ: R2 tiếp tục khi chỉ có RPM bánh thụ động; timer spin
chỉ tính từ lúc wheel API nhận lệnh. M9 nhường HOLD ngay khi Rotate hoàn chỉnh
đang chờ arbitration, cắt lease/deadline cũ trước khi R2 ghi PWM đầu tiên.
Giữ candidate M9 LEFT300CCR/<=200ms, RIGHT85CCR/<=12ms và PD30/10 như3df43ed;
chưa có log hardware xác nhận candidate HOLD này. Rotate PASS của b382354e
không tự chuyển thành hardware PASS của bản M9 tích hợp. Xem [báo cáo tích hợp](milestones/m09/reports/M9_ROTATE_BASE_INTEGRATION_2026_11_09.md).


**XÁC NHẬN HIỆN HÀNH 2026-11-09 — ROTATE ĐÃ HOẠT ĐỘNG TRONG HAI LẦN THỬ MỚI.**
Người vận hành xác nhận đã sửa được lỗi. Log MCU `b382354ec1592589843f4b579643e5b1abbbecf0`
ghi RIGHT yêu cầu5s, thời gian lệnh xoay5006ms; LEFT yêu cầu10s, thời gian10002ms.
Cả hai result1/started1, hai MIN NC hợp lệ, trip0, không hủy. Đây là PASS cho hai
lần thử được ghi và xác nhận chuyển động của người vận hành. R2 chỉ12–13ms và
passiveFrames0, nên log này không kiểm chứng riêng toàn hành trình R2 từ CENTER
hoặc chứng minh RPM thụ động là nguyên nhân duy nhất của log lỗi cũ.
Giữ `b382354e` làm mốc firmware Rotate đã thử thành công; M9 vẫn tạm dừng.
Không tiếp tục chỉnh Rotate hoặc tự quay lại M9 khi chưa có chỉ thị mới.


**CẬP NHẬT HIỆN HÀNH 2026-11-09 — SỬA HỦY R2 DO RPM BÁNH THỤ ĐỘNG.**
Log MCU `d4894029` xác nhận 4/4 Rotate bị hủy trước spin: R2 chỉ chạy 170–350ms,
`pos=9`, `result=4`, `started=0`, `nc=0`, `trip=0`. Log cũ chưa có mask của điều kiện
hủy. HOST đã tái hiện đúng chuỗi lỗi này khi bánh quay thụ động trong lúc đánh lái.
Sửa gate Voice R2/45: đứng yên trước khi nhận lệnh; khi đã đánh lái chỉ yêu cầu
không có lệnh/PWM kéo bánh. RPM thụ động không tự hủy owner. Spin vẫn chờ RPM
về mức hợp lệ qua wheel API gốc, thời gian xoay chỉ bắt đầu khi API nhận lệnh.
UART thêm `passiveFrames`, `abortSrc`, `abortMask`, `permit`. M9 vẫn tạm dừng;
nhánh hiện hành `feature/m8-r1-voice-center-right-late-fine-10raw`.
Chưa có kiểm chứng trên xe của bản sửa mới. Xem [báo cáo sửa R2](milestones/m08/reports/M8_VC02_ROTATE_R2_CONTINUATION_2026_11_09.md).


**HIỆN HÀNH 2026-11-09 — TẠM DỪNG M9, SỬA VOICE ROTATE TRÊN NỀN M8.**
Theo chỉ thị mới của người vận hành, nhánh đang làm là `feature/m8-r1-voice-center-right-late-fine-10raw`,
phát triển trực tiếp từ mốc tiền đề M9 `d367618d4d9c4c382a9a7208f9b878dfefa21ace`.
Xác minh HEAD của nhánh này; các chỉ dẫn M8-S15 cũ bên dưới là lịch sử.
M9 HOLD tạm dừng, được giữ riêng tại `feature/m9-steering-active-position-hold`
(HEAD đã kiểm tra `3df43edde8f53b5e84561704189a83ac8286a56b`);
MCU cuối cùng có log M9 xác nhận là `b89b4d5c45c6173f5d726b9b1d9f7f755af05fe1`,
chưa được coi là đã flash 3df43ed. Không merge M9 vào nhánh sửa M8.
Mục tiêu hiện tại: Rotate LEFT = R2 → L2, RIGHT = R2 → L1, giữ xoay đủ số giây
sau khi bộ điều khiển bánh chấp nhận khởi động; giữ nguyên NC/STOP/PS2/PID.
Chi tiết, giới hạn bằng chứng và cách cập nhật/test: [M8_VC02_ROTATE_STARTUP_2026_11_09.md](milestones/m08/reports/M8_VC02_ROTATE_STARTUP_2026_11_09.md).

> **2026-11-09 — LEFT recovery300CCR/<=200ms, SOURCE/HOST chờ MCU:** USER báo ERR và iOVER đều tắt,RUN nhấp nháy,motor có tiếng rít nhưng đĩa lái đứng yên. LED/RUN không đo mô-men; chưa xác định nguyên nhân duy nhất. Ghi chúM8 đã có ca175CCR/30–45ms không dịch cảm biến,assistant đã bỏ sót khi chọn burst đầu. Bản mới dùng LEFT300CCR (trần chạy CENTER hiện có),cửa sổ tối đa200ms,cắt sớm theo goal/damping/STOP/NC/cảm biến và deadlineSysTick. Đây là cấu hình thử do assistant chọn,không phải giới hạn dòng/nhiệt đã nghiệm thu. RIGHT vẫn85CCR/12ms do chưa có powered test. PD nền30/10,4cửa sổ/vòng,cooldown>=3s+budget hồi,không max_error_raw. Host300/200,goal cut sớm,mainblocked225ms và sanitizer kiểm riêng; CI exactSHA trước flash. MCU cuối vẫnb89b4d5. Xem docs/M9_H2B1_LEFT_RECOVERY_WINDOW_2026_11_09.md.

> **2026-11-09 — MCU log184953: trợ lực LEFT đã phát, chưa về center:** 13dòng hợp lệ trênb89b4d5c45c6173f5d726b9b1d9f7f755af05fe1. Seq3 LEFT kick0→4→8→12,peak175CCR,sai số tại các nhóm−89→−83→−78→−78RAW;cuối23053ms state6/reason13/active1,retry3,appliedLms3916. Xác nhận đường software/adapter burst hoạt động và budget4đợt nghỉ có giữ goal; không chứng minh mô-men,thời lượng điện hoặc tự về center. RIGHT sai số<=2RAW,output/kick0,chưa thử lực. Seq4 là CENTER mới,gần0sai số rồi state4/reason1=NEW_OWNER;không dùng làm bằng chứng HOLD tự hồi hoặc STOP2. Cần quan sát cơ khí bên trái nhích/giật theo burst hay đứng yên trước chỉnh tiếp. Docs-only:giữ MCUb89b4d5,không flash/lặp phép thu chỉ để chứng minh kick đã kích;không tự nâng lực từ file.

> **2026-11-09 — HOLD trợ lực thắng ma sát, SOURCE/HOST chờ MCU:** USER yêu cầu thực hiện bước tạo phản lực sau log181422. PD nền vẫn30/10CCR; thêm burst LEFT175CCR/30ms,RIGHT85CCR/12ms từ giá trị tinh chỉnh CENTER hiện có. Chỉ trợ lực khi lệch>=8RAW,PD kéo đúng về goal,vận tốc<=20RAW/s ổn định200ms và có mẫu mới; sau burst PWM0>=200ms/mẫu mới. Tối đa4burst mỗi trục mỗi vòng; reason13 nghỉ hai trục,giữ goal,nghỉ>=3000ms và hồi đủ budget rồi retry. SysTick chỉ cắt burst hết hạn,không gia hạn bởi vòng main; adapter trả số PWM thực đã ghi,kickL/R đếm lần trợ lực. No-progress dùng thời gian output tích lũy qua khoảng0. Giữ STOP/NC/sensor/hành trình và bỏ32RAW; không bật commissioning2. Mức mới là lựa chọn thử nghiệm,không phải giới hạn dòng/nhiệt hoặc motor PASS. Xem docs/M9_H2B1_BREAKAWAY_ASSIST_2026_11_09.md.

> **2026-11-09 — MCU log181422: giữ goal toàn hành trình + tự retry đã quan sát, phản lực chưa đạt:** 19 dòng hợp lệ trên32520fe0c86facf59756e6c0071985541f7f42d0. Seq2 giữ active1 dù peakError149RAW, tự retry4 lần tại8913/15602/23247/29948ms,LEFT peak30CCR/applied5166ms,cuối30960ms còn lệch−138RAW; không có RANGE5. Seq3 LEFT applied1001ms rồi STOP state4/reason2/active0/lease0 tại9385ms,còn lệch−120RAW. RIGHT peakPWM/applied0 vì sai số không quá4RAW. Xác nhận giới hạn sai số32 đã bỏ, retry và STOP phía phần mềm; không xác nhận lực/mô-men/return hoặc dòng/nhiệt. Không tăng PWM từ log này. Docs-only: giữ MCU32520fe,không cần flash lại hoặc lặp phép thử cùng30/10 chỉ để xác nhận hai lỗi logic đã sửa. Bước tiếp là đánh giá đường tạo lực/hiệu chỉnh actuator; thiếu lực thắng ma sát vẫn là giả thuyết.

> **2026-11-09 — Bỏ giới hạn sai số HOLD32RAW sau log175629 (SOURCE/HOST, chưa flash):** USER yêu cầu bánh bị đẩy lệch trong hành trình hợp lệ phải tiếp tục được kéo về. Đã xóa max_error_raw và hai nhánh hủy goal theo sai số trong Begin/Step, không thay32 bằng một trần lệch khác. Main vẫn kiểm tra góc đo và goal theo hành trình hiệu chuẩn; STOP/NC, sensor stale/jump, service/port và owner mới vẫn hủy goal. Profile30/10CCR và cơ chế nghỉ/retry11/12 không đổi. HOST tái hiện chính LEFT1919/goal1886/error−33 và sai số33..400RAW cả hai dấu/trục, vẫn giữ goal; lỗi ngoài hành trình vẫn ngắt. MCU cuối xác nhận làaf6a43d, lực kéo về thật/dòng/nhiệt chưa đạt. Xem docs/M9_H2B1_FULL_TRAVEL_RECOVERY_2026_11_09.md. Cập nhật này thay thế mọi ghi chú giữ maxError32RAW trước đó.

> **2026-11-09 — HOLD tự thử lại có giới hạn (SOURCE/HOST, CHƯA THỬ TRÊN XE):** USER xác nhận đẩy lệch rồi thả tay nhưng bánh không quay lại, chưa có số đo dòng; yêu cầu luôn cố gắng tạo lại phản lực và không muốn chờ đo dòng. Đã đổi riêng NO_PROGRESS11/EFFORT_BUDGET12 thành COOLDOWN6/active1: giữ nguyên hai goal, đưa cả hai PWM về0, hồi đủ ngân sách output rồi tính lại điều khiển từ góc mới và tự thử tiếp. Không tăng trần30/10CCR, không thêm hoặc tuyên bố có giới hạn dòng. STOP/NC/sensor/range/owner vẫn hủy goal, không tự khởi động lại. Đây là triển khai có giới hạn của yêu cầu; không phải cấp lực vô hạn hoặc đã sửa được phản ứng cơ khí. Xem docs/M9_H2B1_PERSISTENT_RETRY_2026_11_09.md.

> **2026-11-09 — First MCU powered-tuning register-output/cutoff evidence (NOT HOLD response PASS):** private UART M9H2B1_HOLD_20261109_172834.txt has3 complete rows, SHA621a5ce87385600314404bc8866662c0102f4df4 seq1/source2 CENTER/profile1. WAIT_DATA at37ms -> HOLDING at109ms -> FAULT reason11(NO_PROGRESS) at1868ms, active0/lease0/faultAxes1. LEFT peakCCR30, acknowledged nonzero output1007ms, final/peak error23RAW (goal1886,raw1909); RIGHT peakCCR/output-time0, peak error3RAW. Firmware cut both on its response guard, not a captured Voice STOP. Driver torque, release timing, current and thermal result are not established. No automatic PWM increase; next required observation is whether LEFT was released promptly or still externally held during the no-progress interval. Docs-only update: keep MCU621a5ce, do not reflash or repeat old static logs for this record.

> **2026-11-09 — USER-authorized powered H2-B1 tuning:** USER requests actual continuous two-axis HOLD using existing STOP/NC, without a prerequisite motor-supply disconnect test. New profile1=TUNING permits PWM after fresh eligible BOTH-DONE; POWER_COMMISSIONED remains0 and means current/thermal acceptance is pending, not power locked in profile1. Initial engineering caps LEFT30/RIGHT10CCR (3%/1%), independent PD/slew,200ms reversal blank; no-progress1s and recoverable output-time budget cut BOTH axes on tuning fault, with no auto-resume. No fixed HOLD session expiry. Boot has no target/output. Source/HOST verified locally; new CubeIDE build/flash/physical test still pending. See docs/M9_H2B1_POWERED_TUNING_2026_11_09.md. Older closed-power/pending notes below are dated history; do not demand the rejected disconnect pretest or repeat validated H1/H2-B0/unpowered B1 logs.

> **2026-11-08 — H2-B1 MCU uncommissioned integration observed:** private UART firmware `4d004757f48f67c1b1b5192b8020c3e8d196ba9a`, four complete lines across seq1/source2 CENTER and seq2/source3 Voice angle. Both retain two goals beyond5s (5002/5001ms), active1/state2/reason7, commissioned0/lease0, all PWM/peakPWM/appliedMs/everApplied0. This is LIMITED MCU target-retention/telemetry PASS, not powered HOLD, current/thermal/load or fault-injection acceptance. Latest DOCX identifies DC775 geared motors: wheel110rpm x4, TURN LEFT30rpm, TURN RIGHT32rpm; manufacturer/winding/gearbox model and safe stationary current are not specified. See docs/M9_H2B1_FULL_HOLD_2026_11_08.md. Earlier pending/819f635 notes below are dated history.

> **H2-B1 SOURCE/HOST CI VERIFIED (2026-11-08):** source `ac4fc082167bb13b299cba089bc8998e4d1bd2da`, GitHub Actions [42467841303](https://github.com/Spring-Mustache/control_motor/actions/runs/42467841303) completed SUCCESS. Linux full persistent two-axis controller + production main hooks and all legacy regressions PASS; Windows native PowerShell5.1 parser PASS. Physical commissioning remains0; CubeIDE/MCU/HOLD torque/thermal/load validation pending. A following docs-only HEAD is not a new actuator implementation.

> **2026-11-08 — USER clarified FULL H2-B1 (not H1):** delivery is persistent TWO-axis position HOLD, no3s expiry and no single-axis/short-session substitute. Full C controller + atomic HAL owner route + main idle/PS2/Voice/NC handoff are now SOURCE-STAGED with local strict GCC tests120s(controller)/60s(main hooks) PASS. Physical commissioning remains CLOSED0; PWM caps/gains/reversal timings are unverified, so no powered HOLD is enabled or claimed. GitHub CI on the new source and CubeIDE/MCU validation remain separate. See docs/M9_H2B1_FULL_HOLD_2026_11_08.md.

> **2026-11-08 — USER-REPORTED motor-lead current baseline:** User measured on wires FROM driver TO motor (not driver input). During CENTER travel LEFT0.8–1A and RIGHT≈2A; after stopping meter reads0A on both. Earlier LEFT5A/RIGHT10A were estimates from discussed motor powers80/200W, NOT verified continuous/stall/HOLD ratings. These readings are a running-current baseline, not safe HOLD limits; meter type/bandwidth and thermal/standstill-current envelope remain unverified. MCU firmware stays819f635; H2-B1 powered output has not been implemented.

## HIỆN HÀNH 2026-11-08 — H2-B0 MCU static integration/telemetry PASS một lượt; H2-B1/H3 pending

**2026-11-08 — H2-B0 MCU STATIC INTEGRATION/TELEMETRY PASS (1 healthy Voice CENTER run):** Private user log `M9H2_GUARD_20261108_151606.txt`, MCU firmware `819f635aafbe9dde3ee0e4b9c5c8e6cbc282e0c2`, seq1/source2. H2-A state6/reason1 and H2-B0 bState3/bReason1 completed 3003ms, 268 guard updates; freshL/R267/268; sensorErr/deniedNC/deniedOwner/blockBits/dropped0; normal VOICE1->IDLE0 accepted. bPeakL/R0 and bEligibleL/R0; bCcrL/R=dutyL/R=0, powered0. This validates one quiet static integration window, NOT nonzero-candidate/disturbance/STOP-NC fault-injection or powered HOLD. H2-B1/H3 remain pending; no firmware changes in this documentation update.

**USER clarification (2026-11-08):** Động học chưa hoàn thành để tích hợp/nạp vào firmware; SELECT tạm hoãn. Không tự đồng nhất hai trạng thái hoặc coi nội suy RAW của Voice là động học bánh xe hoàn chỉnh.

Chi tiết mới: [H2-B0 MCU result](milestones/m09/reports/M9_H2B_POWER_GATE_2026_11_08.md). Các trạng thái SOURCE-only hoặc MCU pending cũ phía dưới là snapshot trước file151606.

## HIỆN HÀNH 2026-11-08 — H2-B0 SOURCE/HOST CI PASS, MCU new log pending; H2-B1 powered pending

**M9 H2-B0 SOURCE CI VERIFIED 2026-11-08:** Firmware source 9e4f4533, Actions42460572191 SUCCESS Linux+Windows, physical output locked0; CubeIDE/MCU pending. [H2-B0 detailed report](milestones/m09/reports/M9_H2B_POWER_GATE_2026_11_08.md).

**M9 H2-B0 SOURCE 2026-11-08:** Bounded hold candidate policy after H2-A guarded DONE, hyst 8/4 RAW, veto wrong-sign score; compiled physically LOCKED output0, additional UART bFields, no actual new PWM. H2-B1 powered pending measured motor/driver electrical and STOP/NC. See docs/M9_H2B_POWER_GATE_2026_11_08.md.

**M9-H2-A REAL MCU 3s PASS 2026-11-08:** Firmware SHA `5dd1502`, one full Voice CENTER source2 seq2; H2 state6 reason1 duration3000ms modeStart1->modeNow0 modeOK1, deniedOwner/NC0 sensorErr0 blockBits0 duty0 powered0, H0/H1 3s each PASS. Not powered hold H2-B. [M9 H2A detailed data](milestones/m09/reports/M9_H2_GUARD_SOURCE_2026_11_07.md).

**M9-H2-A HANDOFF FIX SOURCE CI PASS 2026-11-08:** `977533f` GitHub Actions `42459137638` completed SUCCESS Linux C + Windows PS5.1; only normal post-DONE Voice->IDLE/PS2->IDLE allowed, reject takeover, H2 PWM remains hard zero. Target CubeIDE/MCU retest 3s PENDING.

**M9-H2-A MCU LOG UPDATE 2026-11-08:** Dòng H2-A từ MCU SHA 8214610 abort 13ms reason3/blockBits256 do mode VOICE->IDLE sau DONE bị guard cũ coi mất quyền. Dữ liệu duty0/powered0 và không lỗi sensor/NC. Đã sửa chính xác whitelist handoff, giữ STOP/NC/owner/voice pending gates, thêm UART modeStart/Now/OK; CI SHA mới và hardware 3sec pending. File UART thứ hai bị ghép H0_DRIFT+M8R1_FINE, không có H2. [H2 report](milestones/m09/reports/M9_H2_GUARD_SOURCE_2026_11_07.md).

**M9-H2-A SOURCE + EXACT HOST CI PASS 2026-11-07:** Commit `55db22f67c81517ada48106f5a506b7b367b7e4c` GitHub Actions `42370515934` COMPLETED/SUCCESS, Linux actual-C and Windows PowerShell5.1 parser. Chưa CubeIDE/Flash/MCU real H2A evidence, H2-B ACTIVE chưa có. 

**M9-H2-A SOURCE 2026-11-07:** Guard OFF/MONITOR/SHADOW/FAULT/COMPLETE viết bằng C, chỉ sau M8 DONE2 và goal R1/Voice5..40; màn giám sát STOP/NC/owner/wheel/stale/limit/time, score near-goal PD KHÔNG PWM. `M9H2_POWER_PERMITTED=0U`, dutyL/dutyR=0, `M9H2_GUARD` UART safe idle; target/host CI phải kiểm tra SHA mới. H2-B powered không được thực hiện vì chưa có dòng/nhiệt/PWM0 xác nhận. [Chi tiết H2-A](milestones/m09/reports/M9_H2_GUARD_SOURCE_2026_11_07.md).

**M9-H1 REAL ON-MCU DATA 2026-11-07:** Bốn lượt động cơ đánh lái M8 thật `result=2`, 130/130 frames, actual AS5600+CCR+u_shadow, SHA `3dbdfaf`; **dynamic measurement DATA CAPTURE PASS**. Shadow cap ±40 xuất hiện nhiều và dấu u ngược với lỗi khi còn cách đích 150..180RAW, nên không được áp thẳng vào H2; H0 seq3 reason3 after1180ms chứ không hoàn tất 3s. No external load/current/thermal evidence. [Phân tích đầy đủ](milestones/m09/reports/M9_H1_REAL_DRIVE_CAPTURE_2026_11_07.md).

**M9-H1 REAL DRIVE (2026-11-07, SOURCE + HOST CI PASS):** Actions `42368389841` SUCCESS đúng source `93551551422559914052ec8b8671a521715714b4` (GCC C thật+no motor write & Windows PowerShell parser). CubeIDE Build/Flash/MCU REAL logs **chưa có**, không được coi dynamic data PASS.

**M9-H1 REAL DRIVE (2026-11-07, SOURCE-STAGED):** Người dùng yêu cầu một bài lấy dữ liệu động từ **motor thật**, không mô phỏng hay Live Expressions. Code đã bổ sung bounded RAM flight recorder 80 frame (≥80ms/frame) khi M8 thực hiện R1/Voice5–40, chụp raw+actual CCR+góc lỗi+vận tốc H1+candidate H1, chỉ gửi `M9H1_REAL_BEGIN/FRAME/END` sau cả owner/wheel dừng. Script `tools/capture/capture_m9_h1_real.ps1` gom 4 lệnh thực cùng H0/H1 3s. **Chưa có log MCU REAL hoặc Build/Flash của firmware này; không được coi H1 dynamics PASS**. Đọc [M9-H1 REAL](milestones/m09/reports/M9_H1_REAL_DRIVE_CAPTURE_2026_11_07.md).

**M9-H1 MCU DATA CAPTURE (2026-11-07):** Bốn cặp UART H0/H1 từ MCU SHA `00ccaeace99a6948880ecf85061dea5d2f77514e` đều reason1 và shadowOnly1, H0 peakDrift ≤1RAW, H1 peakVel=0/peakCmd=0, tổng noise28, all bad/stale/jump/drop0. **Đạt static on-MCU telemetry/filtered-noise gate**, chưa chứng minh phản hồi lực khi |error|≥8RAW hoặc release-load thật. Không tự suy H2 powered PASS. Xem [H1 detailed review](milestones/m09/reports/M9_H1_PD_SHADOW_2026_11_06.md).

**M9-H1 SOURCE + HOST CI PASS (2026-11-06):** GitHub Actions `42237917589` **SUCCESS** trên exact `7d8c98e14a0fd0cc35fc95c1a45d51988d464c2b` (Linux GCC C thật + H0/M8 regression + Windows PowerShell). Target CubeIDE/Flash/real MCU H1 log vẫn chưa có. Đã chuẩn bị mô-đun tính PD SHADOW trên branch M9, chưa cấp điện hay giữ trục; 100ms velocity window lọc nhiễu 1RAW, e deadband/hysteresis, stale/jump/STOP/owner interlocks theo H0, kết quả UART idle `M9H1_SHADOW`. [Xem H1 chi tiết](milestones/m09/reports/M9_H1_PD_SHADOW_2026_11_06.md). HOST exact-SHA/target phải xác minh sau commit.

**M9-H0 KẾT QUẢ 2026-11-06:** SOURCE + exact SHA CI PASS tại `8c2b3fe7`; người dùng cung cấp **4/4 dòng MCU UART** đủ 3s (seq1..4, reason1) và valid AS5600 cả hai trục. Độ trôi đỉnh tối đa 1 RAW mỗi trục, peakErr ≤5 RAW, invalid/jump/drop=0. Đánh dấu **H0 DATA CAPTURE PASS GIỚI HẠN** cho dữ liệu tĩnh, **không** coi là HOLD chịu ngoại lực, không có H1/H2/H3 motor. Bản ghi private không đưa lên repo. Kết quả được giải thích trong H0 doc.

**M9-H0 đã có source:** `Core/Src/m9_h0_drift.c` + `main.c` read-only post-DONE, `tools/verify/verify_m9_h0_drift.py` GCC test, `tools/capture/capture_m9_h0_drift.ps1` UART idle. Đây không phải HOLD ACTIVE; trước khi kết luận PASS cần xác minh CI SHA, CubeIDE build/flash và log. [Chi tiết H0](milestones/m09/reports/M9_H0_PASSIVE_DRIFT_2026_11_06.md).

**Milestone hiện hành M9:** `feature/m9-steering-active-position-hold` xuất phát đúng từ `d367618d4d9c4c382a9a7208f9b878dfefa21ace` (branch được tạo, đã kiểm tra HEAD trước commit tài liệu). **Người dùng chọn phương án CHỈ PHẦN MỀM**, giữ góc bằng mô-men motor DC, đọc AS5600, điều khiển PWM/DIR qua CCS_SHB12. Không đầu tư thêm phanh hoặc driver. Chưa có logic HOLD, CubeIDE Build, Flash hoặc nghiệm thu HOLD.

| ID | Kết quả cần có | Trạng thái 2026-11-06 |
|---|---|---|
| **M9-H0** | Giám sát 3s sau DONE, không phát lực; 4 bản ghi MCU với cảm biến hợp lệ, lệch đỉnh ≤1 RAW | **SOURCE + HOST CI PASS; on-MCU UART DATA CAPTURE PASS giới hạn** |
| **M9-H1** | PD shadow Q8; 4 cặp H0/H1 UART source SHA 00ccaeace có peakCmd0/peakVel0, 28 noise suppressed | **SOURCE + HOST CI PASS; MCU UART STATIC CAPTURE 4/4 PASS giới hạn, chưa phản ứng tải/ACTIVE** |
| **M9-H2** | HOLD_ACTIVE opt-in boot OFF, giới hạn lực/thời gian, thử gá có NC/STOP và ngắt nguồn motor độc lập | **PLANNED / chưa powered test** |
| **M9-H3** | Tích hợp HOLD với PS2, VC-02 và chạy bánh, nghiệm thu safety/gá/tải riêng | **PLANNED** |

**Bảo toàn bằng chứng M8:** firmware `9db12228f38c1589bc6229409e3e210f598561ed` được user báo **PASS** cho sáu lệnh Voice 15°/30°/40° LEFT/RIGHT, tương quan worst-point 94.4–97.2%; không phải PASS cho Voice45/NC/STOP/có tải. Trial RIGHT CENTER R1/Voice B0 fine-entry10RAW ở base `d367618d` có CI theo báo cáo trước, nhưng **chưa có xác nhận cải thiện trên phần cứng**. Không gộp hai mức kết luận.

**Vật lý/safety:** CCS_SHB12 chưa xác minh chế độ BRAKE cũng như trạng thái PWM0, không có measured stall current/thermal hay motor allowable current. Active torque hold khác khóa cứng cơ khí, có thể bật ngược khi tải biến mất; PD phải có damping, H2 chỉ sau các cổng kiểm tra và giới hạn motor-safe. **Nghiêm cấm tự chạy H2 chỉ vì M9 docs đã commit.**

**Tài liệu chi tiết:** [M9 plan và tiêu chí từng cổng](milestones/m09/M9_STEERING_ACTIVE_POSITION_HOLD_PLAN_2026_11_06.md). Các mục M8 dưới đây là hồ sơ/lịch sử đúng theo thời điểm viết, không phải M9 HEAD. Đọc phần M9 bổ sung ở cuối tài liệu và mục 1 hiện hành của `CONTEXT_HANDOFF.md`. Không tự tạo Release khi push.

---

## TRẠNG THÁI HIỆN HÀNH để tiếp quản (cập nhật kế hoạch 2026-11-01)

**ĐỊNH HƯỚNG PHẠM VI MỚI NHẤT [USER, 2026-11-01]:** chỉ hoàn thành chặng phát triển M8-S15 đến **S15.4** rồi quay về **tích hợp VC-02 với cơ cấu điều khiển xe**. S15.5 target góc/Ackermann **TẠM HOÃN vì chưa có động học**; S15.6 không còn là giai đoạn ưu tiên trước VC-02, hồi quy sáu motor/Gate A/B vẫn cần nghiệm thu riêng trong chặng tích hợp tiếp theo. VC02 parser/builder đã có nhưng executor hiện chỉ tiến/lùi thẳng; TURN/ANGLE/ROTATE chưa được kết nối thực thi motor. Chi tiết và thứ tự VC02-I1/I2/I3 đề xuất: `docs/milestones/m08/M8_S15_MILESTONE_PLAN_2026_11_01.md`. Không đụng firmware hoặc kích hoạt RIGHT 300CCR.

**ĐỊNH HƯỚNG M8-S15 MỚI (2026-11-01):** Manual D-pad/joystick RX ưu tiên quan hệ góc giữa hai cơ cấu lái, KHÔNG ép đồng tốc tuyệt đối hoặc thời gian T chung. Giữ LEFT, cải thiện RIGHT, dự đoán sai lệch góc, Fast Start + Level2 boot defaults; R1/R2 và lệnh góc biết trước dùng common-T có điều kiện (R2 chỉ nếu cả hai CENTER, R2 physical MIN/NC). S15.1 mới telemetry-only; lộ trình S15.2–S15.6 ở cuối và trong `docs/milestones/m08/M8_S15_MILESTONE_PLAN_2026_11_01.md`. Những khối S15 pilot cũ bên dưới là lịch sử, không phải lựa chọn manual mặc định mới.



**M8-S15 [NHÁNH HIỆN HÀNH, ĐÃ CÓ LOG PILOT]:** two independent calibrated steering goals, ONE completion time T. Branch `feature/m8-s15-dual-target-common-time`: SHA source lúc nhận log `cee4d8bce562d6c77c36dbe0991caab28b4d8d2b`, commit hồ sơ tiếp theo `2cd12a2f753e6df4a0a9e4a4d28d95ab628c09fa` (Actions `41204441709` PASS); branch M7-S15 cũ ở `bcf6c2a4e122de91ee8fdb864f5fe7cfd10cca5d` (pre-S14.7). S15 pure plan hỗ trợ target khác nhau; đường motor hiện chỉ pilot D-pad LEFT Level2 tới SOFT. Log 19:34–19:35: S15 enable1, started7, frames844; 6/7 lệnh D-pad LEFT tới SOFT hai trục, một lệnh nhả sớm, nhưng hai lượt từ gần **L_MIN→SOFT L_MAX / R_MAX→SOFT R_MIN** có RIGHT đến sau LEFT 448/669ms theo CSV (M8-S06 một lượt ghi 628ms). **Chưa đạt cùng T vật lý** và chưa thử arbitrary target. [USER] bổ sung khoảng hở R_MIN→NC còn 3 mm; log manual không có NC trip. CI exact SHA PASS; chưa có Clean Build/Flash SHA, đo dòng/quãng trôi sau CCR0/nguồn ngắt độc lập, Gate A/B. Không chồng S147/S148/S149, boot OFF, NC/STOP giữ nguyên. Xem `docs/milestones/m08/reports/M8_S15_DUAL_TARGET_COMMON_TIME.md` và mục cuối tài liệu; kiểm tra lại HEAD khi tiếp quản.


**M8-S14.10 [SOURCE-STAGED SHADOW ONLY]:** RIGHT terminal velocity profiling (S14.9 D-pad LEFT ON) from existing AS5600 RAW/s. Candidate bounded but never applied to PWM, no motor behavior change; 4 bin averages, 50ms RAW travel proxy is NOT coast. CI/CubeIDE/Flash/current/clearance need separate evidence. Refer `docs/milestones/m08/reports/M8_S14_10_RIGHT_TERMINAL_SHADOW.md`. No OFF tests.


**M8-S14.9 [SOURCE-STAGED]:** RIGHT terminal-lag forecast opt-in từ 4 lượt ON Level2 log 17:22 (337ms terminal skew), trước 180RAW, không đổi cap450/200, PI/P+D MAX, +12CCR, NC/STOP/SOFT. Flags PI và S149 đều boot OFF; Level2 boot=2. M8S00_S149 và 4 bin chẩn đoán. Chưa CubeIDE Build/Flash/current/coast/clearance/HARDWARE PASS. User chỉ muốn test ON, không yêu cầu PI OFF. Đọc `docs/milestones/m08/reports/M8_S14_9_TERMINAL_LEAD_ON_ONLY.md`.


**M8-S14.8 [SOURCE-STAGED]** USER chọn `steer_s142_trial_level=2` mặc định, LEFT450/RIGHT200 caps. PI S14.7 vẫn boot OFF nhưng latch được Level1 hoặc Level2 theo pilot D-pad LEFT; MAX giữa PI và S14.2 P+D positive boost, không SUM và không trim giảm LEFT. NC/STOP/SOFT, +12CCR, 180RAW/100RAW guards không đổi. Chưa CubeIDE Build/Flash, không có current/clearance/coast và hardware PASS. Xem `docs/milestones/m08/reports/M8_S14_8_LEVEL2_PI_PD_HYBRID.md`.


**ĐÍNH CHÍNH QUAN TRỌNG [USER, 2026-10-31]:** R1 LEFT `code=8` tại M8-S00 16:09 xảy ra vì **cơ cấu bị vướng vật cản**; người vận hành xác nhận **không phải lỗi hệ thống**. Đưa sự kiện này ra khỏi danh sách defect firmware chưa giải quyết, không sửa R1 vì sự kiện này. Log FAULT vẫn là lịch sử phản ứng bảo vệ đúng; những giả thuyết quán tính/stall phần mềm trước khi biết có vật cản không còn là nguyên nhân được ưu tiên. R1 code9 do RX và RIGHT R_MIN đến chậm là các việc độc lập.


**Nhánh M7-S15 lịch sử:** `feature/m7-s15-ps2-controls-restoration-staged` trên `Spring-Mustache/control_motor`. Nhánh làm việc **M8-S15 hiện hành ở dòng đầu tài liệu**; SHA phải xác minh trên GitHub trước khi đọc, không lưu tự tham chiếu tại HEAD trong tài liệu. Các mốc dưới đây là bằng chứng tại lúc cập nhật, không thay kết quả git ref/CI/hardware ở thời điểm tương lai.

- **M8-S14.5:** thuật toán thử ưu tiên RIGHT sớm về R_MIN đã commit ở parent `eb5f006e7112e4b85d510467292a94b13098c393`; `steer_s144_rmin_catchup_enable=0` vẫn là mặc định thử nghiệm. `steer_s142_trial_level=1`, `steer_s143_fast_start_enable=1` là cấu hình boot nguồn. Dữ liệu Level1 Fast Start trên giá treo có, nhưng S14.5 **chưa có CubeIDE Build/Flash A/B/hardware PASS được chứng minh ở SHA hiện hành**; trễ RIGHT đến SOFT khoảng 0,5s và quãng trôi SOFT còn cần kiểm chứng.
- **Công việc bàn giao ngữ cảnh:** chuyển sang Git commit/docs làm nguồn chính, GitHub Actions verify mỗi push; chỉ workflow_dispatch `publish_release=true` sau verify PASS mới tạo ZIP/Release. Đặc tả nguyên văn 386 dòng/17 mục phải giữ, không xóa release/tag lịch sử. Chính commit thay đổi chính sách **không chỉnh bất kỳ firmware hoặc thông số an toàn nào**.
- **Nguồn lịch sử:** bảng cũ ngày 2026-10-17 bên dưới giữ nguyên ý nghĩa snapshot. Cập nhật M7/M8 theo các mục mới cuối tài liệu và `CONTEXT_HANDOFF.md` mục 1; không suy bảng cũ là trạng thái mới nhất. Sau push phải xem Actions **đúng HEAD**, không tự coi code CI mới PASS khi chưa kiểm tra.
- **Bước tiếp theo:** CI verify không Release và phép đọc lại HEAD trực tiếp; sau đó quay về thử A/B S14.5 Level1 trên gá treo với bảo vệ độc lập, đánh giá RIGHT catch-up, current/coast/NC/STOP trước mọi thử dưới tải.

---

## LỊCH SỬ: snapshot roadmap ngày 2026-10-17 (giữ để đối chiếu, không phải trạng thái hiện hành)

**Cập nhật:** 2026-10-17  
**Firmware đang phát triển:** `feature/m7-s02-limit-run-10pct`; M7-S01 PASS theo xác nhận thực tế của người dùng; M7-S02 chờ nghiệm thu trên giá treo  
**Quy tắc nghiệm thu:** Chỉ đánh dấu PASS trong điều kiện đã kiểm chứng. PASS trên giá treo **không** có nghĩa đã PASS trên mặt đất có tải.

## Quyết định triển khai (2026-10-17)

- Người dùng xác nhận **cả 4 bánh treo lên** trong các bài điều khiển tốc độ và thử logger vừa qua.
- **Tạm PASS phần chạy bánh trên giá treo**, giữ nguyên bộ điều khiển hiện tại trừ khi tích hợp phát sinh lỗi có bằng chứng.
- Chuyển sang **đánh lái**, bắt đầu bằng **đọc chính xác tín hiệu 4 công tắc hành trình** khi chưa cho motor đánh lái chạy.
- Hai hệ thống chạy bánh và đánh lái phải **cùng hoàn thành trên giá treo**, kiểm tra tích hợp, **sau đó mới cùng nghiệm thu trên mặt đất có tải**.
- Nút RESET khởi động lại chương trình nhưng không chủ ý xóa log đã hoàn thành. **Chỉ giữ USER đủ 3 giây**, trong điều kiện an toàn được firmware kiểm tra, mới xóa log đã hoàn thành.

## Trạng thái các milestone

| Mốc | Phạm vi | Tình trạng | Bằng chứng/giới hạn |
|---|---|---|---|
| M0 | NUCLEO-F767ZI, nguồn E5V, cấu hình peripheral, motor/encoder, kiến trúc firmware | Nền tảng đã triển khai | JP3 1–2 (E5V), JP1 tháo; cần giữ E5V liên tục khi lấy log |
| M1 | VC-02 UART/parser sự kiện giọng nói | Có trong firmware | Chưa tái nghiệm thu toàn hệ thống ở đợt M6 |
| M2 | Voice command builder (movement, turn, angle, time) | Có trong firmware | Chưa nghiệm thu điều khiển đánh lái thực |
| M3 | Arbitration STOP > PS2 > Voice > Idle | Có trong firmware | Chưa nghiệm thu tích hợp chạy + lái dưới tải |
| M4/M4' | Đường lệnh chạy bánh từ PS2/Voice, chạy open-loop/ramp | Đã triển khai | Là nền chuyển sang closed-loop M6 |
| M6-S01 | Baseline điều khiển tốc độ bánh | Lưu baseline | `baseline/m6-s01-speed-v1` tại `8721bde3` |
| M6-S02 | FIXED S-curve 1 s, PI + FF, dấu chiều động cơ và encoder, ±40 RPM | **PASS trên giá treo** | Bài 4 bánh × 4 plateau đạt 16/16 sai số trung bình trong ±0,5 RPM; log tiến/lùi tiếp theo 8/8 đoạn plateau đạt |
| M6-S03a | Giữ RAM log qua RESET / cắm lại USB, CRC, giữ USER 3 s để xóa | **PASS chức năng trên giá treo** | Đã xuất CSV sau reset/rút-cắm USB; bài thử 1.128 mẫu và bài có điều khiển 1.714 mẫu không thấy thiếu dòng/cột |
| M6-S03b | Tốc độ bánh **trên mặt đất có tải** | **CHƯA LÀM** | Không được gọi M6-S03 loaded PASS vì cả 4 bánh vẫn đang treo |
| M7-S01 | Nhận/kiểm tra 4 công tắc hành trình lái | **PASS — trên bo, thử bằng tay** | Người dùng xác nhận ngày 2026-10-17: cả 4 công tắc chuyển trạng thái đúng và ổn định; chưa thử cắt PWM motor |
| M7-S02 | Chặn motor lái ở giới hạn, cho phép thoát khỏi giới hạn, motor PWM thấp | **ĐÃ CODE RUN-UNTIL-LIMIT 10%, CHỜ TEST TRÊN BO** | Giai đoạn 1: PWM 100/999, cắt PWM ngay khi LIMIT mở hoặc tự dừng sau 5 s dự phòng; chưa cho phép thoát limit khi chưa xác định chiều DIR thực tế |
| M7-S03 | Phản hồi encoder/AS5600 hai bên, hiệu chuẩn tâm và biên lái | Chưa nghiệm thu | Có mã debug và khởi tạo, chưa có bằng chứng đủ điều kiện đóng vòng |
| M7-S04 | Điều khiển vị trí đánh lái trái/phải, dừng đúng góc, lỗi an toàn | Chưa làm | Test trên giá treo |
| M7-S05 | Tích hợp **chạy bánh + đánh lái** trên giá treo | Chưa làm | Điều kiện kết thúc giai đoạn giá treo |
| M8 | Thử **cả chạy bánh + đánh lái** trên mặt đất, chịu tải thực tế | Chưa làm | Chỉ vào sau khi M7-S05 PASS |

**Chưa đánh dấu nghiệm thu:** Điều khiển bắt bóng/hoạt động toàn xe và chuỗi lệnh giọng nói phối hợp với đánh lái thực.

## Những điều đã xác nhận ở M6

1. Chiều motor + dấu encoder bốn bánh đã chuẩn hóa để RPM dương là tiến, RPM âm là lùi.
2. PI + feedforward bật mặc định; FIXED S-curve 1 giây; đảo chiều +40 tới −40 RPM được thử khi bánh treo.
3. Bài M6-S02 trước đó đạt 16/16 đoạn tốc độ trung bình với sai lệch trong ±0,5 RPM. Bài CSV sau sửa logger (1.714 mẫu, 42,825 s) có chuỗi đứng yên → tiến → lùi → dừng, 8/8 đoạn ổn định được đánh giá đạt trong điều kiện treo bánh.
4. M6-S03 giữ 6.000 mẫu trong RAM `.noinit`, đánh dấu log hoàn tất kèm CRC, khôi phục khi SRAM còn nguồn qua reset. Dữ liệu **không** được bảo đảm sau mất nguồn/brownout/nạp flash khiến RAM bị ghi đè.
5. USER ngắn: start → stop → dump CSV; USER giữ ≥3 giây: xóa khi xe đứng yên, log xong và không dump; RESET: phục hồi log hợp lệ. Đã thử trên board, người dùng xác nhận chức năng đạt.
6. CSV đã sửa lỗi metadata vượt bộ đệm UART (tăng line buffer lên 512 và chặn length vượt). File thử cuối hợp lệ. Metadata cấu hình log đặt 20 ms nhưng thời gian các mẫu thực tế trong CSV khoảng 25 ms; khi phân tích dùng timestamp thực tế.

**Mốc firmware:** `feature/m6-s02-fixed-scurve` ~ `fbaa452e` (không thay đổi); `feature/m6-s03-log-retention` firmware commit `4697e11f`. Không sửa baseline A/B.

## M7-S01 — PASS đọc 4 công tắc; M7-S02 là mốc tiếp theo

### Bản đồ tín hiệu hiện có trong source

| Tín hiệu | GPIO | IRQ |
|---|---|---|
| `LIMIT_R_MAX` | PF5 | EXTI9_5 |
| `LIMIT_R_MIN` | PF8 | EXTI9_5 |
| `LIMIT_L_MIN` | PD10 | EXTI15_10 |
| `LIMIT_L_MAX` | PD11 | EXTI15_10 |

Source `Core/Src/main.c` giữ `GPIO_MODE_IT_RISING` + `GPIO_PULLUP`, đúng theo sơ đồ đã chọn **NC -> GPIO, COM -> GND** (tiếp điểm NC đóng = LOW; nhấn công tắc/mất dây NC = HIGH). Nhánh M7-S01 bổ sung callback đếm cạnh RISING và hàm đọc 4 chân tại main loop với chống dội 40 ms. **Người dùng đã xác nhận trên bo cả 4 công tắc đọc đúng và ổn định theo bài test thao tác tay**. Chưa có xác nhận giới hạn đã chặn PWM motor thực tế. Không thay đổi PWM motor lái hay thuật toán bánh.

### Mục tiêu M7-S01 (chưa cấp PWM cho motor đánh lái)

- Đọc trực tiếp từng mức GPIO ở trạng thái công tắc **nhả/ấn** (độc lập cho 4 chân).
- Ghi biến Live Expressions: mức logic, trạng thái active, đếm cạnh/chuyển trạng thái, phát hiện dội nút nếu có.
- Xác minh đúng công tắc ↔ GPIO; xác định cực tính bằng bằng chứng trên bo, không đoán NO/NC.
- Nhận đủ 4 công tắc khi thao tác bằng tay; không làm ảnh hưởng logger hoặc điều khiển bánh.
- **Debug trong Live Expressions:** `debug_limit_r_max`, `debug_limit_r_min`, `debug_limit_l_min`, `debug_limit_l_max` (mở rộng struct để xem `.raw`, `.active`, `.activate_count`, `.release_count`, `.exti_rise_count`); `debug_limit_raw_mask` và `debug_limit_active_mask` (bit0 R_MAX, bit1 R_MIN, bit2 L_MIN, bit3 L_MAX), `debug_limit_same_side_both_active` (bit0 phải, bit1 trái).
- **Test lần đầu không chạy motor:** khi 4 công tắc NC nhả, chờ ≥0,1 s, cả 4 `raw/active=0` và hai mask =0. Bấm giữ từng công tắc ≥0,2 s: chỉ công tắc đó lên `raw=1,active=1`, `activate_count` tăng 1, `exti_rise_count` tăng ít nhất 1 (có thể >1 do dội). Nhả ≥0,2 s: trở về `0`, `release_count` tăng 1. Lặp từng công tắc đúng một lần.
- Nếu chân HIGH liên tục khi chưa nhấn: có thể đang đứt dây/lắp sai tiếp điểm/công tắc đang bị chạm, không tự kết luận module hỏng. Hai biên cùng phía HIGH đồng thời làm `debug_limit_same_side_both_active` khác 0, cần kiểm tra dây trước khi cấp PWM.
- **M7-S01 đã PASS** (nhận 4 công tắc khi nhấn/nhả bằng tay); chưa cấp PWM. M7-S02 tiếp tục thiết lập an toàn về chiều motor và chặn tại giới hạn trước khi chạy cơ cấu.

### Nền đánh lái đã có trong firmware nhưng chưa nghiệm thu

- Hai motor đánh lái có PWM và DIR; `Turn_Motors_Stop()` được gọi khi emergency stop.
- Encoder bên LEFT: TIM4 (PD12/PD13); bên RIGHT: LPTIM1 (PG12/PE1); có biến debug mức A/B và CNT.
- AS5600 LEFT: I2C2 (PB10/PB11), RIGHT: I2C1 (PB8/PB9), khởi tạo để debug/hiệu chuẩn tay; `debug_as5600_poll_enable` mặc định 0 để tránh trì hoãn vòng PI bánh.
- **Không suy ra** encoder/AS5600/điều khiển góc đã PASS chỉ từ việc đã có mã khởi tạo.

## Cửa nghiệm thu song song

**Gate A — giá treo:** chạy bánh PASS (tạm đạt) + đánh lái PASS (chưa) + thử phối hợp không va giới hạn (chưa) → mới đóng Gate A.

**Gate B — mặt đất có tải:** trên cơ sở Gate A đã đóng, đo lại startup, sai số tốc độ, PWM và đáp ứng góc trong khi chạy + lái; kiểm chứng dừng an toàn, giới hạn hành trình, thay đổi hướng có tải. Gate B hiện **CHƯA LÀM**.

## Nguyên tắc làm việc

- Mỗi test có tiêu chí PASS/FAIL và file log/bằng chứng cụ thể.
- Không sửa lại PI/FF/S-curve đã tạm PASS trên giá treo nếu không có chứng cứ lỗi do tích hợp hoặc dưới tải.
- Không ép motor lái chạy tới chặn cơ khí trước khi xác nhận từng công tắc.
- Không xóa log trước khi xuất và kiểm tra CSV; thao tác xóa chủ động là giữ USER 3 giây.
- Giữ nhánh baseline, tránh tự ghi đè những mốc đã nghiệm thu.

## Biên bản cập nhật sau bài thử M7-S01 (2026-10-17)

- Bài test do người dùng thao tác trực tiếp trên bo với cả 4 công tắc NC–COM nối GND: **cả bốn đều đúng và ổn định**. Mốc **M7-S01 PASS** chỉ trong phạm vi đọc tín hiệu GPIO/Live Expressions.
- Không có bằng chứng mới về hoạt động motor đánh lái hoặc hiệu chuẩn góc; không suy rộng PASS sang M7-S02, M7-S03, M7-S04, hoặc Gate A.
- Tiếp theo M7-S02: xác nhận đường PWM/DIR, kiểm tra ngắt giới hạn, xác định ánh xạ chiều thực tế của motor trái/phải đến MIN/MAX; thử xung PWM thấp, giới hạn thời gian, dừng an toàn, và chỉ thử từng motor trên giá treo khi đủ điều kiện bảo vệ.

## M7-S02 — Bài thử nhận dạng chiều motor đánh lái PWM 10% (CHƯA PASS)

**Phiên bản:** `feature/m7-s02-steering-pulse-10pct`. Đây mới là firmware và hướng dẫn, chưa có log/quan sát chạy motor từ người dùng.

**Đấu nối hiện có:** LEFT PWM PB15/TIM12_CH2, DIR PD14; RIGHT PWM PF9/TIM14_CH1, DIR PF10. Các kênh được start ở duty 0 khi boot; không tự chạy.

**Cố định cho giai đoạn 1:** PWM 100 / (999 + 1) = 10%; xung 200 ms qua phần mềm. Một lệnh cần arm riêng, không chỉnh được duty/time từ Live Expressions. Phải giữ **xe treo chắc và cơ cấu lái cách xa hai đầu hành trình**. Không dừng debugger/breakpoint trong lúc motor đang chạy: nếu CPU halt, bộ hẹn giờ phần mềm có thể không kịp tắt PWM. Chuẩn bị cắt nguồn motor bằng tay khi cần.

### Live Expressions

- `steer_test_arm` (mặc định 0) → đặt 1 để cho phép đúng **một** xung.
- `steer_test_request` → đặt 1 (LEFT, DIR=0), 2 (LEFT, DIR=1), 3 (RIGHT, DIR=0), 4 (RIGHT, DIR=1). **DIR điện 0/1 chưa đồng nghĩa đi về MIN/MAX.**
- `steer_test_running`, `steer_test_pwm_applied`, `steer_test_elapsed_ms`, `steer_test_encoder_delta`, `steer_test_last_command`, `steer_test_trip_mask`, `steer_test_result`, `steer_test_run_count`, `steer_test_rejected_count`, `steer_test_limit_stop_count`.
- `steer_test_result`: 0 chưa chạy, 1 đang chạy, 2 xung kết thúc bình thường, 3 từ chối do chưa arm/không an toàn, 4 LIMIT ngắt, 5 bị hủy, 6 mã lệnh không hợp lệ.

### Điều kiện và tiêu chí giai đoạn 1

- **Trước thử:** Bốn limit NC đóng (`debug_limit_raw_mask=0` và `debug_limit_active_mask=0`), cơ cấu cách xa cả hai đầu giới hạn, bánh xe và giọng nói/PS2 đứng yên, không đang ghi/xuất CSV; `debug_as5600_poll_enable=0`; kiểm tra nguồn và dây driver.
- Chỉ thử **LEFT DIR=0** đầu tiên: đặt `steer_test_arm=1` rồi `steer_test_request=1`. Để chương trình chạy tự do; không nhấn Pause. Motor không được tự chạy trước lệnh. Sau một xung, xem `steer_test_result` và `steer_test_encoder_delta`; đồng thời quan sát cơ cấu tiến về công tắc nào, hay không chuyển động.
- Sau khi xác nhận kết quả xung 1 mới chuyển DIR=1 hoặc motor phải. Không tự tăng PWM, kéo dài xung, hoặc lặp khi chưa rõ tình trạng.
- Trong mỗi xung: **bất cứ LIMIT nào mở (raw lên HIGH) thì EXTI lập tức đặt PWM hai kênh lái về 0**, khóa xung đó và đặt `steer_test_result=4`. Nếu limit mở sẵn, firmware **từ chối mọi xung**, kể cả xung có thể thoát giới hạn.
- Nếu STOP/PS2/Voice/bánh chạy/đang logger thì xung bị từ chối hoặc hủy. Reset xóa trạng thái xung, **không chủ ý xóa log hoàn tất**.
- **Phần chưa triển khai:** ánh xạ chiều DIR0/1 ↔ MIN/MAX, cho phép thoát khỏi limit một cách có kiểm soát; kiểm thử thời gian đáp ứng motor khi bị kẹt. Chỉ làm khi có bằng chứng vật lý từ xung đầu.


## M7-S02 — Bản sửa 2026-10-20: chạy PWM 10% cho tới LIMIT hoặc timeout

**Nhánh mới:** `feature/m7-s02-limit-run-10pct` (độc lập với nhánh xung 200 ms). Đã code, **chưa xác minh build trên máy người dùng hoặc thử motor trên phần cứng**.

Quan sát Live Expressions bản cũ của người dùng: `steer_test_last_command=1` (LEFT DIR=0); `steer_test_result=2` (đã hết xung 200 ms), `steer_test_encoder_delta=0`, `steer_test_running=0` và `steer_test_pwm_applied=0`. Không thể kết luận chắc motor đã quay từ log này.

**Mặc định an toàn:** không tự chạy khi nạp/khởi động/reset; cần `steer_test_arm=1` rồi `steer_test_request=1`. Giữ duty 100/1000=10%, chỉ chạy motor LEFT/DIR0 cho lần đầu và xem hướng cơ khí. Có thể dùng request 2/3/4 ở các bước riêng sau khi đánh giá kết quả lần đầu; không phải PS2.

- Dừng sớm nếu BẤT CỨ limit NC nào mở: ISR EXTI RISING thực thi `Steering_TestFinish(4)`, làm cả hai PWM lái về zero; `steer_test_trip_mask` nêu chân tác động (1 R_MAX, 2 R_MIN, 4 L_MIN, 8 L_MAX).
- Thời gian tối đa **5.000 ms**: `steer_test_result=2` = **timeout (chưa chạm công tắc)**; khác `4` = **đã phát hiện limit**.
- `steer_test_abort=1` yêu cầu hủy bằng main loop (`result=5`). STOP/PS2/Voice/xe chạy có thể hủy qua kiểm tra trạng thái; trước khi test phải để xe ở IDLE, không ghi/xuất logger, tất cả limit LOW.
- Dữ liệu encoder `steer_test_encoder_delta` được cập nhật trong khi đang chạy và khi kết thúc, giúp biết encoder có ghi nhận count hay không; =0 KHÔNG khẳng định chắc chắn motor không quay.
- **PWM về 0 không tương đương ngắt nguồn cấp driver.** Muốn ngắt nguồn vật lý phải xác nhận chân EN hoặc mạch ngắt nguồn/driver cụ thể; không tự kết nối trực tiếp GPIO STM32 với đường điện motor.
- Không dùng Pause/breakpoint trong lúc chạy; CPU halt có thể khiến bộ đếm 5 giây bằng HAL_GetTick ngừng cập nhật trong khi PWM vẫn tồn tại. Cần có phương án ngắt nguồn motor vật lý, quan sát cơ khí, và đảm bảo công tắc được tác động **trước chặn cơ khí**.
- Thử an toàn theo hai bước: **(1)** nếu thuận tiện ngắt riêng nguồn cấp động lực driver, giữ STM32 chạy; kích hoạt test và thao tác công tắc L_MIN/L_MAX bằng tay để xem `result=4` và `pwm_applied=0`. **(2)** Chỉ sau khi xác nhận đường dừng và khoảng cách cơ khí mới cho motor chạy thật; mỗi lần phải arm lại, dừng nếu âm thanh/độ nóng/chuyển động bất thường.
- Đường ngắt qua firmware/EXTI không thay thế cầu dao bảo vệ quá dòng, phần ngắt cứng hoặc E-stop phần cứng cho xe vận hành thực tế.


## M7-S02 — Xác nhận thực tế motor phải (2026-10-20)

- Người dùng quan sát motor đánh lái RIGHT chuyển động **về phía R_MIN** sau lệnh `steer_test_request=3` (RIGHT, DIR=0 ở PF10), PWM 10%.
- Live Expressions sau dừng: `steer_test_last_command=3`, `steer_test_result=4` (limit stop), `debug_limit_raw_mask=2`, `debug_limit_active_mask=2` (R_MIN/PF8), `steer_test_encoder_delta=-1224`, `steer_test_pwm_applied=0`, `steer_test_running=0`. Kết hợp quan sát thực tế, xác nhận **RIGHT DIR=0 → R_MIN**, encoder phải có đếm và phần mềm đã dừng PWM theo tín hiệu giới hạn.
- Chưa xác nhận **RIGHT DIR=1 → R_MAX**, chưa đo độc lập tốc độ cắt PWM/nguồn cấp của driver và chưa nghiệm thu cơ cấu trái. Không đánh dấu M7-S02 PASS toàn bộ.
- RIGHT đang ở R_MIN (mask=2): firmware giai đoạn này **không cho chạy bất kỳ motor nào nếu có LIMIT active**, nên không yêu cầu thử đảo chiều bằng debug khi limit chưa nhả; phải có quy trình thoát giới hạn an toàn sau khi xác nhận hướng vật lý.
- Motor LEFT DIR=0 trước đó có lệnh PWM nhưng encoder delta=0 và motor không thấy quay. Driver LEFT CCS_SHB12 vẫn cần kiểm tra chế độ PWM/DIR (RUN nháy 2), trạng thái ERR/iOVER, dây PB15→IN1, PD14→IN2, GND chung và nguồn motor; không kết luận driver hỏng khi chưa kiểm tra.


## M7-S02 — Chẩn đoán mã hủy 5 (2026-10-20)

- Sau một lần thử LEFT DIR=0, người dùng quan sát `steer_test_result=5` và `steer_test_encoder_delta=0` với tất cả các cờ `control_mode=IDLE`, `ps2_manual_active=0`, `voice_execution_active=0`, `wheel_ff_test_active=0`, `wheel_log_active=0`, `steer_test_abort=0`, và limit mask=0 **tại thời điểm chụp ảnh**. Các giá trị hiện tại không chứng minh nguyên nhân hủy đã biến mất trước đó.
- Bổ sung hai biến Live Expressions trong `Core/Src/main.c`, lưu tại thời điểm hủy:
  - `steer_test_abort_cause`: 0 = chưa từng bị hủy trong lượt hiện tại; 1 = có request thứ hai trong khi đang chạy; 2 = cờ `steer_test_abort` được đặt; 3 = mất điều kiện an toàn khi đang chạy.
  - `steer_test_abort_reason_mask`: nếu cause=3, mỗi bit là điều kiện đang vi phạm: b0 control_mode!=IDLE, b1 stop latch, b2 PS2 manual, b3 PS2 cancel-hold, b4 voice executing, b5 voice ready, b6 wheel target/current PWM, b7 wheel PWM outputs, b8 wheel_pid_target_rpm, b9 wheel FF test, b10 wheel logger active, b11 CSV dump/request, b12 AS5600 polling enabled, b13 bất kỳ wheel RPM>2. Mask có thể chứa nhiều bit. Ví dụ 4 nghĩa b2, 256 nghĩa b8.
- Hai biến giữ nguyên kết quả sau dừng và được xóa khi **một lệnh mới thực sự được chấp nhận**. Các thay đổi chỉ ghi thêm debug; **không** sửa PWM 100/1000, thời hạn 5 s, hướng motor hay điều kiện bảo vệ giới hạn.
- Chưa build/đo trên phần cứng phiên bản bổ sung debug mới. Khi thử lại phải giữ cơ cấu cách xa chặn, có công tắc giới hạn tốt và dự phòng nguồn motor; ưu tiên chưa chạy motor khi chưa xác định an toàn trên bo.


## M7-S02 — Phát hiện đấu nối/hàn dây phần cứng (2026-10-20)

- Người dùng báo cáo trong lần chẩn đoán đã từng dùng ngõ ra cầu H trái để cấp cho bánh LU và thấy bánh quay khi tháo encoder LU. Đây là **quan sát của người dùng**, chưa phải phép đo xác nhận nguyên nhân firmware, cũng không chứng minh vòng điều khiển LU hoạt động khi encoder bị tháo.
- Người dùng phát hiện **mối hàn dây vào motor đánh lái trái tiếp xúc không tốt**; hiện được xem là **nguyên nhân nghi ngờ chính cho hiện tượng đánh lái trái không chuyển động**. Chưa xác nhận sau khi hàn lại bằng bài thử thực tế.
- Quyết định: ưu tiên sửa và kiểm tra thông mạch mối hàn khi đã ngắt nguồn, phục hồi encoder LU, bảo đảm mỗi đầu ra cầu H nối đúng motor được chỉ định; chưa sửa firmware hoặc tăng PWM thử.
- Sau khi sửa, thử đánh lái trái với PWM 10%, DIR=0, vị trí giữa hành trình, giới hạn NC hoạt động, có đường ngắt nguồn công suất thủ công; nghiệm thu theo chuyển động/encoder/limit. M7-S02 chưa PASS toàn bộ.


## M7-S02 — Bài thử tăng PWM ngắn cho motor đánh lái trái (2026-10-20)

**Nhánh chẩn đoán tách biệt:** `feature/m7-s02-left-startup-20pct`. Không chỉnh nhánh 10% trước đó và không thay đổi firmware bánh xe.

**Dữ kiện mới do người dùng quan sát:** kết nối motor đánh lái trái với CCS_SHB12, chạy lệnh `steer_test_arm=1` rồi `steer_test_request=1` ở PWM 10%, nghe tiếng rít/chói tai, không thấy quay; sau 5 giây tiếng kết thúc. Có thể do motor thiếu mô-men khởi động, stall cơ khí, tiếp xúc dây/mối hàn kém, hoặc giới hạn dòng/bảo vệ driver; **chưa phân biệt được nguyên nhân**.

**Cấu hình thử có giới hạn an toàn:**
- `STEER_TEST_PWM_DUTY=200` trên ARR=999: đúng 20% duty.
- `STEER_TEST_MAX_RUN_MS=500`: một lệnh dài tối đa 500 ms. **Không giữ PWM 20% liên tục 5 giây khi chưa xác định tiếng rít.**
- Chỉ cho phép `steer_test_request=1` (LEFT DIR0); `request=2/3/4` bị từ chối với `result=6`. Phải đặt `steer_test_arm=1` cho mỗi lần thử mới; tự reset arm khi chấp nhận yêu cầu. Không tự chạy sau khởi động.
- Bốn công tắc NC đều phải LOW trước khi bắt đầu; RISING EXTI bất kỳ lập tức đặt PWM lái về 0. STOP/PS2/Voice/xe chạy/logger vẫn ngăn hoặc hủy thử.
- `steer_test_result=2` = hết 500ms (không chứng minh motor đã quay); `4` = chạm limit; `5` = hủy; xem `steer_test_abort_cause` và `steer_test_abort_reason_mask` nếu có lỗi.
- Đặt cơ cấu gần giữa hành trình, đảm bảo mối hàn đã xử lý và tay tránh xa cơ khí. Chuẩn bị ngắt nguồn động lực motor độc lập. Không Pause/breakpoint CPU trong lúc PWM đang phát (HAL_GetTick sẽ bị dừng). Nếu tiếng rít lớn, đứng yên, nóng, iOVER hay ERR sáng, ngừng thử và kiểm tra phần cứng/dòng.
- Sau test đọc `steer_test_result`, `steer_test_elapsed_ms`, `steer_test_encoder_delta`; quan sát có chuyển động về L_MIN/L_MAX và trạng thái ERR/iOVER trên CCS_SHB12.
- **Chưa build/kiểm thử phiên bản 20% này trên máy hay bo của người dùng**; chưa được PASS.


## M7-S02 — Thử LEFT DIR0 PWM 20% trong 1 giây (2026-10-20)

- Người dùng đã hàn lại cực motor lái trái và thử phiên bản **PWM 20%, 500 ms** trên giá treo; quan sát motor **có quay nhẹ / nhích một đoạn**, nhưng chưa xác định liệu chuyển động nhỏ do thiếu mô-men hay thời gian ngắn. `steer_test_result=2`, `steer_test_elapsed_ms=500`, `steer_test_encoder_delta=0`, hai limit mask=0.
- Theo yêu cầu người dùng, tăng **chỉ** thời gian tối đa thành `STEER_TEST_MAX_RUN_MS=1000U`, tương đương **1.000 ms (1 giây)**. Giữ `STEER_TEST_PWM_DUTY=200U` (**20%**), **chỉ cho phép LEFT DIR0** (`steer_test_request=1`) và giữ nguyên ngắt limit EXTI, kiểm tra an toàn, cấp quyền `arm` trước mỗi lệnh.
- Đây là thử nghiệm **chưa chạy trên bo**. `steer_test_result=2` trong bản này là đã đủ 1 giây, không chứng minh motor quay liên tục. Nếu tiếng rít bất thường, motor giật/kẹt hoặc driver báo lỗi, ngừng thử; không tăng PWM/thời gian tiếp khi chưa phân biệt nguyên nhân. CPU dừng ở breakpoint sẽ làm mất đảm bảo giới hạn thời gian phần mềm.
- **M7-S02 chưa PASS:** cần quan sát chuyển động trơn tru, hướng tiến về L_MIN/L_MAX, encoder trái và phản ứng chạm limit.


## M7-S02 — Quan sát motor trái quay về phía LU ở 20%/1s

- Người dùng xác nhận sau khi hàn lại dây, chạy lệnh LEFT DIR0 (`steer_test_arm=1`, `steer_test_request=1`) trên nhánh `feature/m7-s02-left-startup-20pct`, PWM 20% tối đa 1 giây, **motor đánh lái trái đã quay thực tế**.
- Quan sát cơ khí: cơ cấu đang dịch chuyển **về phía LU (Left Up)**; đây là mô tả hướng quan sát, **chưa đồng nhất với tên công tắc L_MIN hoặc L_MAX** vì chưa có xác nhận vị trí tương ứng.
- Chuyển động chưa tới công tắc giới hạn trong thời gian thử; **chưa nghiệm thu khả năng dừng tại L_MIN/L_MAX cho motor trái**. Chưa có giá trị encoder delta và kết quả `steer_test_result` của riêng lượt thử này.
- Chưa xác định chắc nguyên nhân tốc độ chậm/quãng đường ngắn: duty, gia tốc mềm của CCS_SHB12, tải cơ khí hoặc thời gian thử; không tự tăng PWM/thời gian khi chưa làm rõ tình trạng tiếng rít/stall bất thường được báo trước đó.
- Trạng thái M7-S02: RIGHT DIR0→R_MIN đã quan sát dừng; LEFT DIR0 hiện **có chuyển động** nhưng chưa map MIN/MAX, chưa kiểm chứng dừng tại limit. **Chưa PASS toàn bộ**.


## M7-S02 — Thử PWM 30% LEFT 500 ms / khôi phục RIGHT 10% (2026-10-20)

- Theo quan sát thực tế của người dùng, LEFT ở 20%/1 s đã quay được về phía bánh LU nhưng còn **tiếng rít**, chưa tới công tắc hành trình; chưa biết là cơ cấu tải lớn, điều kiện gia tốc của CCS_SHB12, hoặc motor/driver đang stall hay giới hạn dòng.
- **Theo yêu cầu người dùng**, tạo nhánh riêng `feature/m7-s02-left30-right10-diagnostic` để tăng duty LEFT DIR0 **30%**, chỉ trong **500 ms** nhằm hạn chế rủi ro khi tiếng rít vẫn chưa giải thích được. Không suy ra duty cao hơn chắc giải quyết tiếng rít, không tăng thêm nếu vẫn có tiếng rít/driver quá dòng.
- Khôi phục lệnh `steer_test_request=3` RIGHT DIR0 với **10%**, giới hạn phần mềm **5000 ms** như bài thử đã đạt; chú ý RIGHT DIR0 đã được xác nhận chạy về R_MIN. **Không thử RIGHT DIR0 nếu R_MIN còn HIGH hoặc cơ cấu sát R_MIN**.
- Chỉ chấp nhận `steer_test_request=1` (LEFT DIR0) hoặc `3` (RIGHT DIR0), phải dùng `steer_test_arm=1` cho từng lần riêng, chỉ chạy một motor mỗi lúc; lệnh 2/4 bị từ chối (`steer_test_result=6`).
- Tất cả công tắc hành trình NC phải nhả (bốn bit = 0) trước khi chạy; bất kỳ RISING EXTI limit nào cũng cắt PWM cả hai motor và đặt `steer_test_result=4`. STOP/PS2/Voice/xe chạy/logger chặn hoặc hủy lệnh như trước.
- PWM 30% không đồng nghĩa dòng/mô-men đã kiểm soát, và tiếng rít khi motor không quay có thể đi kèm dòng lớn. Không thử đi thử lại liên tục. Cần chuẩn bị ngắt nguồn động lực riêng và không ngừng CPU ở breakpoint khi PWM đang chạy.
- Xem sau lượt LEFT: có chuyển động thật không, tốc độ tăng ra sao, tiếng rít tăng/giảm, `steer_test_result`, `steer_test_elapsed_ms`, `steer_test_encoder_delta`, trạng thái đèn ERR/iOVER của CCS_SHB12.
- **Trạng thái:** Firmware cập nhật trên GitHub; **chưa có kết quả build CubeIDE và thử nghiệm bo cho phiên bản 30%**; M7-S02 vẫn CHƯA PASS toàn bộ.


## M7-S02 — Thử chạm hành trình motor trái 20% tối đa 5 giây (2026-10-20)

- Người dùng báo cáo **LEFT DIR0 ở 30% chạy hơi nhanh**, mong muốn giữ **15% hoặc 20%** nhưng tăng thời gian giống bài RIGHT để quan sát **dừng ở công tắc hành trình**; chọn **20%** vì đã quan sát có chuyển động ở mức này.
- Nhánh thử riêng: `feature/m7-s02-left20-limit-5s`. Đặt `STEER_TEST_LEFT_PWM_DUTY=200U` (20%, ARR 999), `STEER_TEST_LEFT_MAX_RUN_MS=5000U` (5 giây tối đa), `steer_test_request=1` là LEFT DIR0. `steer_test_request=3` vẫn là RIGHT DIR0 10% tối đa 5 giây. Các lệnh 2/4 vẫn bị khóa.
- Nếu LEFT chạm bất kỳ công tắc NC nào trước 5 giây, EXTI dừng PWM và kết quả mong đợi `steer_test_result=4`, `steer_test_trip_mask=4` (L_MIN) hoặc `8` (L_MAX) nếu switch tương ứng; nếu `result=2` nghĩa là **hết 5 giây nhưng chưa có limit trip**. Tiến về phía LU là mô tả hướng quan sát, chưa có bằng chứng nó tương ứng L_MIN hay L_MAX.
- Chỉ thử khi bốn bit `debug_limit_raw_mask` và `debug_limit_active_mask` đều 0; nếu R_MIN phía phải vẫn đang tác động, firmware sẽ không cho LEFT chạy. Bắt đầu khi không sát đầu hành trình và có phương án ngắt nguồn động lực độc lập.
- Cơ cấu còn có tiếng rít ở 20% theo báo cáo trước; không coi thời gian dài hơn là phương án chữa tiếng rít. Nếu rít lớn, kẹt, động cơ nóng hoặc driver ERR/iOVER, **ngắt nguồn và không chờ đủ 5 giây**. Không pause/debug-halt MCU trong khi motor chạy vì phần mềm timeout dựa trên `HAL_GetTick`.
- **Chưa build và chưa xác minh trên bo**; chỉ khi quan sát limit thực sự tác động, PWM=0, `result=4` và trip mask chính xác mới ghi PASS phần LEFT DIR0→limit. M7-S02 chưa PASS toàn bộ.


## M7-S02 — LEFT DIR0 chạm L_MIN và kế hoạch thu AS5600 bốn đầu hành trình (2026-10-21)

- Người dùng xác nhận **build thành công**, thử LEFT DIR0 PWM 20% tối đa 5 giây vận hành với tốc độ phù hợp. Ảnh Live Expressions sau thử: `steer_test_result=4`, `steer_test_elapsed_ms=4404`, `debug_limit_raw_mask=4`, `debug_limit_active_mask=4`, `steer_test_pwm_applied=0`, `steer_test_running=0`, `steer_test_last_command=1`, `steer_test_abort_cause=0`. Bit 2 (mask 4) là L_MIN/PD10: **LEFT DIR0→L_MIN, ngắt PWM khi limit tác động đã xác nhận**. Bằng chứng đã đủ PASS riêng cho chiều LEFT DIR0 và limit L_MIN; chưa có bằng chứng chiều LEFT DIR1→L_MAX và RIGHT DIR1→R_MAX.
- `steer_test_encoder_delta=0` tại cuối lượt chạy dù có quan sát motor di chuyển: **encoder quadrature trái TIM4 chưa được xác minh**, không đồng nghĩa AS5600 trả về 0. Ghi riêng để kiểm tra sau.
- Người dùng muốn đo AS5600 RAW (0..4095) ở L_MIN, L_MAX, R_MIN, R_MAX trước; giá trị CENTER sẽ do người dùng tự căn chỉnh cung cấp sau. Dung sai giữa dự kiến ±3 **chưa xác định đơn vị counts hay độ**; chưa dùng để điều khiển.
- Firmware hiện tại **đã có các biến/calibration capture**: đặt `debug_as5600_poll_enable=1` **khi motor đã dừng**; xem `debug_as5600_{left,right}_raw`, `_comm_ok`, `_magnet_detected`, `_magnet_too_weak`, `_magnet_too_strong`. `debug_as5600_cal_command`: 1=L_MIN, 3=L_MAX, 4=R_MIN, 6=R_MAX; 2/5 là LEFT/RIGHT CENTER (đợi người dùng), 7=xóa RAM capture (không dùng tùy tiện). Giá trị chốt vào `debug_as5600_left_min_raw`, `_left_max_raw`, `_right_min_raw`, `_right_max_raw`, có cờ `_valid`. Chỉ ghi nhận thành công nếu `debug_as5600_cal_last_result=1` và `_valid=1`.
- **An toàn:** bit12 trong `Steering_TestUnsafeMask` chặn/hủy thử motor khi `debug_as5600_poll_enable=1`; phải đặt polling về 0 trước bài chạy sau. Nếu bất kỳ limit đang HIGH, firmware từ chối **mọi** lệnh chạy, kể cả chuyển về đầu kia: **không ép motor thoát limit bằng cách bỏ bảo vệ**. Phải bổ sung quy trình thoát limit có xác nhận chiều hoặc đưa cơ cấu về giữa ở trạng thái ngắt nguồn, rồi mới đo các mốc còn lại.
- Hiện **chưa có số RAW tại bất kỳ đầu hành trình nào** do chưa có ảnh các biến AS5600; không bịa giá trị. Các giá trị capture lưu trong RAM và reset khi MCU khởi động lại, cần chép lại để dùng lâu dài.


## M7-S02 — L_MIN escape→L_MAX bằng LEFT DIR1 có bảo vệ

**Trạng thái:** đã thay đổi code trên nhánh riêng `feature/m7-s02-left-lmin-escape-to-lmax`, **chưa build/nạp hoặc kiểm thử trên phần cứng**.

- Tại L_MIN/PD10, người dùng gửi ảnh: `debug_limit_raw_mask=4`, `debug_limit_active_mask=4`, `steer_test_result=4`, `steer_test_elapsed_ms=4404`, PWM=0. AS5600 trái khi nghỉ: `debug_as5600_left_raw=2314`, `debug_as5600_left_min_raw=2314`, `debug_as5600_left_comm_ok=1`, magnet detected=1, ML=0, MH=0. Chưa nhìn thấy `debug_as5600_left_min_valid`, `debug_as5600_cal_last_result` trên ảnh; chưa xác nhận hai cờ đó.
- Đã biết LEFT DIR0→L_MIN. Để lấy L_MAX mà không vô hiệu hóa công tắc đang tác động, bổ sung yêu cầu `steer_test_request=2` (LEFT DIR1) theo **hai giai đoạn, không tự chuyển giai đoạn**:
  1. Khi **chỉ** L_MIN đang tác động (raw mask và active mask cùng bằng 4; các limit khác không tác động), với polling AS5600 **tắt**, motor trái chạy DIR1 PWM 20% trong **tối đa 1.000 ms**. Nếu L_MIN nhả (GPIO raw về 0), PWM ngắt ngay ở lần cập nhật kế tiếp, `steer_test_result=7`, `steer_test_left_dir1_verified=1` = **đã quan sát L_MIN nhả**, không phải đã tới L_MAX. Nếu không nhả trong 1s, `result=8` và `verified=0`: kiểm tra cơ cấu/chiều, **không yêu cầu chạy lại liên tục**.
  2. Sau khi đã quan sát cơ khí đúng chiều và cả raw/active mask đều về 0 (bao gồm debounce), **nạp lại arm=1 rồi request=2 lần thứ hai**. DIR1 PWM 20% chạy tới công tắc L_MAX (hoặc tối đa 5s); mong `result=4`, `steer_test_trip_mask=8`, `debug_limit_raw_mask=8`, PWM=0. Nếu result=2 là hết 5s chưa có limit.
- Tất cả công tắc có EXTI RISING: bất kỳ công tắc mới tác động trong mọi pha đều ngắt PWM. Giữ chống chạy chồng motor, chống PS2/Voice/STOP, wheel PWM, logger, và chỉ chạy sau explicit arm. Đường ngắt nguồn động lực độc lập vẫn cần vì PWM=0 không phải cắt cấp nguồn driver.
- **Bật AS5600 polling chỉ khi motor đã dừng** (`debug_as5600_poll_enable=1`), để đọc/chụp `debug_as5600_cal_command=3` tại L_MAX (`debug_as5600_left_max_raw`, `_max_valid`). Bật polling khi đang có motor command khiến safety từ chối/hủy test. Tắt polling trước khi chạy. Dữ liệu capture ở RAM, không tự lưu flash.
- RIGHT DIR0 vẫn 10%, tối đa 5 giây; LEFT DIR0 vẫn 20%, tối đa 5 giây; RIGHT DIR1 vẫn **khóa** (`request=4`).
- Đã kiểm tra logic tĩnh và cấu hình guards. **Chưa nghiệm thu chiều LEFT DIR1, giải phóng L_MIN và L_MAX trên bo**. Giá trị CENTER và dung sai ±3 vẫn chờ hiệu chuẩn thực tế.


## M7-S02 — Thu AS5600 RIGHT R_MIN/R_MAX với lệnh thoát limit

- **Người dùng đã gửi ảnh thực tế:** LEFT L_MIN `AS5600_LEFT_RAW = 2314`, `debug_limit_raw_mask=4`, `result=4`; LEFT L_MAX `AS5600_LEFT_RAW = 1429`, `debug_limit_raw_mask=8`, `result=4`, `steer_test_last_command=2`, `steer_test_elapsed_ms=962`, `debug_as5600_left_comm_ok=1`. Hai số này là giá trị quan sát lúc LIMIT tác động, **chưa xác nhận có được lưu đồng thời trong RAM**; sau flash/reset cần chụp lại nếu muốn RAM calibration.
- Người dùng muốn đo tiếp `RIGHT R_MIN` và `RIGHT R_MAX`. Ở ảnh cuối trước khi đo RIGHT, LEFT L_MAX đang active (mask 8), khiến lệnh RIGHT bị firmware cũ từ chối. Vì vậy nhánh `feature/m7-s02-right-limits-capture` đã bổ sung thoát LEFT L_MAX (DIR0) và thoát RIGHT R_MIN (DIR1) dạng hai bước có bảo vệ, không tự tăng tốc và không bỏ qua limit:
  - **L_MAX** mask 8, `steer_test_request=1` LEFT DIR0 20%, tối đa **1000ms**, lập tức dừng khi L_MAX nhả, `result=7` `steer_test_exit_released_mask=8`. Chỉ chấp nhận khi L_MAX là limit DUY NHẤT đang active (raw và debounced cùng =8).
  - Khi **tất cả limit raw/active mask=0**, `steer_test_request=3` RIGHT DIR0 10%, tối đa **5000ms**, dừng tại R_MIN (`result=4`, raw/active=2). Motor phải DIR0→R_MIN đã có bằng chứng trước đó; nếu đang ở R_MIN thì không phát lại lệnh3. Chụp RIGHT_MIN qua AS5600 `debug_as5600_cal_command=4` khi motor dừng/poll enabled.
  - **R_MIN** mask 2, `steer_test_request=4` RIGHT DIR1 10%, tối đa **1000ms** nhằm **xác nhận R_MIN thật sự nhả**. Lệnh chỉ cho phép khi duy nhất R_MIN raw/active=2. Khi nhả → `result=7`, `steer_test_exit_released_mask=2`, `steer_test_right_dir1_verified=1`; nếu không nhả trước 1s → `result=8`, không tự tiếp tục và cần kiểm tra chiều/vướng cơ khí.
  - Sau khi `result=7` và **tất cả limit mask=0**, lặp `arm=1` + `request=4` bằng thao tác mới để RIGHT DIR1 10% **tối đa 5000ms** tiến về R_MAX, kỳ vọng limit mask=1, `result=4`, PWM=0. Chụp RIGHT_MAX qua `debug_as5600_cal_command=6` sau khi dừng.
- Các lệnh phải bắt đầu từ xe IDLE, PS2/voice/bánh xe không hoạt động và **`debug_as5600_poll_enable=0` trước khi chạy motor**; bật polling=1 chỉ khi motor dừng, ghi số rồi tắt trước lệnh tiếp. Mỗi lần đều phải `steer_test_arm=1`; không có chuyển tiếp tự động. **Không thực hiện khi nhiều limit cùng HIGH**, driver ERR/iOVER, motor rít/kẹt; phải có ngắt nguồn động lực độc lập. Không dừng CPU bằng breakpoint trong khi PWM chạy.
- Đọc `debug_as5600_right_raw`, `debug_as5600_right_comm_ok`, `debug_as5600_right_magnet_detected`, `debug_as5600_right_min_raw`/`max_raw`, cờ `_valid` và `debug_as5600_cal_last_result`. Hai giá trị RIGHT hiện **chưa đo**; không tự suy từ LEFT. `debug_as5600_cal_command=5` RIGHT CENTER chờ căn chỉnh, dung sai ±3 chưa rõ đơn vị.
- Đã cập nhật mã và rà soát logic tĩnh, **chưa build/flash hoặc thử trên bo phiên bản mới**. LEFT DIR0→L_MIN và LEFT DIR1→L_MAX có bằng chứng thực tế; RIGHT DIR1→R_MAX chưa PASS.


## M7-S02 — AS5600 bốn mốc hành trình đã đo, RIGHT hai chiều PASS

- **Nguồn:** hai ảnh STM32CubeIDE Live Expressions người dùng gửi 2026-10-21, cộng hai ảnh đo motor trái trước đó. Các giá trị sau là quan sát thực tế; không phải thông số giả định hoặc giá trị mặc định firmware.
- AS5600 RAW tại bốn công tắc: `L_MIN=2314`, `L_MAX=1429`, `R_MIN=2929`, `R_MAX=3694` (0–4095). **L_CENTER và R_CENTER chưa xác định**, người dùng sẽ căn chỉnh và cung cấp riêng; dung sai dự kiến ±3, **chưa chốt đơn vị**.
- RIGHT DIR0, `steer_test_last_command=3`: `debug_limit_raw_mask=2`, `debug_limit_active_mask=2` (R_MIN), `steer_test_result=4`, `steer_test_elapsed_ms=2137`, `steer_test_encoder_delta=-2034`, `steer_test_pwm_applied=0`, `debug_as5600_right_raw=2929`, `debug_as5600_right_min_raw=2929`.
- RIGHT DIR1, `steer_test_last_command=4`: `debug_limit_active_mask=1` (R_MAX), `steer_test_result=4`, `steer_test_elapsed_ms=2237`, `steer_test_encoder_delta=+2010`, `steer_test_pwm_applied=0`, `debug_as5600_right_raw=3694`, `debug_as5600_right_max_raw=3694`. `steer_test_right_dir1_verified=1` tại ảnh tương ứng. Như vậy **RIGHT DIR0→R_MIN và DIR1→R_MAX đã có bằng chứng dừng LIMIT và encoder hai chiều**.
- LEFT DIR0→L_MIN và LEFT DIR1→L_MAX đã có bằng chứng dừng LIMIT; encoder quadrature motor trái từng trả delta=0, còn cần kiểm chứng riêng.
- Các biến capture AS5600 thuộc RAM, ở hai ảnh RIGHT có một đầu lưu RAW còn đầu kia hiển thị 0; **chưa có bằng chứng bốn số cùng lưu trong RAM một lần**. Đã ghi bốn giá trị vào milestone để bảo toàn số liệu giữa các lần flash/reset. `debug_as5600_right_comm_ok` và các cờ `_valid` không hiển thị trong cả hai ảnh, nên đánh giá chính là căn cứ RAW đã quan sát tại đúng công tắc, không suy ra đã xác minh tất cả cờ chất lượng cảm biến.
- **Trạng thái:** kiểm chứng giới hạn hai chiều motor phải PASS; hai chiều motor trái đã quan sát dừng LIMIT; M7-S02 toàn bộ còn chờ các phần kiểm tra cần thiết khác (encoder trái, quy trình thoát limit tin cậy, calibration center) trước khi kết luận nghiệm thu tổng thể.


## M7-S02 — AS5600 CENTER do người dùng căn chỉnh (2026-10-21)

- Người dùng cung cấp trực tiếp hai giá trị **CENTER sau căn chỉnh cơ khí**: **`L_CENTER=1857`**, **`R_CENTER=3398`** (đơn vị RAW AS5600 12-bit, 0–4095). Đây là giá trị **được người dùng báo cáo**, không phải kết quả mình đo trực tiếp trên bo.
- Bảng 6 điểm hiệu chuẩn đã biết:

  | Mốc | LEFT RAW | RIGHT RAW |
  |---|---:|---:|
  | MIN | 2314 | 2929 |
  | CENTER | **1857** | **3398** |
  | MAX | 1429 | 3694 |

- Chênh lệch RAW có dấu tính từ CENTER bằng hiệu ngắn nhất (modulo 4096): `LEFT CENTER→MIN +457`, `LEFT CENTER→MAX -428`, `RIGHT CENTER→MIN -469`, `RIGHT CENTER→MAX +296`. Không suy rằng các mốc CENTER phải là trung bình số học hai LIMIT: người dùng căn chỉnh vị trí cân bằng thực tế.
- User trước đó dự kiến **sai số cân bằng ±3**, nhưng chưa xác định **±3 count RAW AS5600 hay ±3 độ cơ khí**; **chưa hard-code deadband**, chưa điều khiển motor theo các mốc này.
- Những giá trị trên đã ghi tài liệu để không mất khi flash/reset. Calibration capture của firmware hiện tại nằm ở RAM và reset khi khởi động, **không tự nhận 6 số trong tài liệu**. Để điều khiển vị trí tự động cần xác nhận đơn vị, kiểm tra độ lặp/độ rơ hai chiều và thiết kế state machine giới hạn an toàn trước khi triển khai.


## M7 — PS2 mapping bench check (2026-10-21, user-confirmed PASS)

- **Branch:** `feature/m7-ps2-steering-wheel-controls`, code entry `1e47b348`; child of `feature/m7-s02-right-limits-capture`. The PS2 extension in `Core/Src/main.c` records requests only and **does not drive new motor outputs**.
- **Observed and user-confirmed:** after replacing the weak PS2 controller battery, wireless response returned. User then tested the mapped PS2 controls and replied **"ok pass"**. Treat as **PASS for Live Expressions input mapping on the board**; this is a user-reported result, not an independent log of every button.
- **Mapping covered by code:** R1 request CENTER, R2 request MIN; L1 left wheels forward/right backward, L2 reverse; D-pad left/right -> both steering motors towards MIN/MAX; **right joystick RX** -> proportional steering request, left joystick LY remains forward/reverse. D-pad requests: LEFT compare 200/100 (20%/10%); RX full-scale request 400/200 (40%/20%) in the read-only telemetry. Full-scale PWM **not approved by loaded physical test**.
- **Not yet PASS:** R1/R2 closed-loop AS5600 positioning, L1/L2 split wheel PI speed targets, D-pad/RX motor actuation, interaction/priority testing, STOP and RF-loss handling under motor load. No build/flash log attached to this milestone record.
- **Next work:** integrate motor paths **without removing old functionality**, preserve STOP > PS2 > Voice > Idle and M6 PI+FF/S-curve. Before steering actuation, validate sensor polling and limit escape safeguards (especially R_MAX) and test new PWM progressively on a supported, suspended chassis. Treat GPIO limit cutoff and PWM=0 as distinct from hard motor supply cutoff.
- **Calibration policy (latest user-approved):** L_CENTER=1857 RAW, R_CENTER=3398 RAW, target balance tolerance **±5 RAW counts**, superseding the older ±3 (undefined unit) note above. MIN/MAX observed values remain L_MIN=2314, L_MAX=1429, R_MIN=2929, R_MAX=3694. These figures in the documentation are not proof that runtime firmware calibration persists in RAM.


## M7 PS2 — L1/L2 spin motor integration (2026-10-21, CODED / NOT YET BENCH PASS)

- **Implementation:** `Core/Src/main.c` routes L1/L2 through `PS2_ApplyManualControl()` and the existing `STOP > PS2 > Voice > Idle` arbitration. `Core/Inc/wheel_control.h` and `Core/Src/wheel_control.c` add `WheelControl_SetSpinDirection()`. No M6 PID coefficients, FF calibrations, S-curve parameters, original LY/D-pad Up/Down/Voice/CSV functions or pin mappings were removed.
- **Requested operation:** hold L1 -> LU/LD **forward (+)** and RU/RD **reverse (-)**; hold L2 -> opposite. Magnitude uses existing `MOTOR_DPAD_PWM=400` command (~40 RPM target through existing M6 mapping when settled). It is a **target**; motor actual rotation is unverified on this branch. Holding L1 and L2 at once requests zero, not an arbitrary winner. LY/D-pad forward/reverse remain available when spin is inactive; L1/L2 take priority over LY when held.
- **Closed loop:** unchanged fixed-profile speed shaper and 150 ms reverse dead-time set the common signed left target; right RPM target is its negative, and wheel-specific PID, feedforward (including RD reverse offset), dynamic FF and output sign bounds use their respective signed target. Cross-wheel same-direction sync and RU capture-assist are bypassed only while spin is active. All baseline PID gains retained.
- **Safety:** spin entry deferred until old wheel commands are zero and observed RPM settles; spin mode latches through stop ramp to prevent sudden change of right-side sign; radio loss, PS2 leaving Analog, STOP, PID-off, or an encoder availability flag turned off forces emergency wheel PWM cut. After RF loss a neutral Analog PS2 packet is required before rearming. PWM zero is not a power disconnect.
- **Bench debug:** `PS2_Pad.L1/L2`, `PS2_Pad.Connected/Mode`, `wheel_spin_active`, `wheel_spin_direction`, `wheel_spin_right_target_rpm`, `wheel_pid_target_rpm`, `wheel_pwm_lu/ld/ru/rd`, `Motor_LeftUp/LeftDown/RightUp/RightDown.current_rpm`, `wheel_spin_start_count`, `wheel_spin_deferred_count`, `ps2_spin_rf_latched`.
- **Verification state:** GitHub changes were submitted and source inspected for balanced delimiters and references. **No STM32CubeIDE cross-compilation, flash verification, or motor test was executed in this environment; NOT PASS**. Requires board suspended with all four wheels free, independent motor-power cutoff, clean `Debug` build, first L1 hold/release then L2 hold/release, STOP and radio loss tests; observe sign and ramp vs each wheel's measured RPM.
- **Out of scope for this implementation:** R1/R2 steering position control and D-pad/RX steering PWM remain observation-only. R2-to-MIN steering posture combined with L1/L2 must not be tested as an integrated physical maneuver until M7 steering gates are PASS.


## M7-S04 — PS2 R1/R2 AS5600 position controller (2026-10-21; CODED, bench test pending)

- **Source branch:** `feature/m7-s04-ps2-r1-r2-position` branched from existing `feature/m7-ps2-steering-wheel-controls`. Retains M6 wheel PI/FF, fixed S-curve, L1/L2 wheel-spin, PS2 LY/D-pad Up/Down, Voice, logger, M7-S02 diagnostic steering pulses, existing GPIO/timer wiring and STOP arbitration.
- **Requirements:** PS2 `R1` requests both steering units to measured **CENTER**, `R2` requests both to measured **MIN**. New rising press starts a bounded one-shot target move; release need not be held; STOP, loss of PS2 Analog mode, conflict with driving inputs, sensor/limit trouble cancel. Only one R1/R2 command at a time.
- **Hard-coded agreed calibration (AS5600 RAW):** LEFT MIN/CENTER/MAX = `2314/1857/1429`; RIGHT = `2929/3398/3694`. Arrival band `±5 RAW counts` on both. LEFT positive RAW error -> DIR0 (towards MIN), negative -> DIR1. RIGHT negative RAW error -> DIR0 (towards MIN), positive -> DIR1. No encoder-left dependency; absolute sensors are used as the feedback.
- **Staged enable:** `steer_pos_enable=0` on every reboot (**motor actuation DISABLED by default**). Only set `steer_pos_enable=1` in Live Expressions after confirming live sensor reads/magnet status and all four NC limit signals, on a suspended chassis with independent motor-power stop. Revert it to `0` to cancel the active move. Keep `debug_as5600_poll_enable=0` while positioning so I2C debug telemetry does not compete. It is NOT a guarantee of safe automatic positioning until bench tests are complete.
- **Safety:** position only starts while four wheels are stopped, no simultaneous PS2 drive, no diagnostic steering pulse, no STOP/Voice/cancel, sensor buses startup recovered, and no conflicting limits. Each cycle reads AS5600 twice through the existing HAL reader (one read per side), requires healthy magnet, checks known mechanical range and implausible jumps. Bounded PWM: LEFT <= 200/999 (~20%), RIGHT <= 100/999 (~10%), tapered below these near target. Any rising NC limit IRQ immediately cuts both steering PWM. Normal position timeout 5 s; sensor motion stall 500 ms; move-away-from-goal detection. PWM=0 is not physical motor-power isolation.
- **Limit escape behavior:** If R1 starts while ONLY L_MIN and/or R_MIN is/are asserted, a <=1 s DIR1 escape is allowed; motion stops immediately after the originating limit(s) release. A NEW R1 press is required for CENTER. Existing incomplete R_MAX escape stays blocked; no automatic escape from either MAX. Pressing R2 when an endstop is already active is rejected rather than applying force.
- **Debug variables:** `steer_pos_enable`, `steer_pos_active`, `steer_pos_result`, `steer_pos_command`, `steer_pos_left_raw`, `steer_pos_right_raw`, `steer_pos_left_error`, `steer_pos_right_error`, `steer_pos_left_pwm`, `steer_pos_right_pwm`, `steer_pos_limit_trip_mask`, `steer_pos_run_count`, `steer_pos_reject_count`. Result codes: 0 idle; 1 active; 2 both inside tolerance; 3 limit; 4 AS5600 read/quality/range; 5 timeout; 6 disallowed start; 7 escaped MIN only (repress); 8 stall/wrong-way; 9 cancelled.
- **Verification state:** source committed, static delimiter/macro and call-path checks performed; **no arm-none-eabi-gcc/STM32CubeIDE build, flash, or physical position test is available in this session**. Do NOT mark M7-S04 PASS. Need bench calibration quality/repeatability and carefully staged first motion tests before enabling any subsequent steering function.


## M7-S04B — AS5600 live telemetry & independent L/R limit control (2026-10-22; CODED / NOT YET BENCH PASS)

- User reported tuning LEFT to max 300 PWM compare ticks and near-target 175 (user wrote "175%"; 175 compare ticks equals about 17.5% when ARR=999, not literal 175% duty). Those unpublished local edits were not in remote main.c and should be protected during Git operations.
- Root causes in old firmware: one shared limit-mask abort and one interrupt callback stopped both steering PWM channels upon either MIN; ordinary AS5600 debug RAW required enabling the heavyweight polling flag, conflicting with steering operation.
- R2 now uses independent side-specific endstop recognition: L_MIN stops LEFT only, while RIGHT continues toward R_MIN; R_MIN stops RIGHT only. Both motor PWM channels still stop upon a systemic STOP, RF loss, arbitration cancellation or diagnostic conflict. An unexpected MAX or axis-specific error stops its affected motor. Each motor has individual progress, stall and AS5600 arrival checks.
- Independent position PWM tunables in Live Expressions: steer_pos_left_pwm_min=175, steer_pos_left_pwm_max=300; steer_pos_right_pwm_min=50, steer_pos_right_pwm_max=100, all in CCR compare ticks and upper-bounded in code. Original STEER_TEST_LEFT_PWM_DUTY=200 diagnostic pulse kept separately; its former test behavior has not been overwritten.
- Continuous AS5600 RAW variables (debug_as5600_left_raw, debug_as5600_right_raw), degrees, status, comm_ok and magnet flags now auto-update without enabling debug_as5600_poll_enable. During position control, each side is sampled in every main loop, including an already finished side while the other is still moving. Outside position mode, one side is read at a time every approximately 50 ms, alternating sides (so each about 100 ms). Each read still uses bounded blocking HAL I2C up to 2 ms; this is not an asynchronous DMA design. Check M6 wheel-loop timing/jitter under load.
- R1 starts at an active MIN contact with a per-side, <=1 s DIR1 departure only; each side stops when its own limit releases. A new R1 press is required for the follow-on CENTER action. Automatic escape from MAX remains prohibited.
- Per-side result semantics: 2 = arrived at AS5600 target band within ±5 RAW without requiring contact; 3 = own MIN switch detected; 7 = R1 MIN escape finished (press R1 again); 4 = sensor fault; 5 = timeout; 8 = no progress/wrong direction; 9 = unexpected limit or cancellation. Global 2 means no per-axis fault/escape but does NOT imply both physical MIN switches were pressed. With NC GPIO, a disconnected wire also reads HIGH, so verify real mechanical contact independently.
- Safety: steer_pos_enable defaults to 0 at startup. The new separate ISR cutoff is not an independent power disconnect. Test both limit circuits and live RAW first with driver motor power removed. Then verify on suspended chassis with a physical cutoff, one side at a time; only afterwards press R2 when both sides can rotate freely.
- Verification state: code written and static structure reviewed, but no STM32CubeIDE cross-build, flashing, or hardware bench test performed by assistant. M7-S04B is NOT PASS.

 
## M7-S05a — PS2 D-pad LEFT/RIGHT + right-stick RX steering (2026-10-22; CODED / BENCH NOT TESTED)

- **Why restored:** prior PS2 mapping in main.c was telemetry-only. `PS2_ApplyManualControl` unconditionally invoked `Turn_Motors_Stop()`, and idle R1/R2 steering service also cleared steering PWM, so the mapped D-pad LEFT/RIGHT and right-stick RX did not move steering hardware.
- **New branch:** `feature/m7-s05-ps2-manual-steering` branched from `feature/m7-s04-ps2-r1-r2-position`. Only `Core/Src/main.c` changed. Existing wheel PI/FF/S-curve, spin L1/L2, voice, logger and positional R1 CENTER / R2 MIN logic retained. PS2 arb recognizes RX displacement in addition to D-pad and buttons.
- **Direction:** D-pad LEFT or RX <118 = both axes toward calibrated MIN (LEFT DIR0, RIGHT DIR0). D-pad RIGHT or RX >138 = both toward calibrated MAX (LEFT DIR1, RIGHT DIR1). Deadzone ±10 about RX=128; D-pad has priority over RX; both D-pad directions pressed together disable steering and require neutral before another command. Direct direction reversal also requires neutral. Releasing RX/D-pad zeros both steering CCR outputs in the same control iteration (not a delayed ramp).
- **PWM independent, compare counts on ARR=999:** D-pad LEFT or RIGHT: `steer_manual_left_dpad_pwm=300`, `steer_manual_right_dpad_pwm=100`. RX starts at `steer_manual_left_rx_min_pwm=175` and `steer_manual_right_rx_min_pwm=50` near deadzone, proportional to `steer_manual_left_rx_max_pwm=300` and `steer_manual_right_rx_max_pwm=100` at full throw. All have a hard upper bound of 400 PWM ticks. Earlier request for 400 LEFT/200 RIGHT full RX is tunable but *not automatically enabled*, because 300 LEFT was the last reported tested maximum. `debug_ps2_steer_left_pwm/right_pwm` now show requested, tuned PWM; actual CCR values are `steer_manual_left_pwm/right_pwm`.
- **Independent safety:** each axis samples its own AS5600 via existing live telemetry every active loop, checks healthy magnet, bounded RAW mechanical range/jumps, wrong direction and stalled motion (650ms). Own MIN/MAX NC HIGH immediately cuts own PWM in EXTI; partner motor continues toward its own limit unless a systemic STOP/RF/priority failure occurs. At calibrated end position ±5 RAW, stop own side even if contact not asserted. Maximum press duration 5s. No automatic reversal under power. State 0 idle / 1 moving / 2 escape / 3 done / 4 error. Result per side: 2 AS5600 target, 3 own endstop, 4 sensor, 5 timeout, 7 escaped initial opposite switch, 8 stall/wrong-way, 9 unexpected/dual limit, 10 R_MAX unvalidated escape gate.
- **Opposite-endstop departure:** if leaving an already active MIN toward MAX or LEFT MAX toward MIN, allow up to 1s and STOP as soon as its own switch releases, requiring a new neutral->steer input to proceed. RIGHT MAX->MIN departure is blocked by default `steer_manual_allow_right_max_escape=0` because right-side MAX escape had not been separately verified; this requires bench confirmation before opting in.
- **Arming:** `steer_manual_enable=0` on every reboot to prevent unexpected first movement. To test, verify PS2 Analog=0x73, AS5600 live comm flags, NC inputs and physical cutoff with motor supply removed; only then set `steer_manual_enable=1` in Live Expressions. Release controls to neutral before first commanded movement. Combined LY wheel drive + RX steering is separately gated by `steer_manual_allow_wheel_motion=0` until dedicated suspended combined-motion acceptance test, after which users can explicitly opt in. `steer_pos_enable` continues to gate R1/R2 independently, unchanged.
- **Priority:** STOP > PS2 > Voice > Idle; first PS2 action cancels Voice and holds until neutral, preserving earlier protocol. PS2 RF loss/mode drop while direct steering is active latches emergency stop and requires neutral Analog before rearming. R1/R2 position and diagnostic steering own the steering PWM only when manual is inactive; manual stop does not overwrite their output. Limits stop the affected axis, not the other side.
- **Live Expressions:** `PS2_Pad.RX`, `debug_ps2_steer_direction`, `debug_ps2_steer_left_pwm/right_pwm`, `steer_manual_enable`, `steer_manual_active`, `steer_manual_direction`, `steer_manual_neutral_required`, `steer_manual_left_pwm/right_pwm`, `steer_manual_left_state/right_state`, `steer_manual_left_result/right_result`, `steer_manual_irq_trip_mask`, `debug_as5600_left_raw/right_raw`, `debug_limit_raw_mask`.
- **Manual blocking diagnostics:** `steer_manual_block_reason`: 0 allowed/no command, 1 disarmed, 2 arbitration/diagnostic conflict, 4 wheel motion blocked (combined mode not yet approved), 5 must neutralize RX/D-pad, 6 limit initialization missing, 7 opposite D-pad buttons held simultaneously. These are request-level reasons; each axis exposes its own state/result for limit, sensor and stall conditions.
- **Verification:** GitHub source committed and static references/brace checks performed, **not cross-built or motor-tested** in this session. Do not mark physical PASS; test output at 0 with motor power off, then suspended incremental left/right motions, release STOP, independent limits, and finally integrated LY+RX with explicit opt-in. Do not halt/step MCU while motor power is live.


## M7-S05b — Limit recovery and R1/R2 handoff (2026-10-22, code changed / hardware pending)

- **User observation:** when PS2 D-pad/RX steering reaches a hardware endstop, the operator cannot steer back out or use R1. This has **not** yet been reproduced with board-side watch logs; source inspection identified matching lockout paths.
- **Confirmed code paths:** prior R1/R2 position start refused any active L_MAX or R_MAX globally; direct manual steering refused RIGHT MAX->MIN by default (`steer_manual_allow_right_max_escape=0`); and main loop serviced auto position **before** releasing manual ownership, potentially rejecting a new R1/R2 edge while `steer_manual_active=1`.
- **Fix branch:** `feature/m7-s05-limit-recovery`, based on `feature/m7-s05-ps2-manual-steering`. The PS2 manual service runs before R1/R2 position service. R1 and R2 now accept **per-axis** initially active MIN/MAX with special handling: R1 from own MIN short DIR1 departure; R1 from own MAX short DIR0 departure; R2 at own MIN marks local arrival; R2 from own MAX short DIR0 departure. The first departure lasts **at most 1s**, stops immediately on the originating NC switch release, and **does not continue automatically** toward target until a **new press**. Either motor's opposite limit continues to be isolated from the other motor.
- **RIGHT MAX departure:** `steer_manual_allow_right_max_escape` defaults 1 in this branch to enable D-pad/RX back-away, using earlier verified RIGHT DIR0 toward MIN with live AS5600 wrong-way and stall checking; the escape still stops at own NC release, requires neutral + a new command, and cannot exceed 1s. This specific recovery maneuver has **not been physically bench-verified** yet. When auditing manually, it can be disabled again with `steer_manual_allow_right_max_escape=0`.
- **Safety:** atomic GPIO rechecks on both position escape and manual escape prevent re-energizing a motor when either own NC input unexpectedly changes or both same-side limits are HIGH. STOP/RF-loss still stop both; sensor unhealthy, motion wrong way, stall, or timeout stop the affected channel; per-axis PWM values from M7-S04b/S05a are unchanged. ENDSTOP NC HIGH may mean a broken wire, not contact.
- **Watch variables:** `steer_pos_result`, `steer_pos_block_reason`, `steer_pos_escape_mask`, `steer_pos_left_state/right_state`, `steer_pos_left_result/right_result`, `steer_manual_neutral_required`, `steer_manual_block_reason`, `steer_manual_left_result/right_result`, `debug_limit_raw_mask`, `debug_as5600_left_raw/right_raw`.
- **R1/R2 block reasons:** `steer_pos_block_reason=0` allowed; `1` disarmed; `2` not PS2 Analog; `3` STOP/Voice/priority; `4` conflicting PS2 controls; `5` wheels still moving; `6` debug polling or steering pulse; `7` limit monitor not initialized; `8` R1 and R2 together; `9` manual steering still owns PWM.
- **Acceptance:** Clean build in STM32CubeIDE (not performed by assistant). First check limits and AS5600 with motor supply disconnected; suspended-only physical recovery test with independent physical supply cutoff, start from L_MIN/L_MAX/R_MIN/R_MAX separately, release D-pad/RX then command opposite; confirm only affected channel powers for <=1s and stops at limit release. Test R1 from MAX; expect one short escape and result 7, then separate R1 press for CENTER. Test STOP, RF loss, contradictory limit signals, and confirm PI wheel/Voice/log unaffected. No motor PASS claimed.


## M7-S06 — AS5600 measured endpoints, 20-RAW soft limits, safe back-away (2026-10-22; CODED, NOT BENCH PASS)

- **Input evidence:** user-provided Live Expressions screenshots at two manually tested extremes (not yet a repeatability calibration): one image LEFT=1391 / RIGHT=3680, interpreted as L_MAX/R_MAX based on the previously verified sensor directions; the other LEFT=2319 / RIGHT=2934, interpreted as L_MIN/R_MIN. Existing CENTER remains LEFT=1857 / RIGHT=3398. Repeated mechanical contact and any drift must still be checked on the actual robot.
- **New hard-stop RAW references in source:** L_MIN=2319, L_MAX=1391, R_MIN=2934, R_MAX=3680. The sensor-range check is now derived from these endpoints rather than hard-coded old counts. A limited extra ±64 counts provides a plausibility envelope during overshot-limit recovery; this is NOT permission to drive further into an already asserted NC switch.
- **D-pad and RX soft boundaries (20 counts BEFORE estimated NC trip):** LEFT moving to MIN stops at RAW >=2299; LEFT to MAX stops at RAW <=1411; RIGHT to MIN stops at RAW <=2954; RIGHT to MAX stops at RAW >=3660. Each motor has its own decision; the other's stop does not prevent continuing. **No manual PWM is authorized to move further INTO a soft boundary that has been crossed, even if the NC is not active.** Distinct manual per-axis result=11 denotes a soft-limit stop, vs result=3 for actual NC input. Physically coasting beyond the threshold is still possible because PWM=0 is not an active brake; validate stopping distance and increase margin above 20 RAW when needed.
- **Approach speed:** cap PWM progressively during the last 80 RAW counts before each soft threshold; at the threshold PWM goes to 0. Near-limit taper approaches the motor-specific configured RX minima (LEFT default175, RIGHT default50 compare ticks), never automatically increases the joystick's requested PWM. Existing D-pad command and RX full PWM caps retained (LEFT300 RIGHT100 compare ticks). Torque and slowing still require suspended-chassis validation.
- **Reversal and endstop recovery:** if an actual NC limit trips, EXTI immediately zeros ONLY that motor's CCR. No continued drive toward that limit is permitted. After controls return to neutral, a fresh command AWAY from the limit can run a <=1s, AS5600-qualified departure on that motor; it stops on its own switch release and requires another neutral/new command for ordinary manual travel. R1 CENTER from an asserted MIN or MAX likewise begins with bounded per-axis escape, then **automatically resumes toward CENTER after >=3 measured RAW counts of travel in the known safe direction plus own NC release** (one full zero-PWM control cycle at the transition). If no verified motion on release, it stops with reason7 rather than trusting contact bounce; an operator may need to re-press R1. R2 departing own MAX uses the same safe escape transition. Systemic STOP/PS2 loss/AS5600 magnet or health faults/wrong way/stall still prevent movement.
- **Right-side early dropout diagnosis:** a stop near ~80% of travel is not explained by the intended 20-count soft threshold. Retain separate AS5600 error, limit and stall safeguards; expose sticky per-axis stop snapshot: `steer_manual_left_stop_raw/right_stop_raw`, `steer_manual_left_stop_limit_mask/right_stop_limit_mask`, plus `steer_manual_left_result/right_result`. Result4=sensor quality/range, 5=timeout, 9=unexpected dual/wrong limit, 11=soft boundary, 12=wrong way, 13=no progress/stall, 3=physical own NC, 7=opposite NC released. `steer_manual_left_soft_remaining/right_soft_remaining` is signed remaining RAW target delta while moving. Inspect the stop snapshot before attributing failures to software thresholds or motor torque.
- **Prior behavior preserved:** STOP > PS2 > Voice > Idle, L1/L2 wheel spin, R1/R2 target position with independent motors, M6 wheel PI+FF and S-curve, debug AS5600 live polling, old manually armed steering diagnostic tests, same MCU pins/clock, PWM constraints and logger. Positional R2 is not subject to manual 20-count soft limit because it explicitly requests MIN.
- **Verification status:** GitHub code changes were made and static guard/call-site checks performed; **not cross-compiled in STM32CubeIDE, flashed or bench-tested** by assistant. Bench-verify start/neutral/STOP, new raw endpoints and logic with motor supply disconnected first. Then suspended chassis with physical cutoff, test each motor's soft stops separately, after-release opposite direction, R1 from each actual NC, unexpected dual limit, loss of receiver, and early right-side fault. Do not mark PASS until tested. If a switch/AS5600 is faulty, R1 is intentionally blocked rather than bypassing its safety protection.


## M7-S07 — SELECT to scan NC endstops, runtime MIN/MAX auto-calibration (2026-10-22; CODED / NOT BENCH PASS)

- **Request:** automatically derive LEFT/RIGHT physical MIN/MAX from AS5600 at each own NC limit, withdraw from contacts, then return both steering axes to the **existing fixed CENTER** (LEFT 1857, RIGHT 3398). Do not learn CENTER. Previous 20-count manual limit still touched contacts due inertia; raise soft margin to 40 counts, adjustable with `steer_manual_soft_margin_raw` (effective clamp 30–120). After a completed scan, D-pad/RX soft thresholds update from new runtime MIN/MAX automatically.
- **Implementation:** `feature/m7-s07-select-endstop-calibration` extends M7-S06 without modifying M6 wheel PI/FF/S-curve, Voice, logger, PS2 SPI, motor timer pin mapping. Four runtime target globals initialize at the previously measured values: `steer_cal_left_min_runtime=2319`, `steer_cal_left_max_runtime=1391`, `steer_cal_right_min_runtime=2934`, `steer_cal_right_max_runtime=3680`. They replace fixed preprocessor constants in R1/R2 position, sensor envelope, and D-pad/RX soft limits. **RAM only**; MCU reset returns to these defaults; no flash erase/write was attempted, and no persistence across power loss is claimed.
- **Explicit bench arm:** default `steer_cal_arm=0`. Only a NEW Select button edge when `steer_cal_arm=1`, PS2 Analog connected, all other controls neutral, STOP/Voice inactive, wheels stationary, diagnostic/position/manual steering inactive, NC inputs initialized and AS5600 magnet/status valid can start. Select consumes the arm. SELECT release does not cancel; any STOP, radio/Analog loss, control conflict or unexpected simultaneous input aborts. Do not freeze the debugger while energizing motor power.
- **Per-axis stages:** `1 SEEK_MIN (DIR0)` -> `2 EXIT_MIN (DIR1 <=1s, stop exactly at own NC release)` -> `3 SEEK_MAX (DIR1)` -> `4 EXIT_MAX (DIR0 <=1s)` -> `5 TO_CENTER (existing fixed RAW CENTER)` -> `6 DONE`. Stage `7 PRE_EXIT_MAX` handles starting the routine with an already asserted MAX; no motor may continue INTO an asserted NC switch. Each axis independently records `*_min_found`/`*_max_found` from the AS5600 frame when its expected NC is read asserted. An EXTI rising edge immediately cuts that motor's PWM; the main loop performs another atomic GPIO/late IRQ recheck before writing CCR.
- **Fail closed:** invalid I2C/magnet, implausible RAW jumps (>90 counts/frame), unexpected or dual NC, NC bounce while withdrawing, measured wrong motor direction, no motion for 750ms, exit >1s, seek >7.5s, center >6s, or global >30s all cut both steering PWM. Independent left/right motor controls use capped `steer_cal_left_seek_duty` (default175, clamp100–300) and `steer_cal_right_seek_duty` (default85, clamp40–100), units CCR ticks (ARR=999). Limited slow approach near old endstop estimate helps reduce impact; NOT proof of a safe braking distance.
- **Atomic acceptance:** only when **both** sides have sampled own MIN and MAX, physical span brackets fixed CENTER and is plausible, both motors have returned to CENTER ±5 RAW for 3 cycles, both finished, then commit all four runtime endpoints. Partial or failed scans keep previous runtime endpoints untouched. Calibration leaves any previously recorded CENTER unchanged.
- **Live Expressions:** `steer_cal_arm` -> set 1 with motors powered off after checking safe bench; `steer_cal_active`, `steer_cal_result`, `steer_cal_left_stage/right_stage`, `steer_cal_left_fault/right_fault`, `steer_cal_left_pwm/right_pwm`, `steer_cal_left_min_found/left_max_found/right_min_found/right_max_found`, `steer_cal_left_min_runtime/left_max_runtime/right_min_runtime/right_max_runtime`, `steer_cal_completed_count`, `steer_cal_failed_count`, `steer_cal_irq_trip_mask`, `steer_manual_soft_margin_raw`, `debug_limit_raw_mask`, `debug_as5600_left_raw/right_raw`.
- **Results:** `steer_cal_result=0` idle, `1` scanning, `2` both successful and committed, `3` rejected/unarmed, `4` sensor, `5` timeout, `6` bad/contradictory endstop, `7` wrong-way or stall, `8` invalid measured range/center bracketing, `9` canceled by STOP/operator/PS2. Stage diagnostic numbers defined above.
- **Status:** GitHub source created/committed and subject to static inspection only. **No cross-build, flashing or physical self-scan test by assistant. Not marked PASS.** The RIGHT steering axis was previously reported stalling around RAW3652, so self-scan might safely ABORT before R_MAX; DO NOT raise power or bypass faults to force calibration. Verify each NC and sensor polarity with motor power disconnected, separately validate stop/escape directions at very low load, then test Select on suspended chassis with physical supply cutoff. Flash persistence would require separate STM32 flash layout/endurance and atomic journal design and approval.


## M7-S07B — SELECT independent left/right NC transitions (2026-10-22; CODED, NOT HARDWARE PASS)

- **User reported on STM32CubeIDE:** `steer_cal_result=6` when RIGHT reaches own MIN switch while LEFT still has travel remaining; `steer_cal_arm=0` consumed, PS2 connected and normal inputs responsive. Screenshot has `debug_as5600_left_raw=2139` and `debug_as5600_right_raw=2985` at observation. These values do not establish the switch GPIO states; the code path, not the exact trigger hardware, was verified.
- **Cause in S07:** after an expected right-side NC edge, the state changed from SEEK_MIN to EXIT_MIN while later or repeated EXTI from the same switch could be rejected globally as error 6; a late EXTI or expected contact seen between reads and final CCR writes also called global `Steering_CalStop(6U)`. This could abort the entire dual-motor scan while the other side was still legitimately SEEK_MIN.
- **Repair branch:** `feature/m7-s07b-select-independent-homing` extends `feature/m7-s07-select-endstop-calibration`. `Steering_CalEdgeSafe` classifies EXTI **per axis and stage**. `Steering_CalCommitAxisSafe` separately validates LEFT and RIGHT NCs atomically at PWM write. An expected MIN/MAX contact drives **only that side PWM=0** until the next frame updates phase; the other side continues its own scan. Repeat EXTI from the same asserted NC while EXITING holds that side at PWM=0 for one frame rather than aborting both. **Unexpected edges or contradictory/bouncing contact with no corroborating GPIO are still fail-closed**; this is intentional.
- **Independent phase PWM:** `steer_cal_left_seek_duty=200`, `right_seek_duty=85`; `left_escape_duty=200`, `right_escape_duty=85`; `left_center_duty=175`, `right_center_duty=85`; `left_approach_floor=175`, `right_approach_floor=85`. Every value is a **timer compare count** (ARR=999), not %; runtime hard caps LEFT <=300, RIGHT <=100, and lower safety clamps preserved. Do NOT turn up power merely to defeat a contact/stall fault. Distinct seek/center/stall timeouts: LEFT 12000/7000/1100 ms, RIGHT 9000/6500/850 ms, with bounded clamps. Escape <=1000 ms per stage; global <=45000 ms.
- **Movement polarity correction:** direction validator now compares AS5600 delta against the **previous PWM command actually applied** to that motor; prior code compared to the newly selected phase's direction and could signal wrong-way during a legitimate reversal.
- **Debug:** `steer_cal_left_stage` and `steer_cal_right_stage` remain independent. Stage 1 SEEK_MIN, 2 EXIT_MIN, 3 SEEK_MAX, 4 EXIT_MAX, 5 CENTER, 6 DONE, 7 initial MAX escape. `steer_cal_left_pwm/right_pwm`, `steer_cal_left_fault/right_fault`, `steer_cal_irq_trip_mask`, `steer_cal_last_irq_snapshot`, `steer_cal_last_gpio_snapshot`, `steer_cal_limit_fault_side` (1 left, 2 right) and `steer_cal_limit_fault_reason` (1 same-side dual NC, 2 invalid phase IRQ, 3 unexpected GPIO limit, 4 late IRQ mismatch, 5 switch release without sufficient measured back-away) distinguish fault sources.
- **Acceptance policy:** only after BOTH independently complete valid MIN/MAX and reach fixed CENTER does firmware commit all four runtime values. A true electrical, magnet, stall, timeout or unexpected limit failure still safely aborts both and preserves old calibration. Select remains one-shot armed by `steer_cal_arm=1` and auto-consumes the arm; not run on first boot or from a held Select input; runtime RAM calibration is not saved across power cycles.
- **Verification:** code committed, structural check and 12 isolated NC-state decision cases passed in a logic-model check. **No embedded compiler, flash, live hardware or full vehicle test** used here; physical PASS pending. Test RIGHT contact first on a suspended chassis with hardware cutoff and both sensors/NC wiring confirmed using no-power observations. If result6 persists, capture diagnostic side/reason plus IRQ/GPIO snapshots instead of bypassing NC failsafe.


## M7-S07B — Select status preservation fix (2026-10-22; SOURCE REVIEWED)

- User screenshot after trying Select showed `steer_cal_result=3`, `steer_cal_arm=0`, `steer_cal_right_stage=2` (EXIT_MIN), `steer_cal_left_stage=1` (SEEK_MIN), and current left/right AS5600 RAW 2124/2916. **This does not prove that a current scan failed with 3:** stale stage values can persist after a previous scan stops, and another SELECT press without explicit arm used to overwrite `steer_cal_result` with 3. Source code has exactly two writes of result=3, both in Select-start rejection branches. No physical hardware event or previous scan result was captured.
- **Source fix committed:** pressing Select again without `steer_cal_arm=1` no longer overwrites `steer_cal_result`. `steer_cal_unarmed_select_count` increments, and `steer_cal_reject_reason=1`. An explicitly armed but rejected start still sets result=3, increments `steer_cal_rejected_start_count`, and explains reason: 2 PS2 controls not neutral/analog; 3 STOP/Voice/priority; 4 steering mode collision; 5 wheel moving; 6 diagnostics/polling; 7 NC monitor not initialized. At successful start `steer_cal_start_count` increments and reject reason clears.
- **Additional sticky result:** `steer_cal_last_run_result` changes only in `Steering_CalStop()` while a real scan is active; stays 0 until the first such stop. After a real run completes/aborts, inspecting `steer_cal_result` plus `steer_cal_last_run_result` alongside `steer_cal_active`, left/right stages and faults distinguishes a run abort from subsequent unarmed presses.
- **Safety & scope:** motor PWM, stage transitions, NC interrupt handling, AS5600 reads, four endpoint acceptance and calibration arm policy are unchanged in this diagnostic-only patch. No on-target test or compilation was performed. For any repeated result6, capture `steer_cal_limit_fault_side/reason`, `steer_cal_last_irq_snapshot`, and `steer_cal_last_gpio_snapshot` before rearming.


## M7-S07C — SELECT homing fails with motion result 7 (2026-10-22; CODED / NOT BENCH PASS)

- **Observed screenshot (after M7-S07B):** PS2 connected with analog mapping valid, `steer_cal_result=7` and `steer_cal_last_run_result=7`, `steer_cal_arm=0`, `steer_cal_limit_fault_side=0`, `steer_cal_right_stage=2` (EXIT_MIN), `steer_cal_left_stage=1` (SEEK_MIN), left/right AS5600 raw `2130/2916`. These stage values are the *last displayed stage*, **not proof of which motor generated code 7**, because both sides run and 7 previously conflated wrong direction and stall. No actual motion-cause snapshot was present in that firmware. The behavior is NOT fixed/accepted simply because NC result 6 disappeared.
- **New repair branch:** `feature/m7-s07c-cal-motion-recovery` extends `feature/m7-s07b-select-independent-homing`. Code preserves independent left/right stages, separate AS5600/limit ISR, both motors' previous mode and all 4 saved provisional endstop measurements (only commit valid all-four results after both finish).
- **Anti-inertia stage transition:** after each own MIN/MAX contact triggers transition to escape, keep its PWM=0 for a bounded motor-specific coasting/settling interval (LEFT default 150ms, RIGHT 220ms; each Live Expressions configurable, software clamp 80..350ms), **before** energizing in reverse. This prevents transient inbound coast from being immediately interpreted as wrong-way motor response. NC release is still checked against >=3 counts of away motion, and own switch must be asserted to energize an escape. Exit phase still has <=1s maximum, global <=45s. Right escape PWM default moved from 85 to 100 compare counts, staying within the existing <=100 right-channel cap; LEFT remains 200, and seeking PWM default LEFT200/RIGHT85 remain unchanged. Thus no new higher power pushing *toward* an endstop.
- **Correct progress watchdog:** Only AS5600 delta >=2 counts in the expected signed direction from the **last actually applied** PWM updates axis progress timing; opposite movement and noise do not mask a stall. Wrong-way delta >5 counts in one frame => result 7, subreason 1. No true directional movement before motor-specific stall deadline (LEFT1100ms, RIGHT850ms, each runtime clamp 500..1600ms) => result 7, subreason 2. Any hard NC or healthy-sensor failure remains fail-closed; no permanent bypass.
- **Sticky first fault diagnostics:** `steer_cal_motion_fault_side` = 1 LEFT, 2 RIGHT; `steer_cal_motion_fault_reason` = 1 wrong-way, 2 no progress; `steer_cal_motion_fault_stage` = stage at failure; `steer_cal_motion_fault_raw` = AS5600 raw at failure; `steer_cal_motion_fault_delta` = last measured signed delta; `steer_cal_motion_fault_pwm` = last commanded motor CCR value; `steer_cal_motion_fault_age_ms` = duration since last valid directional progress; `steer_cal_motion_fault_limit_mask` = raw NC mask. Additional `steer_cal_left/right_last_raw`, `steer_cal_left/right_last_delta`, `steer_cal_left/right_progress_age_ms` are live. First fault wins even if both axes return 7 in the same main iteration. These clear only on an *accepted new scan*, so later unarmed Select presses cannot erase the cause.
- **Verification:** GitHub commits made, structural and safety check ongoing; no STM32CubeIDE cross-build, flashing or physical endstop test in this session. Physical scan may still stop at right RAW2916 if wiring/contact remains asserted, motor cannot release at 100 PWM, or RIGHT actually moves wrong-way. Never force the mechanism or bypass the contact to make calibration report PASS. Test with hardware power cutoff, no debugger pause under motor power, and capture sticky fault variables after one Select test.

- **Result 5 per-axis diagnostic:** an axis in EXIT_MIN/EXIT_MAX can hit the 1-second physical departure deadline before its independent no-progress watchdog. Capture `steer_cal_timeout_side` (1 LEFT / 2 RIGHT), `steer_cal_timeout_stage`, `steer_cal_timeout_raw`, `steer_cal_timeout_elapsed_ms`, `steer_cal_timeout_pwm`. These snapshots reset at accepted new Select scans, not when unarmed Select is pressed. Global 45s timeout can still yield code 5 with timeout_side=0.


## M7-S07D — RIGHT falsely/wrong-way reported near R_MAX after 3 Select tests (2026-10-22; code changed, hardware pending)

- **User screenshots (three captures, not necessarily 3 accepted scans):** all show `steer_cal_result=7`, `steer_cal_last_run_result=7`, `steer_cal_motion_fault_side=2` (RIGHT), `steer_cal_motion_fault_reason=1` (AS5600 delta incompatible with previously driven motor DIR), `steer_cal_right_stage=4` (EXIT_MAX), `steer_cal_left_stage=3` (SEEK_MAX), `steer_cal_limit_fault_side=0`, RIGHT live RAW 3692/3691/3692 and LEFT 1930/1908/1938. Note user reported sometimes not reaching MAX; however **all three screenshots show the same last failure state**. Need `steer_cal_start_count` and sticky `steer_cal_motion_fault_stage/raw/delta/pwm/limit_mask` before concluding whether these represent distinct runs or whether RIGHT genuinely reversed or continued coast/inertia. Do not attribute this solely to PWM.
- **Source diagnosis:** RIGHT seeking MAX uses DIR1 (RAW rises); upon detecting own R_MAX it cuts CCR, enters EXIT_MAX and then must energize DIR0 (RAW decreases). The older algorithm reversed after fixed RIGHT 220ms with no confirmation that RAW coasting had ceased. After issuing DIR0, a single RIGHT RAW increase >5 in one frame immediately caused result7/reason1, even if residual mechanical coasting or backlash dominated the encoder that frame. The wrong-way detector also correctly protects against truly reversed hardware direction; it must NOT simply be disabled.
- **Branch:** `feature/m7-s07d-adaptive-reverse-settle` based on S07C. Each axis now requires BOTH its own minimum off period and a sensor-measured continuous quiet interval (absolute RAW delta <=1 count per sample). Defaults: LEFT min dwell 150ms and quiet interval 60ms; RIGHT min dwell 220ms and quiet interval 100ms. Runtime tunables `steer_cal_left/right_reverse_settle_ms` (clamp 80–350ms) and `steer_cal_left/right_reverse_quiet_ms` (clamp 40–180ms). New `steer_cal_left/right_reverse_ready` flags indicate departure command may begin and `steer_cal_left/right_reverse_wait_ms` show per-side waiting. PWM remains zero while waiting, with no re-energization into its own pressed NC limit.
- **Safety unchanged:** Per-side EXTI CCR cutoff; exiting an asserted endstop allowed only in its known away direction. Any incompatible AS5600 direction once the motor actually received an away command still ends in result7, and an absence of real directional progress or <=1s exit timeout stops both calibration motors and leaves the old four RAM MIN/MAX values untouched. RIGHT escape PWM stays bounded at 100 CCR ticks; seeking duty remains 85. No blind auto retries or extra force are used.
- **Verification:** GitHub source and structural/test checks only. No STM32CubeIDE cross-build, flash, or physical test available to assistant. Before further hardware trials inspect each switch, driver direction and motor power; perform only on a suspended stand with power cutout. Capture `steer_cal_start_count`, `steer_cal_motion_fault_stage`, `steer_cal_motion_fault_raw`, `steer_cal_motion_fault_delta`, `steer_cal_motion_fault_pwm`, `steer_cal_motion_fault_limit_mask`, and `steer_cal_right_reverse_wait_ms` after one freshly armed Select scan. If reason1 recurs after the quiet interval, investigate actual wiring/direction vs gear recoil rather than weakening fail-safe logic.


## M7-S07E — capture exact left limit fault (2026-10-22; diagnostic-only patch)

- **User screenshot from M7-S07D:** Select attempt aborted with `steer_cal_result=6`, `steer_cal_last_run_result=6`, `steer_cal_limit_fault_side=1` (LEFT), `steer_cal_left_stage=1` SEEK_MIN, `steer_cal_right_stage=3` SEEK_MAX; left AS5600 RAW=2316, only 3 counts away from former measured L_MIN=2319, right RAW=3238. `steer_cal_motion_fault_side=0`. **The screenshot lacks `steer_cal_limit_fault_reason` and exact IRQ/GPIO bits**, so cannot establish whether a real contact, bounced edge, opposite-switch input or a dual-limit wiring issue caused code 6. Do not raise PWM or bypass NC.
- **Why old telemetry was insufficient:** `steer_cal_last_irq_snapshot` and `steer_cal_last_gpio_snapshot` were assigned during the final CCR commit phase, not before the initial per-axis `Steering_CalAxisUpdate()`. If the first phase aborted, these values could be stale or unrelated; repeated calls to `Steering_CalLimitFault()` could overwrite the first fault side/reason. After an abort, live RAW may also differ from the RAW at fault.
- **Fix branch:** `feature/m7-s07e-limit-fault-snapshot` forked from S07D. Diagnostic-only: `Steering_CalLimitFault()` now latches only the FIRST cause and stores `steer_cal_limit_fault_side`, `steer_cal_limit_fault_reason`, `steer_cal_limit_fault_stage`, `steer_cal_limit_fault_irq`, `steer_cal_limit_fault_gpio`, `steer_cal_limit_fault_raw`, `steer_cal_limit_fault_elapsed_ms`, and `steer_cal_limit_fault_scan_id`. The most recent IRQ/GPIO sampling context is updated before each per-axis update and again at the atomic PWM commit. All fault snapshots reset only when a NEW Select scan is accepted, not by an unarmed Select press. No change to motor drive logic, switch interrupt cutoff, PWM, min/max calibration or soft-limit margin.
- **Reason codes:** 1 simultaneous same-axis MIN+MAX NC active, 2 phase-incompatible GPIO/IRQ event in axis update, 3 unexpected active endstop GPIO, 4 phase-incompatible late IRQ in final CCR commit, 5 NC release without >=3 AS5600 counts of verified away travel. Limit mask bits: 0x01 R_MAX, 0x02 R_MIN, 0x04 L_MIN, 0x08 L_MAX.
- **Acceptance:** GitHub source change plus static check only. No cross-compilation, target flash or physical verification. Keep the robot on its stand and independent motor power cutoff. First with motor power off, check NC inputs are stable and map correctly; then, if safe, ONE Select scan with watch vars above. If the error repeats, use the sticky first-fault snapshot to decide whether edge filtering, NC wiring, switch mechanical bounce or a phase-handling defect is actually supported. Do not weaken EXTI stop based only on RAW proximity.


## M7-S07F — Center overshoot reversal and isolated right R_MAX AS5600 spike (2026-10-22; CODED / NOT BENCH PASS)

- **User measurements from three Select attempts:** all report `steer_cal_result=7`, motion fault on RIGHT (`steer_cal_motion_fault_side=2`), reason1 wrong-sign encoder delta. Two snapshots show RIGHT stage5 (`TO_CENTER`) at RAW3385/delta−7/PWM85 and RAW3382/delta−8/PWM85, after crossing fixed RIGHT CENTER=3398 while still physically traveling downward. The third shows RIGHT stage4 (`EXIT_MAX`) at RAW3690/delta+6/PWM100, own R_MAX limit mask bit 0x01. `steer_cal_motion_fault_raw` is the exact fault sample; `debug_as5600_right_raw` may be later due continuing live polling. User reports transient 3690–3694 near MAX followed by return to smaller RAW, and considers earlier measured 3680 more reproducible. **Do not replace calibrated RIGHT MAX reference 3680 with transient 3690/3694.** There is no physical confirmation of true endstop release position from these screenshots alone.
- **Cause for stage5 failures supported by source:** when RIGHT crosses 3398 it changes desired DIR from DIR0 (RAW decreasing) to DIR1 (RAW increasing) on the next iteration with no center-specific coasting delay. The previous motor travel can remain negative for several frames; the correct-sign watchdog then reports wrong-way against already-applied opposite DIR. This is distinct from the stage4 near-limit spike.
- **New branch:** `feature/m7-s07f-center-reversal-noise-guard`, based on S07E. Add per-axis `last_nonzero_dir0`, center reverse dwell and AS5600 quiet-window before any corrective motor polarity change during `TO_CENTER`. Uses already separately calibrated LEFT/RIGHT wait values (LEFT 150ms +60ms quiet, RIGHT 220ms +100ms quiet, with bounded software clamps). Center correction is bounded to <=4 polarity changes; no active braking assumed. Limits, AS5600 quality, stage/global timeouts, per-motor PWM caps, fixed center and RAM endpoint commit rules preserved.
- **Transient noise guard near R_MAX:** A single >5-count wrong-sign delta after a powered command immediately results in CCR=0 and a **bounded <=220ms sensor-verification hold**. No further motor power while holding. Only a subsequent >=2-count RAW movement in the previously commanded safe direction releases the hold; if a second opposite-sign jump occurs, the direction does not recover within 220ms, or another wrong-sign event occurs again in that stage, abort code7. **At most one guarded recovery per motor per stage**; do not disable wrong-way or own NC endstop protections. This reduces false abort risk for a single brief glitch; it does NOT assert the hardware sign is correct or make contact overshoot harmless.
- **New Live Expressions:** `steer_cal_right_center_reverse_wait`, `steer_cal_right_center_reverse_count`, `steer_cal_right_center_reverse_elapsed_ms`, `steer_cal_right_noise_hold`, `steer_cal_right_noise_hold_count`, and equivalent LEFT values. Existing sticky `steer_cal_motion_fault_side/reason/stage/raw/delta/pwm/limit_mask` continue to diagnose actual unsafe direction.
- **Safety and acceptance:** No change to `steer_cal_right_max_runtime` default 3680, no increase in RIGHT PWM beyond 100 CCR counts, no NC interrupt bypass, no direct flash writes. After any new calibration the user must validate the learned min/max against repeatable physical switch positions before accepting as mechanically accurate: one Select run cannot itself prove encoder noise vs contact coast separation. STOP, PS2 loss, simultaneous NC states, I2C/sensor failures remain fail-closed. Source structural tests only; **no compiler, flash or hardware test by assistant**. Avoid repeated Select trials with steering motor power until right-side physical travel and switch recovery can be safely verified on a suspended rig with hardware cutoff.


## M7-S07G — Fix CAL noise-hold deadlock at RIGHT MAX (2026-10-22; CODED / HARDWARE NOT TESTED)

- **User's observed problem:** during automatic Select homing the RIGHT axis cannot leave R_MAX. Screenshot Live Expressions shows `steer_cal_result=7`, `steer_cal_motion_fault_side=2`, `steer_cal_motion_fault_reason=1`, `steer_cal_motion_fault_stage=4` (EXIT_MAX), `steer_cal_motion_fault_raw=3694`, `steer_cal_motion_fault_delta=0`, `steer_cal_motion_fault_pwm=0`, `steer_cal_motion_fault_limit_mask=0x01` (R_MAX input), `steer_cal_right_noise_hold=1`, `steer_cal_right_noise_hold_count=1`. Live RIGHT RAW ~3695. The user also wrote a contact onset at “3480” and deep push at “3496” (in conflict with 3695 on the screenshot and previously observed MAX=3680); **do not assume which values are correct** or revise RIGHT MAX endpoint yet. Ask for the correctly observed mechanically actuated R_MAX RAW with power disconnected before physical trials.
- **Confirmed source deadlock:** the S07F `noise_hold` branch kept CCR=0 and only exited if `movement <= -2` (for RIGHT moving away from MAX) in a new sample. A stationary gear pressed into a limit cannot spontaneously reduce RAW with PWM=0. The exact observed `delta=0/PWM=0/noise_hold=1` therefore caused a guaranteed 220ms hold timeout code7/reason1 even when the electrical direction may have been correct. This is **a software deadlock**, not evidence of insufficient motor torque.
- **Code branch:** `feature/m7-s07g-noise-hold-unlock` extends S07F. After a single >5-count wrong-sign frame, zero PWM immediately and wait for both minimum 80ms OFF time and 60ms AS5600-quiet time, with per-step |Δ|<=1 AND cumulative quiet drift <=2 raw counts. Fail if a further >5-count wrong-sign frame appears during the OFF hold, if the RAW doesn't settle within 220ms (new motion fault reason3 = noisy/unsettled during motor-off hold), or if a further strong wrong-sign frame appears after recovering in this stage (one recovery at most).
- **Controlled recovery:** After the quiet condition, the state releases `noise_hold` but outputs PWM=0 for one additional frame. On the NEXT iteration, fresh I2C quality, limit/IRQ/stage checks run; only the already established safe escape direction may be energized. An explicit atomic CCR-write-stage direction interlock now enforces `EXIT_MAX/PRE_EXIT_MAX => DIR0`, `EXIT_MIN => DIR1`, `SEEK_MIN => DIR0`, `SEEK_MAX => DIR1` when PWM>0. If R_MAX remains active, DIR0 is allowed only as the bounded calibrated escape, never further toward pressed R_MAX. Existing <=1s escape, per-motor stall, hard NC EXTI cutoff, RF/STOP gating, and max RIGHT CCR100 remain.
- **Live debug new:** `steer_cal_left_noise_unlock_count`, `steer_cal_right_noise_unlock_count`; existing `steer_cal_right_noise_hold`, `steer_cal_right_noise_hold_count`, `steer_cal_motion_fault_reason`, `steer_cal_motion_fault_raw/delta/pwm/limit_mask` remain. `motion_fault_reason=1` indicates persistent wrong-direction movement, `2` no directional progress, `3` sensor did not stabilize during the OFF hold. The previous S07F reason1 after OFF-hold delta0 conflated a timeout with wrong direction.
- **Validation & hazard:** GitHub source committed and structural checks only, not cross-compiled or tested with actual motor/STM32. DO NOT rearm Select while the actual contact onset RAW is in dispute or RIGHT remains mechanically overpressed. With motor driver power removed, confirm the R_MAX NC state and its actual RAW on approach; check driver direction toward CENTER can back away, limits stable. Physical test only on suspended rig with hardware cutoff and short monitored attempts; if switch damaged, gearbox jammed, sensor invalid or direction wiring wrong, it must stay stopped; code does not guarantee escape from any unsafe condition. Calibrated CENTER and default RIGHT MAX remain unchanged pending grounded contact values.


## M7-S07H — CENTER capture and R1 deadband per axis (2026-10-22; CODED, NOT YET BENCH PASS)

- **Evidence:** screenshot on S07G after about three trials: `steer_cal_result=7`, `steer_cal_last_run_result=7`, `steer_cal_motion_fault_side=2` RIGHT, `steer_cal_motion_fault_reason=2` (no directional progress), `steer_cal_motion_fault_raw=3391`, `steer_cal_motion_fault_pwm=0`, `steer_cal_right_stage=5` TO_CENTER, `steer_cal_left_stage=5` TO_CENTER, `steer_cal_right_center_reverse_count=4`, last observed RIGHT RAW3380 and LEFT RAW1617. RIGHT CENTER remains fixed 3398; error at fault RAW3391 was +7. The calibration framework deliberately stops both motor channels after an axis reports a systemic scan fault; LEFT stopping mid-way does NOT by itself identify a LEFT fault. The user reported R1 continued correcting even very small CENTER errors.
- **Root cause supported by source:** CENTER arrival required ±5 RAW for three iterations for both Select and R1. An unbraked motor with backlash/coast crosses the fixed center and triggers repeated reversals; the right axis entered four reversal corrections and eventually reported no directional progress. This is a controller deadband/hunting issue, not proof that right PWM needs increasing. No mechanical endpoint or CENTER RAW values are changed.
- **S07H fix:** New `steer_cal_left_center_tol_raw=15`, `steer_cal_right_center_tol_raw=20` (individual clamps 8..30). When an axis reaches its own accepted band, its PWM is held at 0 until RAW stays quiet for >=120ms, with measured per-loop |delta|<=1 RAW; if it drifts outside band it resumes guarded correction subject to existing timeouts and directional checks. Save the accepted RAW in `steer_cal_left_center_accepted_raw/right_center_accepted_raw`; stage DONE axes continue reporting AS5600 health, limit bits and final CENTER envelope while waiting for partner. If drift outside tolerance later occurs, the scan aborts (result8) rather than falsely committing all four MIN/MAX endpoints. Stage/global timeouts, four-limit EXTI cutoff, and scan completion policy are unchanged.
- **R1 improvement:** New `steer_pos_left_center_tol_raw=15` and `steer_pos_right_center_tol_raw=20`, individually clamped 8..30. On an R1 press where an axis is already within its own CENTER band, it returns CCR=0 and marks locally arrived after stable samples instead of applying power and hunting. **R2 MIN continues using original ±5 RAW target tolerance; MAX/MIN calibrated references and direct D-pad/RX soft margins are untouched.**
- **Live Expressions:** `steer_cal_left_center_error/right_center_error`, `steer_cal_left_center_capturing/right_center_capturing`, `steer_cal_left_center_accepted_raw/right_center_accepted_raw`, `steer_cal_left_center_tol_raw/right_center_tol_raw`, `steer_pos_left_center_tol_raw/right_center_tol_raw`, `steer_cal_left_stage/right_stage`, `steer_cal_last_run_result`, `steer_cal_left_fault/right_fault`, `steer_cal_motion_fault_side/reason`. Calibrated CENTER values remain LEFT1857 / RIGHT3398. Users may reduce an axis's center tolerance after observing reproducible low-coast behavior; do not claim strict ±5 mechanical accuracy if using ±15 or ±20 acceptance.
- **Verification:** committed GitHub source, structural/decision-case review but no STM32CubeIDE compiler available, not flashed or verified in physical robot; physical PASS pending. Test first with motor supply OFF; then on suspended setup with real supply cutoff. Do not keep repeating automatic Select with motor power if abnormal NC or wrong direction occurs.


## M7-S08 — Independent R1 ±5 RAW fine CENTER pulses (2026-10-22; CODED / HARDWARE PENDING)

- **User acceptance:** Keep SELECT's independently successful MIN/MAX calibration and its existing generous CENTER completion bands. Give PS2 **R1** a separate two-stage mechanism that actively corrects both steering gearboxes to within **±5 AS5600 RAW** rather than silently treating ±15 LEFT / ±20 RIGHT as already centered. Do not re-learn CENTER. R2 must remain independently targeted to MIN, not altered by R1 refinement.
- **Source branch:** `feature/m7-s08-r1-fine-center` extends `feature/m7-s07h-center-capture`, touching `Core/Src/main.c` and this milestone only. Fixed CENTER targets stay LEFT 1857 and RIGHT 3398. Select uses its original `steer_cal_left_center_tol_raw=15` / `steer_cal_right_center_tol_raw=20` quiet-capture path, with runtime MIN/MAX calibration, motor stage/IRQ/AS5600 checking, and RAM-only endpoint commit unchanged.
- **R1 coarse/fine:** from >35 counts off CENTER, retain existing R1 coarse position control and independent left/right PWM caps. At <=35 counts, stop PWM and enter nonblocking `SETTLE` (phase 1) to let coasting and mechanical backlash finish; wait >=200ms OFF and >=100ms sensor quiet with per-frame |delta|<=1 RAW and total quiet drift <=2. If the resting value is within the axis's R1 acceptance tolerance, capture and complete at <=±5 only after >=120ms quiet. Otherwise, schedule a bounded **per-axis pulse** toward CENTER, using its own polarity and its own PWM/timing; stop PWM when entering ±5, crossing the target, or reaching pulse duration. Return to SETTLE before another pulse, never reverse while PWM is live.
- **Tunables, all independent:** `steer_pos_left_center_tol_raw=5`, `steer_pos_right_center_tol_raw=5` (both clamped 3..5), `steer_pos_left_fine_pwm=175`, `steer_pos_right_fine_pwm=85` CCR compare counts; fine PWM capped by the existing R1 per-axis maximum plus hard safe ceiling 300 LEFT / 100 RIGHT. Pulse durations `steer_pos_left_fine_pulse_ms=30`, `steer_pos_right_fine_pulse_ms=40`, each clamped to 12..60ms. Maximum 8 pulses per axis; R1 total timeout bounded at 9s (R2 retains 5s). **Values are starting points only, not hardware-tested**, and an underpowered or overreactive axis is explicitly reported as a failure, not artificially declared within tolerance.
- **Independent completion and stop:** `steer_pos_left_fine_phase`/`right_fine_phase` (0 coarse, 1 settle, 2 pulse, 3 completed, 4 local fault); `steer_pos_left_fine_pulses`/`right_fine_pulses` count commanded trims; `steer_pos_left_fine_error`/`right_fine_error` show signed RAW target error; `steer_pos_left_center_final_raw`/`right_center_final_raw` store actual samples upon each successful fine capture (0 until reached). `steer_pos_left_fine_fault`/`right_fine_fault`: 1 pulse budget, 2 exceeded 90-count fine envelope, 3 disabled PWM, 4 wrong direction while pulsing, 5 invalid fine phase. Axis `steer_pos_left_result/right_result=10` means fine position not achieved; legacy `steer_pos_result=8` marks a run with an axis error. Only axis that faults is stopped locally unless systemic PS2/STOP/arbitration failure occurs. No guarantee of persistent ±5 RAW accuracy under future external load.
- **Existing safety paths unchanged:** asynchronous NC EXTI cuts own CCR immediately; atomically checked GPIO and late EXTI before every actual TIM12/TIM14 CCR write; AS5600 magnet/I2C validity, RAW envelope/jump, STOP > PS2 > Voice > Idle, L1/L2 spin, direct D-pad/RX margin, R1/R2 exclusivity, wheel PI, ramp, logger and Voice remain unchanged. No autonomous calibration run, no flash writes, no repeated recovery beyond 8 pulses. On R1 near CENTER only the motor outside ±5 should receive pulses; a motor already at CENTER keeps PWM zero after rest confirmation.
- **Verification status:** GitHub changes and static source consistency reviews only, not compiled in STM32CubeIDE, not flashed or tested on hardware by assistant. Before motor power: verify current NC limits, both magnet AS5600 RAW and correct PWM directions. Then on supported suspended chassis with independent hardware cutoff, start R1 from modest near-center offsets before distant travel. Observe requested and actual CCR, result, fine phase, pulse counts and final RAW; if result10/8 occurs, inspect per-axis fault before changing pulse duration/strength. PASS only when measured final RAW after motors stop is within each axis's ±5 target and no unexpected NC trip or STOP occurs.


## M7-S09 — Opposed D-pad / right-stick RX steering kinematics (2026-10-22; CODED / HARDWARE PENDING)

- **User report:** after M7-S08 R1 fine trim, six Select scans gave ~five successful runs and one interrupted run. The successful screenshot has `steer_cal_result=2`, both stages 6, LEFT RAW1856 / RIGHT3391. Failed screenshot has `steer_cal_result=6`, `steer_cal_limit_fault_side=2`, `steer_cal_limit_fault_reason=4`, `steer_cal_limit_fault_stage=5`, `steer_cal_limit_fault_irq=0x01` (R_MAX), `steer_cal_limit_fault_gpio=0`, fault RAW3659; RIGHT was returning to center. This indicates an unexpected right MAX EXTI recorded late while no GPIO was asserted at the later snapshot. **It does not establish contact bounce vs wiring noise or justify disabling EXTI.** M7-S09 deliberately does not change Select fault handling, R1 fine trim, R2, physical endstop logic or encoder-calibrated endpoints; record a separate fault investigation if this persists.
- **Requested steering map:** PS2 D-pad LEFT or right-stick RX left (`PS2_Pad.RX < 118`) commands **LEFT -> its MIN** and **RIGHT -> its MAX**. D-pad RIGHT or RX right (`RX > 138`) commands **LEFT -> MAX**, **RIGHT -> MIN**. D-pad has priority over RX. Release => both PWM zero. D-pad Left+Right simultaneous remains input conflict; reversing directly without passing through neutral remains blocked. LY retains independent wheel-drive control and is NOT repurposed.
- **Root cause:** `Steering_ManualUpdate()` previously interpreted a single `command` sign as physical MIN/MAX for BOTH axes. `Steering_ManualAxisUpdate`, the initial NC contacts, EXTI expected-edge handling, final raw GPIO masks, and right motor GPIO direction were therefore all assigned to the same target. Changing only right DIR would have been unsafe because other right-side checks would still assume the old target.
- **Code:** `feature/m7-s09-opposed-dpad-rx-steering` forked from `feature/m7-s08-r1-fine-center`. Define `left_direction=command`, `right_direction=-command` only in the manual D-pad/RX path, and consistently use each physical axis's own direction to select appropriate target soft limit, initial NC handling, the conditional R_MAX short-escape gate, per-side expected EXTI, last-millisecond GPIO recheck and GPIO DIR. LEFT MIN uses DIR0 with increasing RAW, RIGHT MAX DIR1 with increasing RAW. LEFT MAX DIR1 with decreasing RAW, RIGHT MIN DIR0 with decreasing RAW. Each axis still stops independently.
- **Safety:** D-pad/RX stop **before** the mechanical NC at `steer_manual_soft_margin_raw` default 40 counts (runtime clamp 30..120), not at the full physical MIN/MAX by default. Default (pre-runtime-recalibration) targets are LEFT MIN 2319-40=2279 / RIGHT MAX 3680-40=3640 for LEFT input; LEFT MAX 1391+40=1431 / RIGHT MIN 2934+40=2974 for RIGHT input. These move with Select's runtime measured MIN/MAX. The 40-count margin isn't experimentally proven a safe braking distance for either actuator. Left/right PWM still separately configured: D-pad 300/100, RX proportional in 175..300 LEFT / 50..100 RIGHT compare ticks, ARR999. Limit EXTI cuts affected channel immediately; unexpected contact or wrong encoder sign stops affected motor. If one side hits its soft target, the other may continue. R_MAX departure from an asserted NC remains bounded by its existing opt-in/one-second escape logic; no bypass or automatic restart.
- **Live Expressions:** `steer_manual_left_requested_direction`, `steer_manual_right_requested_direction` (-1 own MIN, +1 own MAX), `steer_manual_left_soft_target/right_soft_target`, `steer_manual_left_soft_remaining/right_soft_remaining`, `steer_manual_left_state/right_state`, `steer_manual_left_result/right_result`, `steer_manual_left_pwm/right_pwm`, `steer_manual_block_reason`, `steer_manual_neutral_required`, and `PS2_Pad.RX`. `debug_ps2_steer_direction` continues to represent LEFT's requested sense; `debug_ps2_steer_left_pwm/right_pwm` are requests, not proof both channels energized.
- **Verification:** GitHub source committed; static mapping and branch-by-branch safety-path consistency checks only. No CubeIDE cross-build, flashing or physical trial by assistant. Bench test with driver power disconnected confirms changing requested directions as expected; actual movement test requires suspended chassis and physical motor-supply cutoff, observing each axis separately. If 40 counts do not prevent limit contact, stop testing and increase soft margin only after measuring inertia. A controller orientation reversal while input held must require neutral before renewed motion.


## M7-S10 — LEFT independent soft clearance, RIGHT coast-safe new manual steering stroke (2026-10-22; CODED / NOT HARDWARE-PASS)

- **Reported after S09 opposed D-pad/RX steering:** LEFT still mechanically pushes too deeply into its own NC limit despite the shared 40 RAW software threshold. RIGHT, starting near R_MAX with its own R_MAX NC not yet pressed, briefly moves further toward MAX after the user requests direction toward R_MIN, may touch R_MAX, and only on a later command moves normally toward MIN. These are user-observed hardware effects; **do not claim quiescent motor inertia has been independently proven as cause**, since motor-driver direction/polarity, residual coasting, or electrical/mechanical disturbances could also contribute. Confirm on hardware using new snapshots.
- **Changed per-axis soft margins:** shared `steer_manual_soft_margin_raw=40` was replaced by `steer_manual_left_soft_margin_raw=100` (effective clamp 60..180 RAW) and `steer_manual_right_soft_margin_raw=40` (effective clamp 30..120). Both are Live Expressions tunable and use runtime Select-learned endpoints independently. Based on default MIN/MAX: LEFT MIN stops at RAW2219 (2319-100) and LEFT MAX at RAW1491 (1391+100); RIGHT MAX stops at RAW3640 (3680-40), RIGHT MIN at RAW2974 (2934+40). PWM taper window increased from 80 to 100 RAW BEFORE each soft boundary, per-motor torque floors and PWM caps remain unchanged (left D-pad300/trim floor175, right D-pad100/trim floor50 compare ticks). **CCR0 is not active braking, no certified stop margin is implied**; if LEFT still reaches its switch, stop tests and measure actual momentum before further tuning.
- **Right reversal hypothesis and guarded fix:** a previous opposite manual stroke can be released and a new one accepted while mechanical rotation persists, because earlier code required only an input-neutral frame, with no actual AS5600 stationary verification. S10 starts each new manual side at `STEER_MANUAL_SETTLING=5` with **PWM=0**, until its own min off duration LEFT170ms / RIGHT260ms and >=100ms quiet; quiet checks both per-loop magnitude <=1 and cumulative drift <=2 RAW. A settle longer than 850ms fails that motor with result14 instead of applying PWM to a moving actuator. On successful settle, motor transitions to MOVING but output remains 0 for another frame, so a new command can never immediately power a still-coasting motor. Existing independent NC/EXTI protection and wrong-direction detection after drive remain active. **A side already sitting on the opposite limit retains the existing constrained one-second ESCAPE exception**; the new pre-drive settle applies to normal no-limit manual starts, not that exception.
- **Remaining behavior:** PS2 D-pad LEFT/RX left -> LEFT MIN/RIGHT MAX; RIGHT/RX right -> LEFT MAX/RIGHT MIN. Both travel independently to separate software stops. On an NC activation during settling, that side faults and gets no automated re-drive from the held input; release controller to neutral. Individual STOP/PS2/voice priorities and neutral-required after fault remain in force. Existing R1 ±5 fine center, R2, Select automatic calibration and M6 wheel controller/Voice untouched.
- **RIGHT verification variables:** `steer_manual_right_requested_direction` (-1 own MIN, +1 own MAX), `steer_manual_right_state` (5 settling; 1 moving; 2 escape; 3 done; 4 fault), `steer_manual_right_pwm` (actual command), `steer_manual_right_start_raw` (sensor at new command), `steer_manual_right_settle_max_raw` (peak RAW recorded with PWM off), `steer_manual_right_settle_raw` and `steer_manual_right_settle_elapsed_ms`, `steer_manual_right_first_drive_raw` (first fresh powered command sample), `steer_manual_right_result` (14=unable to settle,12=actual wrong-sign observed,11=soft boundary,3=actual NC). Left `steer_manual_left_settle_raw/elapsed_ms`, `steer_manual_left_soft_target`, and `steer_manual_left_stop_raw/limit_mask/result` help characterize left soft stop and physical overrun.
- **Acceptance:** verify D-pad directions and NC polarity with motor power disconnected; for actual movement start at mid-travel on a supported chassis with real independent motor-power cutoff, measure each motor's stopping distance; never force an already overpressed limit. To examine right unexpected R_MAX travel, check whether `steer_manual_right_settle_max_raw` rose above `steer_manual_right_start_raw` while actual right PWM stayed 0, then compare `right_first_drive_raw` and encoder trend once commanded DIR0. Do not disable the endstop or assume firmware can prevent physical coasting after CCR0. GitHub source modified and subjected to static checks; **not built with STM32CubeIDE or flashed/tested by assistant**, hardware PASS pending.


## M7-S11 — INCIDENT steering safety quarantine (2026-10-22; CODED / DO NOT MOTOR-BENCH YET)

- **High-severity user report:** Steering RIGHT runs unpredictably toward MIN or MAX when PS2 joystick is used to drive the four wheel motors forward. It has overrun mechanical NC travel while held joystick continues to command, stopping only on input release. During D-pad/steering joystick hold, RIGHT reaches R_MAX although LEFT generally stays away from its switch. This is an **unresolved hazardous motion**. Immediately remove motor power, suspend powered trials and check for damaged limit switches, wiring, mechanical overrun and driver fault. Firmware alone cannot guarantee an emergency stop; independent hardware power/driver-enable E-stop and limit interlock are needed before renewed motion.
- **Confirmed source defect:** `Steering_ManualRequestDirection()` in S10 classified any `PS2_Pad.RX` offset beyond ±10 as a steering request even when `PS2_Pad.LY` was moving the four drive wheels. Existing wheel-motion check was allowed to be bypassed by `steer_manual_allow_wheel_motion=1`, leaving an unintended path. This gives a supported cause for unexpected RIGHT steering requests, but does **not** independently explain how hardware overran switches. That remains to be isolated with motor power OFF.
- **Conservative branch** `feature/m7-s11-steering-safety-quarantine` from S10: `steer_safety_motion_permit=0` **default** blocks every steering PWM software owner in the main loop (manual D-pad/RX, R1/R2, SELECT and M7-S02 test pulses); steering compare TIM12 CH2 and TIM14 CH1 are written 0. No automatic reenable when an old PS2 button remains held. Do NOT set the permit to 1 with motor power connected for exploratory testing; first physically verify switch NC polarity, DIR/power stage, AS5600 health and independent cutoff. Wheels may still be handled by the preexisting wheel-control module, but any powered wheel tests also require physical drive safety due incident severity.
- **Separate RX opt-in default OFF:** `steer_manual_rx_enable=0`. D-pad direction commands, when the entire steering safety permit is later evaluated on safe hardware, remain as S09: D-pad Left => LEFT toward MIN, RIGHT toward MAX, and vice versa. RX no longer generates a motor command merely due unexplained sensor axis deviations. Any LY non-neutral or PS2 Up/Down input now suppresses manual steering request in code, and the active/manual branch enforces both LY neutral and `Steering_PositionWheelsStopped()!=0` regardless of the older wheel-motion bypass variable. Input conflict/priority guards remain. For proof without energizing motors, inspect live `PS2_Pad.LY`, `PS2_Pad.RX`, `debug_ps2_rx_value`, `steer_manual_left_requested_direction/right_requested_direction`, and `steer_manual_right_pwm` while manipulating PS2; `PS2_ObserveNewMapping` reports decoded RX *potential* even when steering actuation is inhibited, so diagnostic request is not actual PWM.
- **Cross-mode NC lockout:** ANY limit NC rising EXTI sets `steer_safety_trip_latched=1`, records `steer_safety_trip_mask` (R_MAX=1, R_MIN=2, L_MIN=4, L_MAX=8), and immediately commands **BOTH steering CCRs=0** independently of which motion service is active. Main loop also latches any GPIO-level NC assertion even if EXTI edge was missed. Once tripped, main loop permanently inhibits all steering software modes until a deliberate system reset/bench analysis; no PS2 button can clear it automatically. `steer_safety_trip_reason=1` EXTI or `2` GPIO level. Does **not** guarantee motor is disconnected from supply or stop physical momentum after CCR0.
- **Sensor hard-envelope fail-closed:** when the manual software motion permit is enabled, read LEFT/RIGHT AS5600 via validated sensor helper on every control loop, and latch `steer_safety_trip_reason=3` for invalid sensor and `4` for RAW beyond 8 counts of calibrated hard MIN/MAX (RIGHT MAX3680 +8=3688, RIGHT MIN2934 -8=2926 using default runtime calibration; LEFT MIN2319 +8=2327, LEFT MAX1391 -8=1383). Store `steer_safety_trip_left_raw/right_raw`. These are **additional software defense layers**, not substitute for a hardware rated protective stop, and rely on sensor, MCU, timer, wiring and power-stage correctness. Ordinary SELECT homing deliberately touches NC and will now lock out under this incident quarantine; don't try to make calibration pass by bypassing this rule.
- **Neutral restart:** after global permit transitions from disabled to enabled, the software requires a full neutral PS2 packet before processing any steering input, and does not re-enable PWM in that same cycle. `steer_safety_neutral_required` and `steer_safety_neutral_pass_count` expose the status. A latched NC/sensor safety trip cannot be auto-cleared by neutral input.
- **Verification:** GitHub code and static consistency review only. Neither compiler, flash, target instrumentation nor external safety circuit test performed here; **not SAFE/PASS to power motors merely by flashing this branch**. With motors disconnected, check live PS2 LY/RX for independent control, each NC contact raw GPIO transitions using `debug_limit_raw_mask`, EN/DIR motor-driver lines for short/miswire, and physically inspect damaged contact. Fit physical independent E-stop that removes driver enable/motor supply and limits that interlock direction mechanically/electrically. Only after independent hardware checks and a documented safe bench process should any protected powered tests be considered.

- **IMPORTANT S11 hard lock:** `STEER_SAFETY_INCIDENT_LOCKOUT=1` is a compile-time lockdown. Setting `steer_safety_motion_permit=1` in Live Expressions cannot energize steering while it remains 1. This incident build is **diagnostic and power-inhibited**, not a new motion-test build. Reconsider compilation gate only after independent hardware NC/driver-E-stop inspection and a safe test plan. Early EXTI can fire after MX_GPIO_Init and before TIM12/TIM14 are initialized: `steer_safety_pwm_initialized` prevents ISR dereferencing those timer handles until both PWM channels have started at CCR0. Do not interpret static-source checks as a certified protective stop.


## M7-S11 AUDIT — incident quarantine plus wheel-trip containment (2026-10-22; CODE ONLY / DO NOT POWER MOTORS)

- Branch `fix/m7-s11-audited-incident-quarantine` is based on `feature/m7-s11-steering-safety-quarantine` and preserves the original S10/S11 branches. Scope: controlled source audit and diagnostics after an incident of RIGHT steering motion beyond a mechanical limit. **No firmware safety certification, CubeIDE build, flashing, or hardware PASS.**
- Keep `STEER_SAFETY_INCIDENT_LOCKOUT=1` at compile time, so steering cannot be re-enabled via Live Expressions. Preserve the Quarantine global all-owners TIM12/TIM14 cutoff on NC EXTI and power-off diagnosis. Explicitly default RIGHT R_MAX software escape to disabled.
- Carry over the stronger RX request isolation from the parallel S11 emergency branch: LY wheel drive / D-pad Up/Down always reject any steering request; `steer_manual_rx_enable=0` by default; optional RX (still blocked by compile-time lock) requires minimum 35-count deadzone, default 48, and 150ms held deflection; `steer_manual_rx_rejected_wheel_count` records crosstalk during LY wheel input.
- NEW audit fix: `steer_safety_trip_latched` now also clears four wheel motors via `Wheel_EmergencyStop()` after arbitration, after wheel update, and after live NC sample. A whole-vehicle software STOP must not leave LY wheel output running during a steering interlock trip. This is a main-loop fallback, NOT a guaranteed hard real-time disconnect.
- Remains deliberately **non-operational for powered steering**. Before ANY future powered movement, physically verify limit NC wiring/EXTI, contact integrity after overtravel, correct PWM/DIR output, AS5600 values vs actual shaft, driver behavior at 0% command, and independent motor-supply emergency cutoff. The driver ENA/STATUS pad must not be assumed to provide safety-rated E-stop. Diagnostic check allowed only with all motor power physically disconnected; read PS2_Pad LY/RX, steering requests, trip mask/reason, and the RX rejected-wheel counter.
- Do not merge this diagnostic branch into a powered steering release or remove the compile-time lock until separate hardware commissioning and fully measured safety stop-distance criteria. Software source comparisons alone cannot explain or certify the physical overrun.


## M7-S11 Debug Watch retention (2026-10-22; CODED / DEBUG BUILD & HARDWARE NOT VERIFIED)

- Debugger observation: in S11 incident-lockout firmware, `steer_safety_trip_latched` evaluated as zero but `steer_safety_motion_permit` and numerous earlier `steer_cal_*` / `steer_manual_*` Live Expressions returned “Failed to evaluate expression.” GitHub sources still declare these globals; the selected `DEBUG` configuration uses `-g3`, but a compiled-out motion branch can leave otherwise-unreferenced volatile symbols eligible for removal. This diagnosis is **plausible, not yet proven against the user's actual ELF symbol table**.
- Branch `fix/m7-s11-debug-watch-retention` derived from `fix/m7-s11-audited-incident-quarantine`. Only add a `#ifdef DEBUG` function that performs one-time nonzero checks on 271 pre-existing `volatile` globals with `steer_cal_*`, `steer_manual_*`, `steer_pos_*`, `steer_safety_*`, and `debug_as5600_*` prefixes. Invoked exactly once after application initialization and before the main loop; the reads create link-time references so debug symbols should remain visible. `steer_debug_watch_boot_nonzero_count` is a boot anchor only, **not a live safety diagnostic**.
- Keep `STEER_SAFETY_INCIDENT_LOCKOUT=1` and all previous STOP, wheel, EXTI, R1/R2, Select, PS2 and Voice behavior unchanged. NO manual arming, no PWM testing, no hardware clearance. Rebuild the Debug ELF with engine power physically disconnected and check `steer_safety_motion_permit`, `steer_pos_enable`, `steer_manual_enable`, `steer_cal_limit_fault_side` in Live Expressions.
- The user's local `.cproject` and `.settings` were modified; verify locally selected build configuration is `Debug` and do not overwrite local changes. Static source check and a separate native-GCC section-GC experiment support the technique, but neither compiles the full STM32 target firmware. Do not classify this milestone as hardware PASS.


## M7-S12 — PS2 full-input observability and LY-forward isolation (2026-10-22; CODED / UNPOWERED DIAGNOSTIC ONLY)

- Branch `fix/m7-s12-ps2-input-forward-diagnostics` derived from S11 debug-watch retention; **all existing operational PS2 button handlers and M6 WheelControl remain present**. The 16 decoded PS2 digital buttons are automatically observable at `debug_ps2_button_mask`, rising bits at `debug_ps2_button_rising_mask`, historical seen bits at `debug_ps2_button_seen_mask`, and edge events counted by `debug_ps2_button_press_edges`. Bit order is SELECT, L3, R3, START, UP, RIGHT, DOWN, LEFT, L2, R2, L1, R1, TRIANGLE, CIRCLE, CROSS, SQUARE.
- Observation is ON by default (`debug_ps2_auto_observe_enable=1`). Read-only request `debug_ps2_steer_direction` no longer reports RX/D-pad steering while LY/UP/DOWN wheel movement is requested; the separate button mask still exposes every press. This prevents confusing UI *requests* with real applied steering PWM.
- Separate LY-forward and D-pad-UP input counts, RX offset excursions, and post-control-loop TIM14_CH1 CCR/PF10 DIR register/GPIO snapshots. Fields: `debug_ps2_ly_forward_frames`, `debug_ps2_dpad_up_frames`, `debug_ps2_ly_rx_non_neutral_frames`, `debug_ps2_ly_rx_max_abs_offset`, `debug_ps2_ly_right_ccr_nonzero_frames`, `debug_ps2_dpad_up_right_ccr_nonzero_frames`, `debug_ps2_ly_right_dir_change_count`, `debug_ps2_dpad_up_right_dir_change_count`, `debug_ps2_ly_right_as5600_raw`, `debug_ps2_ly_right_as5600_sample_ms`. **CCR=0 is not physical driver voltage or electrical power-off proof.**
- `debug_steer_auto_as5600_idle_observe=1` automatically enables the existing bounded 50ms, alternating-sensor idle telemetry. Keep `debug_as5600_poll_enable=0` because its heavyweight I2C probe is blocking and would delay WheelControl/PS2 processing; visibility does not require changing any motor enable, arm flag, or driving mode.
- **Incident lock stays ON:** `STEER_SAFETY_INCIDENT_LOCKOUT=1`, `steer_safety_motion_permit=0`, no automatic `steer_manual_enable`, `steer_pos_enable`, `steer_cal_arm`, or diagnostic motor pulse arming. Earlier M7 feature implementations remain in source but cannot power either steering motor in this investigation. Full actuator function cannot responsibly be re-enabled until physical overtravel/failure is diagnosed and an independently verified hardware power cutoff exists.
- Status: GitHub source modification and static checks only, **NOT CubeIDE-built, NOT flashed, NOT hardware-PASS**. Use only with all drive/steering motor power physically disconnected to compare joystick LY with D-pad UP inputs, TIM14 register and DIR. If physical RIGHT still moves with no steering PWM requested, investigate wiring/driver signals and hardware, not joystick threshold alone.


## M7-S12 — Preserve steering controls as locked shadow commands (2026-10-22; CODED / UNPOWERED ONLY)

- Branch `feature/m7-s12-steering-controls-preflight-locked` inherits `fix/m7-s12-ps2-input-forward-diagnostics`. All D-pad LEFT/RIGHT, RX, R1/R2 and Select legacy implementations and all four-wheel M6 behavior remain in firmware; the incident `STEER_SAFETY_INCIDENT_LOCKOUT=1` intentionally still disables steering *actuation* after the reported uncontrolled RIGHT limit overrun.
- Added autonomous, read-only shadow interpreter `PS2_DebugShadowSteeringCommands()` to verify directional and position button intent with NO motor power and NO changes to steering arm variables. `debug_steer_shadow_action`: 1 D-pad LEFT, 2 D-pad RIGHT, 3 RX LEFT, 4 RX RIGHT, 5 R1, 6 R2, 7 Select; 0 idle. `debug_steer_shadow_block_reason`: 2 wheel LY/Up/Down, 3 contradictory buttons, 4 system STOP, 5 NC latch, 6 spin, 7 RX disabled/pending; 0 no input-level conflict (NOT motor permit). `debug_steer_shadow_left_target/right_target` show corresponding S10 calibrated soft boundary / R1 CENTER / R2 MIN; Select scan has no single position target. RX simulation uses 48 RAW deadzone default and 150ms filter; the actual RX motor path is still DISARMED.
- Added separate counters for D-pad L/R, RX L/R, R1/R2 and Select request frames, along with wheel-forward blocked frames. Existing 16-button `debug_ps2_button_mask` remains active without Live Expressions writes. Diagnostic button decoding and motion authorization are intentionally distinct.
- Extra TIM12/TIM14 CCR zero call before applying an LY/Up/Down wheel command prevents leftover software steering demand between handlers. The existing final CCR0 fence, whole-vehicle trip latch and NC EXTI remain.
- **Not a motor-enabled restoration.** Before allowing any steering actuator to run, check independent physical E-stop/power contactor, RIGHT limit NC/EXTI after overtravel, actual PF9 PWM and PF10 DIR vs driver with LY drive, and stopping distance. With independent motor power disconnected, compare command action and CCR0 while moving PS2 buttons/joystick. Static source checks only; no STM32CubeIDE build, flash, or hardware PASS.


## M7-S13 — MCU steering output-pin quarantine (2026-10-22; SOURCE ONLY / MOTOR POWER OFF)

- Branch `fix/m7-s13-steering-pwm-pin-quarantine` derives from `feature/m7-s12-steering-controls-preflight-locked` after user's observation: disconnecting RIGHT motor power left `steer_safety_trip_latched=0`, `mask=0`, `reason=0`; reconnecting motor power resulted in physical RIGHT movement and `steer_safety_trip_latched=1`, `mask=2` (R_MIN NC), `reason=1` (R_MIN EXTI), while sampled LY/D-pad-UP nonzero-CCR counters remained zero. **Temporal order, actual PF9 waveform and actual driver input are unknown.** EXTI can occur from actual R_MIN actuation OR NC open/noise; screenshot alone does not prove firmware emitted an extra PWM pulse.
- The incident lock stays `STEER_SAFETY_INCIDENT_LOCKOUT=1`. Build intentionally does NOT call `HAL_TIM_PWM_Start` for TIM12/TIM14, disables their CC2/CC1 channel output and counters, and replaces PB15/PF9 timer-AF pins with GPIO push-pull LOW during application initialization. None of this is a safety-rated motor power disconnect: on MCU RESET/boot or with ground disturbances, those pins may still be undefined and the driver can misinterpret its own input. Independently disconnect actuator power for all analysis.
- One loop-time observer measures `steer_diag_right_pin_high`, `steer_diag_right_pin_mode` (1 means GPIO output), `steer_diag_right_timer_cc_enabled`, `steer_diag_right_timer_ccr`, `steer_diag_park_samples`, `steer_diag_park_violation_count`. Equivalent LEFT fields are retained. If a departure is sampled, restore GPIO LOW and latch `trip_reason=5` if no prior reason. Sampling every loop cannot capture all short glitches; a physical oscilloscope/logic-analyzer measurement at PF9 and at the driver PWM input is required if investigating spurious pulses. Do not attach a nonisolated probe ground to a power stage.
- All PS2 input observers, legacy steering command-shadow functions, M6 wheel control/PI+FF/voice/logger, AS5600 and NC telemetry remain. Actual steering motor functions **are not restored**: global motion lockout is still active, no `steer_manual_enable`, R1/R2/Select or RX motor actuation permitted. This branch is not a powered-test release.
- Gate for further work: With ALL motor supply physically OFF, build Debug, flash/control MCU alone, confirm PF9/PB15 are static low at board terminals, timer channels disabled and pin mode 1, check R_MIN NC continuity while physically open/closed with no motor power. Only a validated external emergency power disconnect and documented electrical verification may precede further powered investigation. Actual driver PWM/DIR mode reported correct by the user; do not overwrite this observation with an unverified DIP theory.
- Status: GitHub static changes only; no target compiler / full CubeIDE build, no waveform measurement, no motor-power test, no hardware PASS. Do not claim that this isolated firmware alone solves uncontrolled RIGHT rotation.


## M7-S13 — Hardware report: RIGHT reached R_MIN despite GPIO pin parking (2026-10-22, USER-REPORTED TEST / NOT PASS)

- User reports the RIGHT steering motor physically moved into and actuated the R_MIN switch during a trial with the S13 diagnostic firmware, after roughly **1 minute** continuous operation, versus roughly **20 seconds** in an earlier trial. The timings are approximate reports, **not an observed response-time measurement or proof of safety improvement**. The user explicitly confirmed that R_MIN was mechanically contacted; this is not merely a phantom EXTI.
- Image of STM32CubeIDE Live Expressions after the event: `steer_diag_right_pin_high=0`, `steer_diag_right_pin_mode=1` (GPIO output), `steer_diag_right_timer_cc_enabled=0`, `steer_diag_right_timer_ccr=0`, `steer_diag_park_samples=5864`, `steer_diag_park_violation_count=0`. Also `steer_safety_trip_latched=1`, `steer_safety_trip_mask=2` (R_MIN), `steer_safety_trip_reason=1` (EXTI), `debug_limit_r_min.raw=1`, `debug_limit_r_min.exti_rise_count=1`, and both `debug_ps2_ly_right_ccr_nonzero_frames=0` and `debug_ps2_dpad_up_right_ccr_nonzero_frames=0`.
- The pin state at the *post-event* sample does **not** establish the true PF9 voltage waveform at the time motion began, much less at the driver terminal IN1 relative to its local signal GND. A short glitch, common-ground offset, driver input/wiring fault or power-stage behavior may evade software loop sampling. Motor motion itself can actuate NC and create the EXTI trip. Neither the STM32 signal source nor driver fault is established.
- S13 firmware intentionally detached TIM14 from PF9 by parking PF9 GPIO LOW and disabling TIM14 CC output. Coupled with persistent uncontrolled physical motion, this substantially weakens the hypothesis that a *deliberate software TIM14 PWM command* is the whole explanation. It does not exclude electrical transients at either end of the wire.
- CC-SHBR12 manual identifies control terminal **IN1 (pin 3)** as PWM, **GND (pin 4)** as control ground, **IN2 (pin 5)** as DIR in PWM/DIR mode. User reports driver confirmed in PWM/DIR; do not revert to unsupported DIP-mode speculation. Manual warns of ground loops, noise and daisy-chained power supplies. Direct electrical checks should focus on MCU PF9, driver IN1 referenced to local signal GND, PF10/DIR, power return, right NC wiring and reset transients, using a safe qualified measurement setup.
- **Halt powered motor tests pending hardware diagnosis and an independent motor-supply emergency cutoff.** Do not use a held joystick release, software PWM=0, debugger latches, or a GPIO low as an independent safety-rated stop. With motor power disconnected, inspect wiring/continuity and validate steady logic without motor movement. A qualified technician may use isolated/differential measurement equipment to distinguish pin-level logic from driver-terminal disturbances. Do not energize a driver with floating/disconnected input merely to test it.
- Steering buttons D-pad L/R, RX, R1/R2 and SELECT remain present as decoded/shadow functionality in S13, but motor *actuation* stays locked. The request to restore powered steering remains **open and unfulfilled**, not silently treated as complete.
- Firmware status: S13 **NOT PASS**. No firmware fix is verified to prevent the uncontrolled RIGHT rotation; next gate is electrical/driver-input evidence and independently validated hardware STOP before powered steering can be re-enabled.


## M7-S13 — Additional discriminator: RIGHT movement requires PS2 LY wheel-forward request (2026-10-22; USER-REPORTED / NOT PASS)

- User confirms **RIGHT motor abnormal movement begins ONLY AFTER using PS2 joystick LY to command the four wheel motors forward**. With the controls neutral, merely powering the system does NOT cause the reported movement. Sustained D-pad UP wheel-forward was previously reported NOT to produce the same anomaly. Common STM32–RIGHT CC-SHBR12 signal GND exists, and the driver PWM/DIR mode was confirmed by user.
- Source distinction in `Core/Src/main.c`: LY below 125 maps to a proportional positive `wheel_target_pwm` command up to 999 and switches wheel shaper to `WHEEL_COMMAND_PROFILE_MANUAL`; D-pad UP supplies fixed command 400 via `WHEEL_COMMAND_PROFILE_FIXED`. These are commanded values; PI feedback determines actual wheel motor PWM, current draw and dynamic load. Higher LY commands might cause more supply drop/current/EMI than D-pad UP but this is **not measured**. A manual-profile firmware timing path is also distinct; do not claim an electrical root cause as fact.
- Relevant physical pin cluster per `Core/Inc/main.h`: wheel PWM PF6 (LEFT DOWN), PF7 (RIGHT UP), NC limit PF8 (R_MIN), steering RIGHT PWM PF9, steering RIGHT DIR PF10, and wheel motor DIR PF12/PF13 all reside on GPIOF. Proximity of pin assignments does NOT prove crosstalk, but harness/pin-board continuity and ground-referenced electrical measurements are a priority.
- S13 hardware screenshot taken after actual R_MIN contact shows TIM14 CCR=0, CC1 output disabled, PF9 output LOW, zero sampled park violations and a real R_MIN EXTI trip. This cannot establish the *waveform or driver input voltage before* the motion. No output software path from `wheel_control.c` or `motor.c` directly accesses TIM14; still examine reset transients, power integrity and external signal coupling.
- **No further powered runs to reproduce the failure** until a verified independent physical E-stop/power-disconnect and qualified electrical measurement setup exist. Without motor power, check harness continuity and whether all wheel and RIGHT-steering drivers share their motor power source/return. For any authorized controlled bench investigation, the key evidence is the voltage at the driver RIGHT IN1 relative to its local signal GND, PF9 at MCU, 3.3 V/reset behavior and control reference during LY load versus D-pad UP. A logic-register snapshot does not replace differential physical measurements.
- Do NOT unlock D-pad/RX/R1/R2/SELECT actuator PWM or mark any steering milestone PASS based on a static code gate. The button functions remain in source/shadow and their powered-restoration request remains OPEN.


## M7-S13 — Shared traction and RIGHT steering power source (2026-10-22)

- **User-confirmed physical fact:** RIGHT steering CC-SHBR12 power input and the four wheel motors share one battery/DC power supply. This adds evidence of a *shared electrical disturbance path* but is not direct proof of brownout, ground bounce, EMI, or a driver defect. Separate STM32-to-RIGHT driver signal GND was already confirmed connected; the RIGHT driver is confirmed configured in PWM/DIR mode.
- **Relevant manufacturer manual:** CC-SHBR12 User's Manual, PDF page 13, "System Grounding" and "Power Supply Connection": using one supply for multiple drivers is supported **if supply capacity is adequate**; manufacturer explicitly warns **not to daisy-chain** the power supply input pins between drives and recommends each drive receive an independent pair of supply conductors from the supply/distribution point. The same page discusses short supply leads, conductor sizes and grounding topology. These are general device recommendations, not a verified diagnosis of this robot.
- Distinguish **parallel/star distribution** from **daisy-chain driver-to-driver feed** by an unpowered visual/continuity inspection. Until topology, supply current capacity, and driver-terminal voltage behavior under LY load are known, do not claim that sharing a battery alone explains the RIGHT steering movement.
- Priority diagnostic hypothesis: joystick LY can request wheel command 0..999 via MANUAL mode, whereas D-pad UP uses 400 fixed and FIXED mode. Depending on actual PI output and wheel load, the shared power return may experience greater transients or ground offset. Need safe instrumentation of distribution, ground references, PF9 output versus RIGHT driver IN1 relative to its signal ground; also check MCU reset/3.3V if qualified to measure. **No further motor-powered reproduction with current inadequate shutdown behavior.** Never simply disconnect/leave floating driver signal GND during an energized test.
- Do not restore powered steering buttons or mark S13 PASS. Future acceptance depends on independently validated emergency power cutoff and proof the unintended RIGHT actuation no longer occurs. Original functional code is preserved.


## M7-S13 — LY fully forward during RIGHT runaway (2026-10-22)

- **User-confirmed observation:** On the trials where RIGHT steering motor rotated unexpectedly after holding forward wheel drive, the PS2 LY joystick was held **fully forward**, not partially deflected. User had previously reported continuous D-pad UP wheel drive did not trigger this anomaly. Both RIGHT steering CC-SHBR12 and the four wheel drivers share a battery/DC source, but RIGHT receives its **own positive and negative power pair from the common power-distribution point** (no driver-to-driver daisy chain). A signal GND connection exists between STM32 and RIGHT driver. The RIGHT driver is set to PWM/DIR per user's inspection.
- **Firmware-level comparison only:** In the current source, LY below 125 maps to target command up to `MOTOR_PWM_MAX=999` and `WHEEL_COMMAND_PROFILE_MANUAL`. D-pad UP maps to `MOTOR_DPAD_PWM=400` and `WHEEL_COMMAND_PROFILE_FIXED`. 999/400 ≈ 2.5 is a ratio of **requested wheel command magnitudes**, NOT proven power, delivered duty, torque, or current. A larger command could raise source/return current or EMI and cause a disturbance at RIGHT driver IN1 or its signal ground; equally the distinct MANUAL profile may alter timing. Neither cause is established.
- **Observation and safety state retained:** S13 has `STEER_SAFETY_INCIDENT_LOCKOUT=1`, parked PF9 as GPIO output LOW, disabled TIM14 channel output and counter. Post-event pin/timer telemetry was nominal while RIGHT had physically moved to R_MIN and EXTI latched `mask=2`, `reason=1`. This is not a real-time scope measurement at the RIGHT driver input, and no powered motion test is authorized by this note.
- **Most discriminating next evidence, without re-running uncontrolled motor tests:** inspect existing logs for MCU reboot/reset events, wheel PI commanded-versus-actual PWM and battery voltage under previous trials (if logged); verify supply distribution terminals, right driver GND and IN1 wiring with source power off. Qualified differential/isolated instrumentation and a verified independent motor-supply emergency cutoff would be necessary before future energized waveform checks. Keep motor power physically disconnected during firmware/logic-only validation.
- No new motor-release firmware or verified fix. D-pad L/R, RX, R1/R2, Select motor actuation remains inhibited and M7-S13 is NOT PASS.


## M7-S13 — Additional electrical evidence, LY-only anomaly (2026-10-23; USER-REPORTED / UNRESOLVED)

- User observed repeated uncontrolled RIGHT steering motion toward R_MIN when the four wheels were driven with the PS2 LY joystick. The same anomaly was not observed in their earlier sustained D-pad UP trials at the fixed wheel-speed command. This distinguishes the reported operating conditions but is **not proof that D-pad UP is safe under every load**.
- When an FNIRSI DMC-100 in DC-voltage mode was connected between CC-SHBR12 RIGHT IN1 and its local signal GND, the meter displayed **0 V DC** and uncontrolled motion did not occur during the user's trial. A separate oscilloscope probe connected to the same IN1/GND points also coincided with the absence of abnormal RIGHT motor motion. Both are **user-reported observations**, not captured evidence of the missing transient.
- A **10 kΩ pull-down** soldered directly from RIGHT IN1 to local signal GND **did not eliminate the fault**. Do not mark missing pull-down or EMI as established root cause. Possible measurement-system loading, probe capacitance, changed mechanical contact, ground-path changes, and supply/return coupling remain hypotheses; oscilloscope power/ground isolation topology is not yet known.
- No success is confirmed for diode, shunt capacitor, 330-ohm/1-nF RC, or cable changes. Those are design candidates, NOT verified fixes. No further powered reproduction should occur without a tested independent driver-power emergency disconnect and appropriate qualified electrical measurement setup.
- Do not remove the M7-S13 steering lockdown or call M7 motor control PASS. All prior wheel/voice/PS2/steering source implementations remain in repository history and code.

## M7-S14 — Passive incident history for continued integration (2026-10-23; SOURCE-ONLY / NOT HARDWARE PASS)

- Branch `feature/m7-s14-passive-incident-trace` descends from S13. Scope is **only a read-only, volatile, 128-sample ring buffer** for steering-incident diagnostics. No GPIO output assignment, motor timer start, hardware enable, PS2 mapping, wheel PI+FF, S-curve, Voice command, AS5600 I2C transaction, logger schema, or STOP policy is changed. Firmware retains `STEER_SAFETY_INCIDENT_LOCKOUT=1`, parked PF9/PB15 GPIO LOW, disabled TIM14/TIM12 PWM outputs and existing S13 interlocks.
- `steer_incident_trace[]` records main-loop timestamp, PS2 LY/RX/D-pad UP, wheel requested/current PWM and individual applied LU/LD/RU/RD PWM, command profile/control mode, RIGHT TIM14 CCR/channel-enable, PF9 level/PF10 DIR level, raw NC limits, steering trip mask/reason, right AS5600 cached raw+sample age, and shadow steering action. Recording has **no I2C reads, UART transmissions or per-sample delays**. Actual sample interval follows the main loop (usually >=20 ms); this is not a high-speed oscilloscope and cannot rule out short electrical glitches.
- `steer_incident_trace_count` = valid entries (max 128); `steer_incident_trace_next_index` = next-write index / **oldest entry after wrap**; `steer_incident_trace_seen_forward` = at least one forward LY or D-pad UP command with positive wheel target/current during a period without latched trip; `steer_incident_trace_frozen` = 1 after first sampled steering trip following that request; `steer_incident_trace_trip_index` = entry of posttrip final snapshot; `steer_incident_trace_trip_time_ms` = its HAL timestamp. Ring may include roughly 2.5–3.5 seconds of recent command history, dependent on actual loop timing.
- The event snapshot is taken **after** existing S13 wheel-stop and steering-pin audit, so its individual wheel PWM values may already be zero; use earlier ring entries to see the commanded operation. This cannot by itself prove physical IN1 voltage or driver output behavior.
- Buffer is **normal MCU RAM** (not a retained `.noinit` record): may be lost on RESET, power loss or reflash. Never reset/flash to try to retrieve an old trace. On a protected, fully unpowered motor setup, Live Expressions can inspect the fields while STM32 is running/paused. Do not halt debugger with any actuator supplied because MCU halt can block software failsafes.
- **Verification status:** code updated and static review only; full STM32CubeIDE build, flashing, safe target readout, event capture, and hardware safety test **NOT DONE**. This branch must not be treated as clearance to energize RIGHT or restore R1/R2/RX/Select actuation. Continue only independent bench/read-only work pending diagnosis of incident and external hardware cutoff.


## M7-S15 — Preserve/prepare complete configured PS2 controls (2026-10-23; CODED / UNPOWERED PRE-FLIGHT ONLY)

- Branch `feature/m7-s15-ps2-controls-restoration-staged` descends from S14 and **retains ALL existing control owners**: manual LY wheel-drive with MANUAL profile, D-pad UP/DOWN at ±400 with FIXED profile, L1/L2 wheel spin, D-pad LEFT/RIGHT opposed steering, RX opposed steering with its gated 48-count/150-ms filter, R1 CENTER fine positioning, R2 own MIN, SELECT NC MIN/MAX auto-calibration, PS2/Voice arbitration, STOP, PI+FF/S-curve and RAM Logger. No logic to energize the motor drivers was changed by S15.
- New `PS2_RestoreRouteUpdate()` runs immediately after each PS2 packet read and before arbitration. It **only decodes a functional intent** and reports why it is not eligible; it performs no GPIO/PWM writes, arm writes, I2C or UART. `ps2_restore_route_action`: 0 neutral/unassigned, 1 LY forward, 2 LY reverse, 3 D-pad UP, 4 DOWN, 5 L1 spin, 6 L2 spin, 7 D-pad LEFT steering, 8 RIGHT steering, 9 RX LEFT, 10 RX RIGHT, 11 R1 CENTER, 12 R2 MIN, 13 SELECT calibration. RX mapping is debounced >=150ms and uses the *configured* clamped 35..90 deadzone (48 default). START/L3/R3/triangle/circle/cross/square do not have motor actions assigned by existing control code; all 16 digital button states remain observable using `debug_ps2_button_mask`.
- `ps2_restore_route_block_mask` bit values: 1 invalid PS2/Analog, 2 conflicting buttons, 4 wheel and steering pressed together, 8 incident power/permit lock, 16 latched steering safety trip, 32 steering manual or position disarmed, 64 RX-specific enable OFF, 128 wheels not stopped, 256 STOP/voice handover, 512 SELECT not armed, 1024 RX debounce incomplete, 2048 neutral rearm needed. Multiple bits may be active. `ps2_restore_route_ready` is only a **software preflight** when action nonzero/block 0; neither a motor run, applied PWM, safety approval nor guarantee that an owner will accept a command. `ps2_restore_route_seen_mask` bit N marks that action N has ever been recognized since boot. `ps2_restore_route_samples` counts evaluations and `ps2_restore_route_blocked_samples` counts blocked samples. `ps2_restore_steering_actuation_locked` reports compiled incident lock OR software permit disabled.
- Important: S11/S12/S13 **still deliberately inhibit powered steering** even if D-pad/RX/R1/R2/SELECT intents appear. `STEER_SAFETY_INCIDENT_LOCKOUT=1` and right PF9 GPIO-LOW park remain unchanged, no TIM12/TIM14 steering PWM start, and all original limit safety latches remain; S15 **does not fully restore hardware actuation**. The RIGHT runaway-to-R_MIN when wheels were driven via LY remains **unresolved**, despite meter/scope probe suppressing observed fault and an IN1 10 kΩ pull-down not fixing it. Do not represent the D-pad operating without an observed fault as hardware clearance.
- Static verifier `python tools/verify/verify_ps2_restore.py` checks action mappings, legacy feature retention and absence of writes in the added decoder; it does not compile the STM32 target. No user CubeIDE build/flash or motor test completed for S15. With all motor supply disconnected and STM32 powered separately, rebuild the Debug ELF, verify `ps2_restore_route_action` for each mapped control, compare `debug_ps2_button_mask`, and confirm `ps2_restore_steering_actuation_locked=1` and `steer_diag_right_timer_cc_enabled=0`, `steer_diag_right_pin_high=0`. Keep `debug_as5600_poll_enable=0`. Motor-powered commissioning is blocked until independent safety power cutoff, driver/IN1 electrical failure diagnosis and protected hardware acceptance.


## M7-S15 operational source restoration — same branch (2026-10-23; CODE COMMITTED / HARDWARE NOT VERIFIED)

- By explicit user request, updates were made directly on `feature/m7-s15-ps2-controls-restoration-staged` (NO new branch). The legacy steering actuation code paths are **compiled back in**: `STEER_SAFETY_INCIDENT_LOCKOUT=0`, TIM12_CH2/PB15 and TIM14_CH1/PF9 are initialized for PWM at CCR0, and the preserved `Steering_ManualUpdate`, `Steering_PositionUpdate`, and `Steering_CalUpdate` owners are again reachable when separately authorized. RX intent enable defaults to 1 with the S11 48-count/150-ms noise gate and LY-vs-RX isolation. Wheel PI+FF/S-curve, D-pad UP/DOWN fixed-wheel profile, L1/L2 spin, Voice, logger, incident RAM trace, limit and AS5600 algorithms are retained.
- **Deliberate boot safety:** `steer_safety_motion_permit=0`, `steer_manual_enable=0`, `steer_pos_enable=0`, and `steer_cal_arm=0` retain separate authorization. STARTING/FIRMWARE FLASHING DOES NOT AUTHORIZE MOTOR POWER; commands do not drive the steering motors until the explicit gates and neutral/radio/NC/AS5600 tests pass. `steer_safety_neutral_required=1` ensures new neutral input before first steering request. No automatic calibration is started. `ps2_restore_steering_actuation_locked` reflects motion permit and compile gate. Full hardware actuation is **not yet verified or safe for unrestricted powered operation**.
- An M7-S11 unconditional global NC trip previously made ordinary R2 MIN and SELECT endpoint scan inherently impossible, even if TIM12/TIM14 were enabled. The S15 correction retains independent per-axis stopping from their existing EXTI owners, and treats **only an explicitly expected own-axis limit contact in an active R2/SELECT stage** as a handled arrival rather than a permanent global trip. A separate `steer_safety_expected_nc_mask` remembers only such active own-axis contacts while the NC remains asserted, allowing bounded legacy back-away/recovery (they are removed upon NC release). `steer_safety_expected_nc_edges` counts ISR-classified expected contacts. Unexpected NC edges, including every NC event while only LY wheels are driven, still latch global STOP and request zero PWM. This protects software logic only; a motor driver that moves when IN1=0 may ignore it.
- Limit safety stays nontrivial: expected-contact recognition is derived from the actual R2 MIN and SELECT seek/exit stage; opposed manual D-pad/RX motion is NOT exempt; any unrelated NC, AS5600 hard-envelope fault, STOP and RF/priority fault is retained. This code has not been independently reviewed or physical-test certified. With MCU reset at a limit already asserted and without a recognized expected contact, the pre-existing startup NC latch can still block recovery and needs a separately designed commissioning workflow; do not defeat it by overriding debugger variables.
- `Steering_IncidentTraceUpdate` is now called outside the incident-only conditional so the S14 read-only ring remains in the operational code path.
- **Verification:** GitHub source edits and static preservation inspection only. No target cross-compile, flashed motor validation, pin-level scope measurement or independent external E-stop confirmation. **RIGHT uncontrolled actuation toward R_MIN during LY-forward remains physically unresolved; the user reports D-pad UP did not produce the same problem, which does not prove absence of a hazard.** Do not energize the steering motor or try to reproduce the incident until a validated independent motor-power cutoff and electrical fault investigation are completed. This is a functional source-path restoration, not a hardware PASS.


## M7-S15 — RX command mapping reverted to S10 on same branch (2026-10-24; SOURCE ONLY)

- User requested S10-equivalent RX mapping without the S11 `steer_manual_rx_enable` switch, original ±10 counts neutral deadzone, no artificial 150-ms RX hold, and visibility of RX intent concurrently with LY/D-pad wheel commands; also requested automatic power arming and elimination of vehicle-level NC trip. The latter two are **NOT implemented** because the previously documented RIGHT motor self-energized against R_MIN even with S13 TIM14 disabled, PF9 held LOW and no software motion command. D-pad UP not reproducing the event does not guarantee safe motion. This preserves the independent-authorization and unexpected-limit STOP requirements until a motor-supply cutoff is verified.
- The `Steering_ManualRequestDirection()` RX decoder now matches S10's immediate ±10 comparison, with S15's pre-existing latched-trip rejection kept. Deleted `steer_manual_rx_enable`, `steer_manual_rx_deadzone_raw`, `STEER_MANUAL_RX_DEBOUNCE_MS`, and their obsolete references. Declared `PS2_RX_DEADZONE_COUNTS=10` before any function that uses it; the S12 shadow and S15 route diagnostic decode immediate RX left/right commands identically. `PS2_ObserveNewMapping()` no longer hides RX steering *intent* while LY or Up/Down is active.
- `ps2_restore_rx_request_direction` reports -1 left, +1 right, 0 neutral **even when wheel drive has primary route action**. `ps2_restore_rx_wheel_combined_frames` counts observed simultaneous RX+LY/Up/Down inputs. These are read-only observability, NOT simultaneous motor-driving permission. `ps2_restore_route_action` remains one primary action per sample and may report the wheel command; the RX direction variable exposes the independent secondary request.
- The actual steering motor path still rejects steering commands during wheel motion (`Steering_ManualUpdate()` wheel-stopped gate), and S15 boot arms stay `steer_safety_motion_permit=0`, `steer_manual_enable=0`, `steer_pos_enable=0`, `steer_cal_arm=0`. Unexpected NC contact still latches full-vehicle software STOP. Existing R2/SELECT expected own-axis contact exception remains. These safeguards are deliberately **not removed** due to uncontrolled steering incident. Software STOP alone is insufficient and is not a substitute for independent motor power isolation.
- No other user-configured PS2 actions, four-wheel PI+FF/S-curve, Voice, AS5600, MAX/MIN calibration, R1 ±5 RAW fine CENTER, logger or S14 trace were intentionally changed. Static source checks only; user has not confirmed STM32CubeIDE compilation, flashed execution or hardware PASS. No powered reproduction of the RIGHT incident is authorized by this source change.


## M7-S16 — AS5600 RIGHT-reference steering speed matching (2026-10-24; CODED / HARDWARE NOT VERIFIED)

- Requested goal: during **direct D-pad LEFT/RIGHT and PS2 right-stick RX steering**, have both steering motors rotate at comparable AS5600-observed speeds, with **RIGHT as master/reference** and **LEFT as PI-controlled follower**. All changes are on the SAME `feature/m7-s15-ps2-controls-restoration-staged` branch. Other PS2 buttons, M6 PI+FF/S-curve, R1 fine CENTER, R2 MIN, SELECT calibration, Voice, logger, dynamic MIN/MAX and steering NC limits are preserved; R1/R2/SELECT are intentionally **not** speed-coupled because they use independent per-axis position/limit services.
- `Steering_ManualAxisUpdate()` already reads each AS5600 once per active control pass. The new measurement reuses that validated RAW sample (no additional I2C transaction), calculates signed shortest delta for the existing wrong-direction check, computes the **magnitude of sensor-shaft angular speed** as `abs(delta_raw)*1000 / actual_sample_interval_ms`, and applies an EMA (3 old + 1 new) / 4. Sample intervals outside 10..150 ms are rejected/staled. Current measured speeds: `steer_sync_left_speed_raw_s` and `steer_sync_right_speed_raw_s` (units RAW counts/sec); these are not gearbox output RPM and do not establish equal physical steering angle/s if the AS5600 units are mounted with different gear ratios. RIGHT and LEFT AS5600 share 4096 counts per revolution; stroke spans and any sensor mounting ratio must be verified before equating matched RAW/s with matched wheel angle/s.
- `Steering_SyncApply()` runs after both manual-axis safety computations but before the existing atomic late-EXTI/NC rechecks and PWM output writes. It runs PI **only while both sides are in normal MOVING state**, with valid recent (<110ms old) speed samples and nonzero RIGHT PWM. Its speed error is `right_speed_raw_s - left_speed_raw_s`. RIGHT requested/applied duty is unchanged. The follower LEFT starts at the legacy D-pad/RX computed duty and is adjusted by bounded proportional+integral terms (`steer_sync_kp_q4=2`, `steer_sync_ki_div=40`, integral clamp +/-6000, trim clamp +/-150 PWM ticks, rise/fall step 24 PWM ticks per control call). Values are *starting guesses*, not tuned gains and not a stability guarantee.
- LEFT output is clamped to a default `steer_sync_left_pwm_ceiling=300`, never above 300 PWM ticks in the sync path. The upper ceiling is additionally tapered in the existing LEFT soft-limit approach window, so the controller does **not** override the LEFT per-axis soft stop logic. RIGHT never gets additional PWM. If LEFT cannot keep up even at its established ceiling, the recorded speed error will remain positive; the code intentionally does not automatically increase LEFT beyond the previously observed 300-CCR limit.
- LEFT is held at 0 until RIGHT AS5600 proves real movement >=8 RAW/s, and whenever RIGHT's PWM drops to zero, a speed sample is invalid/stale, or RIGHT is not moving. If RIGHT completes/faults while LEFT is still moving, LEFT is stopped with manual per-axis result **15 = reference unavailable**; this is a safe incomplete movement, not a successful CENTER/limit arrival. Reverse, settling, and <=1s endstop escape keep the original M7-S10 per-axis control and do NOT invoke speed PI. Existing NC, AS5600 validity, stall, startup neutral and direction checks stay active. Mechanical coasting still occurs with CCR0; no hardware-rated stop can be claimed.
- The PI integrator also has **conditional anti-windup**: when the requested LEFT duty is already above the safe ceiling (or below zero) and the current speed error would push it further outside, the latest integral update is discarded. Existing NC and sensor checks still own the stop decision.
- The synchronizer defaults `steer_sync_enable=1`, but this **does not arm hardware**: `steer_safety_motion_permit=0`, `steer_manual_enable=0`, `steer_pos_enable=0` and `steer_cal_arm=0` at boot remain unchanged. Hardware RIGHT can still energize independently of MCU command during LY-forward; no powered motion test is justified by this firmware change. Before any powered test a verified external independent driver power cutoff is needed.
- Live Expressions: `steer_sync_enable`, `steer_sync_left_speed_raw_s`, `steer_sync_right_speed_raw_s`, `steer_sync_error_raw_s` (positive means LEFT too slow), `steer_sync_left_pwm_command`, `steer_sync_right_pwm_reference`, `steer_sync_active`, `steer_sync_update_count`, `steer_sync_limit_count`, `steer_sync_reference_hold_count`, `steer_sync_reference_unavailable_count`, `steer_sync_kp_q4`, `steer_sync_ki_div`, `steer_sync_left_pwm_ceiling`, `steer_sync_max_trim_pwm` and `steer_sync_pwm_step`. To compare physical direction and stop use the existing `debug_as5600_left_raw/right_raw`, `steer_manual_left_state/right_state`, `steer_manual_left_result/right_result`, and `steer_manual_left_pwm/right_pwm`. The PI error may remain nonzero due to measurement noise/physical limits.
- Host test: `python tests/host/test_steering_speed_sync.py` extracts the **actual C function** into a host C99 test stub and attempts 9 behavioral checks using system cc/gcc/clang. It checks PI correction sign, master unchanged, missing master movement, stale/invalid sensor, master completion, zero master PWM, soft-limit cap and absolute PWM cap. Script and code are committed, but there is no confirmed STM32CubeIDE cross-build or powered bench pass here.


## M7-S16 — Post-reassembly AS5600 center measurements and steering-block audit (2026-10-26; PROVISIONAL ONLY)

- User measured NEW mechanically straight CENTER with steering mechanism reassembled: **LEFT 1873 RAW, RIGHT 662 RAW**. Both measurements are **reported**, not independently sensor-quality verified. Four new mechanical endpoints **LEFT MIN/MAX and RIGHT MIN/MAX are NOT KNOWN**. Do not invent them or use the old values as verified limits.
- As of this entry the firmware constants are **still** CENTER LEFT 1857 and RIGHT 3398, default MIN/MAX LEFT 2319/1391, RIGHT 2934/3680. DO NOT silently replace only the centers in steering control before updating geometric validators and safe hard-envelope limits together. The RIGHT center 662 does not fit the prior RIGHT min/max linear ordering. S07/S08 `Steering_CalAxisValidSpan()` hard-codes a RIGHT minimum >=2200, and the S11 sensor hard-envelope likewise uses the old RIGHT numeric ordering, so the old calibration acceptance and protection cannot be assumed valid after reassembly. RAW angle wraps modulo 4096; physically valid new readings may cross the zero boundary. Rebuild the calibration envelope around six verified physical endpoints before allowing powered motion.
- The immediate reason PS2 steering does not move after S15/S16 is **not lack of button decoding**: `steer_safety_motion_permit=0`, `steer_manual_enable=0`, `steer_pos_enable=0`, and `steer_cal_arm=0` at startup; the main loop actively blocks motor owners while permit is zero. This contradicts any previous unqualified claim that every key is powered immediately after startup. Do not set permit=1 merely to collect new unverified endpoints, and do not remove whole-vehicle NC trip in a known RIGHT uncontrolled-energization incident.
- The firmware already exposes `debug_as5600_left_raw`, `debug_as5600_right_raw` with `*_comm_ok` and `*_magnet_detected`, refreshed by `debug_steer_auto_as5600_idle_observe=1` while stopped. With drive/motor power disconnected, carefully set steering position by non-powered mechanical means **if physically possible without forcing a non-backdrivable gearbox**, then read live RAW values with fresh valid status.
- Optional existing debug capture mechanism for holding six readings: while ALL motor power is disconnected and the vehicle is stationary, set `debug_as5600_poll_enable=1` ONLY for an offline calibration/capture session; `debug_as5600_cal_command=1` captures LEFT MIN, =2 LEFT CENTER, =3 LEFT MAX, =4 RIGHT MIN, =5 RIGHT CENTER, =6 RIGHT MAX. It is serviced by `AS5600_DebugUpdate()` and capture succeeds only with valid sensor status. Check `debug_as5600_cal_last_result=1` and `debug_as5600_..._raw` / `..._valid`. These are observational RAM snapshots and do NOT update runtime calibrated MIN/MAX or authorize motor outputs. Return `debug_as5600_poll_enable=0` afterwards to avoid adding blocking I2C work in the wheel-control loop.
- If either actuator cannot be repositioned safely without its driver energized, sensor-only sampling cannot discover MIN/MAX by itself. A dedicated limited-motion commissioning design would require known working independent physical motor-supply cutoff, correct NC polarity/limit checks and a bounded setup mode; powered joystick movement with stale positional guards cannot be recommended. **No powered hardware tests, firmware parameter auto-arming or center code patch performed in this entry.**

## M8-S12 — R1 RIGHT refined baseline and dual-steering control next (2026-10-30)

- Operator reports R1 RIGHT best among tested settings with Live Expressions
  `steer_pos_right_fine_enter_raw=10`, `steer_pos_right_fine_pwm=85`,
  `steer_pos_right_fine_pulse_ms=10`; RIGHT now typically needs one small
  final trim but still has slight jerk. Smoothness is **not 10/10 PASS**.
- Existing firmware clamps entered RIGHT threshold 10→**15 RAW** and pulse
  10→**12 ms**. Effective accepted starting baseline is **15 / PWM85 / 12ms**.
  M8-S12 sets these as the persistent default on the existing main branch;
  no clamping limits, NC, STOP, R1 ±5 tolerance or 8-pulse budget changed.
- Existing dual-axis controller already uses `steer_angle_wp_enable=1`
  with normalized progress and AS5600 speed compensation. The earlier
  RIGHT-master/LEFT-follower PI is not the active primary controller while
  both manual axes are MOVING in waypoint mode. Focus next on actual
  D-pad/RX two-axis phase gap `M8S00_TRACK` and R1/R2 timing, not
  creating another controller without an observed reason.
- Status: **SOURCE UPDATED, POWER-ON DEFAULTS NOT YET REBUILT/FLASH-VERIFIED**;
  repeat on a supported stand. No new workspace/worktree for minor
  parameter tuning. M8-S00 and full Gate A still open.
- Detailed plan: `docs/milestones/m08/reports/M8_S12_STEERING_BASELINE_AND_NEXT_CONTROL.md`.


## M8-S14 — Experimental cross-coupled manual steering (2026-10-30; SOURCE-STAGED / NOT HARDWARE PASS)

- Preserve M8-S12 as boot default. Introduce `steer_s14_manual_enable=0`,
  latched only on new manual D-pad/RX stroke and active only when BOTH
  steering axes are moving. No M8-S13 shared-goal option is restored.
- Use calibrated AS5600 cdeg/cdeg-per-second to derive a predictive
  LEFT-vs-RIGHT angular travel error. Smoothly taper the leading axis
  only; never increase PWM or change its independently checked
  NC/soft-stop, STOP, R1 fine or R2 physical-contact completion.
- Retain 300/100 manual ceilings; the earlier +30% PWM discussion does
  not authorize changing them. Keep condition-specific R2 headroom
  logic and all wheel/PS2 functions untouched.
- Add pure host C planner tests, static routing/safety guard and
  post-DISARM `M8S00_S14` diagnostics. See
  `docs/milestones/m08/reports/M8_S14_CROSS_COUPLED_MANUAL_STEER.md`.
- **PENDING:** host verifier execution on target workspace, CubeIDE
  Clean Build/flash, controlled A/B 4 directions with repeats, R1/R2,
  6-motor concurrent regression, physical NC/STOP/power-isolation
  verification and later ground-load Gate A. Do not claim M8 PASS.

## M8-S14.1 — Saturation-aware LEFT taper (2026-10-30; SOURCE-STAGED)

- Archived S14 CSV showed LEFT steering regressed vs S12, with
  RIGHT saturated at 100 CCR for 84–86% of active LEFT frames.
- Added boot-OFF experimental S14.1 option, latched only with S14
  manual LEFT commands; stronger bounded LEFT taper solely when
  RIGHT nears 100 CCR. RIGHT manual, R1/R2, NC/STOP, wheel
  control and tested 300/100 PWM limits remain untouched.
- Added unit cases, static guard, post-DISARM M8S00_S141 data.
- See docs/M8_S14_1_LEFT_SATURATION_TAPER.md.
- PENDING: CubeIDE Clean Build, Flash, A/B multi-trial measurements,
  electrical protections and future whole-vehicle regression.

## M8-S14.2 staged manual speed ceiling

Boot-OFF trial levels 0=300/100, 1=375/150, 2=450/200 CCR. Only D-pad/RX MOVING path; speed-priority bypasses S14.1 leader taper but retains independent NC/STOP/SOFT/AS5600/stall guards, earlier R1/R2 and wheel PWM. Trial caps fade back to 300/100 by 180 RAW to SOFT and have 12-CCR rise limit. Need CubeIDE build, power isolation, level-1 bench validation before level 2. See docs/M8_S14_2_SPEED_CEILINGS.md. NOT HARDWARE PASS.

## M8-S14.2 cross-coupled high-ceiling follow-up (2026-10-31, SOURCE-STAGED)

- Corrected the speed-only draft: opt-in levels 1/2 now run an
  AS5600 calibrated angle + velocity P+D cross-coupled coordinator.
  Default OFF mode 0 keeps original S14/S14.1 behavior.
- Reserve PWM headroom for lagging motor (375/150 cap with
  330/125 base, 450/200 cap with 405/175 base) and disable
  120%-PWM pre-boost only in this trial.
- Boost follower within dynamic per-axis SOFT envelope FIRST.
  Taper leader only on follower saturation + persistent lag,
  while respecting output floors and final 12 CCR rise slew.
- R1/R2/NC escape/STOP/IRQ/per-axis fault gates remain unchanged.
- Added exact portable C unit tests, static route assertions,
  and M8S00_S142_SYNC telemetry. Source only; no MCU build/flash
  or physical drive test has been performed.

## M8-S14 / M8-S14.2 verifier compatibility on Windows (2026-10-31; source-updated)

- User Windows PowerShell: `git fetch origin` + `git merge --ff-only origin/feature/m7-s15-ps2-controls-restoration-staged` succeeded at `febcd0f13dbe896641aaa4453e7084b960b52d9a`, preserving dirty CubeIDE and log files.
- The first `python tools/verify/verify_m8_s142_speed.py` stopped at source-reading time with `UnicodeDecodeError` because Windows Python 3.13 used CP1252 default for UTF-8 C source; it did **not** reach any code or host C assertions. Set explicit `encoding='utf-8'` for all three source reads, and use `.exe` on Windows for native host test execution.
- The first `python tools/verify/verify_m8_s14_sync.py` reported three static mismatches: S14 latch, legacy PI bypass and S14.1 LEFT latch. Checked actual firmware code: S14/S14.1 are intentionally gated by `steer_s142_latched==0` when M8-S14.2 owns manual steering; the old static source-string guards did not account for this. Adjusted those guards to assert exact **new mutually exclusive paths**, not to weaken the controller or ignore failures.
- All other S14 static markers from the user's run printed PASS. The script exited on the three mismatches **before** any host C test executed.
- **No MCU source/control-law modification was made by this verifier-only patch**; no CubeIDE build, Flash, bench or hardware PASS established by it. The user's rerun of both Python tools and eventual native C-host test outcome on their Windows PC remain to be observed.

## M8-S14 / M8-S14.2 — Windows verifier rerun (2026-10-31; operator log)

- Người vận hành xác nhận `git merge --ff-only origin/feature/m7-s15-ps2-controls-restoration-staged` **fast-forward thành công** từ `febcd0f` đến `8d73d6f` trên máy Windows (các chỉnh sửa local CubeIDE và log không bị yêu cầu xóa).
- `python tools/verify/verify_m8_s142_speed.py`: toàn bộ các điều kiện **kiểm tra tĩnh PASS**, không còn lỗi đọc CP1252/UTF-8; xuất `SKIP C host tests: no compiler`. Các bài thử C thuần **CHƯA CHẠY** trên máy người vận hành.
- `python tools/verify/verify_m8_s14_sync.py`: toàn bộ các điều kiện **kiểm tra tĩnh PASS** (bao gồm ba điều kiện đã sửa theo cơ chế loại trừ S14/S14.2); xuất `SKIP: host C planner execution (no C compiler)`. Các bài thử C thuần **CHƯA CHẠY** trên máy người vận hành.
- Kết quả này chỉ xác nhận script Python/static guards chạy thành công trên bản local sau merge. **Chưa có bằng chứng CubeIDE Clean Build, Flash, đánh lái motor ở trần cao hoặc nghiệm thu phần cứng**. Bước tiếp theo: Clean Build target, kiểm tra bản được flash và nghiệm thu M8-S14.2 có kiểm soát; không biến `SKIP` thành `PASS`.

## M8-S14.3 — Neutral fast-start opt-in (2026-10-31, SOURCE-STAGED)

[USER] Subjective S14.2 Level2 speed liked; still ~0.5s manual steering response in combined bench test. Four wheels seemed responsive. User CSV 13:21 private: 1461 good samples, zero serial loss/errors. Earlier assistant-derived input->CCR ~122ms LEFT,183ms RIGHT and input->AS5600 >=8 RAW ~366ms; no independent electrical scope/cutoff/clearance test. Avoid uploading raw user log to public repo.

[REPO] Legacy SETTLING min 100/160ms +100ms quiet, fallback max850ms; vehicle has coasting near SOFT. [CODE] New M8-S14.3 opt-in boot flag=0, neutral prequalification cached AS5600 both sides (100ms/3 samples/<=2RAW), new fresh sample after command, default fallback for drift/reverse, NC/STOP/soft/R1/R2/wheels and S14.2 boost-first caps unchanged. Host GCC helper tests; static verifier; M8S00_S143. Design docs/M8_S14_3_FAST_START.md.

[PENDING] Windows Clean Build/Flash on exact SHA, compare Level1 flag0/1 time request->CCR/AS5600+8RAW, >=5 reps per direction and verify coast/current/cutoff. Level2 speed preference NOT hardware acceptance; no auto Level2 or ground test.

## M8-S14.3 context-release verifier fix (2026-10-31)

The first S14.3 code push `81800747` was accepted on GitHub but context release CI failed its *documentation section parser*: regex `.*` with DOTALL greedily consumed every section and falsely marked all 17 empty. Follow-up changes only the checker's header regex to `[^\n]*`, updates handoff/milestones as required, and must be checked for a successful new SHA-matched context release. No firmware source or motor behavior change, and no CubeIDE/Flash/HARDWARE PASS for S14.3 is implied.

## M8-S14.3 — Fix false-negative legacy fallback source verifier (2026-10-31)

- [USER] Windows `python tools/verify/verify_m8_s143_faststart.py`: PASS checks except `legacy fallback` FAIL.
- [SOURCE] `main.c` declares `STEER_MANUAL_START_RIGHT_MIN_MS  160U` (two spaces), but the verifier's literal expected 3 spaces. Other macros 100ms LEFT, 100ms quiet, 850ms abort and the fallback `fast_now || (settle>=min && quiet>=100)` remain intact. **The failure is a script false-negative, not an observed controller safety failure.**
- [SCRIPT CHANGE ONLY] Verify macro values with whitespace-tolerant regex and retain structural guard for actual fallback path. No firmware, PWM, controller, hardware behavior or boot default change. Full MCU build, flashing, Level1 A/B latency/coast measurements still pending. New GitHub release must match new HEAD.

## M8-S14.3 correction: cache timing vs alternating idle I2C (2026-10-31)

[USER IMAGE] `steer_s143_fast_start_enable=1`, `steer_s142_trial_level=2`, `steer_s142_last=2`, `steer_s143_fast_grants=0`, `steer_s143_fast_starts=0`, `steer_s143_fallback_starts=41`. The fast path did not activate in that session; this is a blocker to evaluating latency, not proof of bad hardware.

[SOURCE VERIFIED] Idle poll each >=50ms alternates LEFT and RIGHT, so each axis nominal >=100ms; helper age65/gap80 could reset history every normal polling cycle. Fix header age140/gap180 and move neutral observer AFTER existing idle poll. Preserve pre-command proof, new post-command read, drift veto, old 100/160ms plus 100ms fallback, STOP/NC/SOFT and S14.2 PWM. Add two-sensor alternating-sample GCC regression and static verifier. No motor firmware hardware PASS until new STM32 Clean Build, Flash and on-stand A/B.

## M8-S14.3: fix pre-I2C timestamps used for fast-start grant (2026-10-31, source-staged)

[USER LOG] `M8_S00_20261031_142133.txt`: `quietFrames=4877`, `grants=0`, `fastAxis=0`, `fallback=10`. AS5600 neutral proof exists while fast grant never occurs. No recorded FAULT in this snapshot, not proof of physical Level2 STOP/coast safety.

[SOURCE] `Steering_ManualUpdate()` captured `now` before both blocking I2C sensor reads; `M8S143_Ready` compares `now` to later sensor sample timestamp with unsigned subtraction, which underflows when I2C costs >=1ms. The same issue affects post-command per-axis `fast_now` readiness. This is a separate bug from prior idle cache age/gap mismatch. [PATCH] Use HAL_GetTick after I2C for both grant and post-command age, retain all existing guards and original fallback. Expose bitmasked `steer_s143_last_gate_missing_mask` and UART3 `M8S00_S143_GATE` for future hardware diagnosis. Add pure C clock inversion regression + source verifier. No change to PWM caps or auto-Level2. CubeIDE Clean Build/Flash and on-stand A/B still pending.

## M8-S14.3 verifier NC/soft false-negative and CI integration (2026-10-31)

- USER: Running python tools/verify/verify_m8_s143_faststart.py on 7cae7b13 returned FAIL: NC/soft checks retained, with the other checks passing.
- SOURCE VERIFIED: The current grant gate uses Steering_TestRawLimitMask() != 0U to reject raw NC and records bit 0x10, and debug_limit_active_mask != 0U to reject debounced active NC and records bit 0x20. SOFT remains independently guarded by if(at_soft) -> Steering_ManualAxisDone(left, STEER_MANUAL_RESULT_SOFT). Verifier was stale, requiring an obsolete ==0U expression, yielding a false negative.
- SCRIPT/CI CHANGE ONLY: Make the NC/soft check follow actual guard conditions and add verifier + GCC C host regression as a step in the existing GitHub Actions context release gate. Do not modify Core firmware, PWM ceilings, Level2 boot defaults, safety logic, or hardware behavior. CI passing is NOT CubeIDE target build, Flash or hardware stop/coast certification.

## M8-S14.4 — Level1 + S14.3 Fast Start boot defaults; R_MIN taper diagnosis (2026-10-31)

[USER] Requests persistence of previously tested Live Expressions settings and reports RIGHT visibly creeps near R_MIN compared with LEFT under D-pad. [USER LOG] `M8S11_six_motor_20261031_145737.csv` 950 valid rows with zero missed/UART errors, user M8-S00 14:59:03 confirms Level1 `steer_s143_fast_start_enable=1`, `grants=11`, `fastAxis=22`, `fallback=0`, `quietFrames=3657`. Fast path works and bốn bánh running alongside steering showed strong RPM feedback on suspended stand; this is not a target-build pass for the NEW defaults commit.

[CODE DEFAULTS] Set startup `steer_s143_fast_start_enable=1` and `steer_s142_trial_level=1`. Wheel PID already default ON, M8-S11 period already 50ms; keep stream disabled until PC capture, keep manual/position motion permit disarmed at boot with START neutral arm. Level2 still explicit opt-in, never automatic. Update S14.2 and S14.3 verifiers to assert new defaults and disarmed/CSV-safe boot; run CI on GCC. PWM limits/stop/NC/AS5600/SOFT/coast/fallback and controllers UNCHANGED.

[ROOT-CAUSE EVIDENCE] Level1 right-to-SOFT distance 180/80/40/17 RAW sees right CCR roughly 100/90/67/58; S14.2 returns right cap to original100 at <=180 RAW, then last 100 RAW linearly tapers toward min-right50. Log shows RIGHT slow creep while LEFT already CCR0. RIGHT MIN reaches raw211 against SOFT216 (5 RAW beyond), LEFT MIN raw1432 against SOFT1454 (22 beyond); motor-current and physical clearance not known. Do not raise near-end PWM or disable independent stop just to mask slow movement. Evaluate early-phase right catch-up only after stop clearance/current verification. Further mechanical input->movement delay remains >200ms in sample-limited log; fast software start is not zero mechanical lag.

[PENDING] Current change staged on GitHub, target CubeIDE Clean Build/Flash and explicit on-stand regression still required. Do not claim Level2 or ground-use PASS. Maintain 17-section handoff and matching release.

## M8-S14.5 — Anticipatory RIGHT catch-up before SOFT (2026-10-31; SOURCE-STAGED)

- [USER REQUEST] Improve RIGHT response and ability to catch up during D-pad LEFT -> R_MIN. User's 15:11 M8S11 1722 clean rows and M8S00 15:14 indicate Fast Start functioning (grants24 fastAxis46 fallback0) and four-wheel PID running. Five representative full strokes show RIGHT roughly 0.46–0.56s later than LEFT. RIGHT D-pad stays at ~125 CCR through much of early travel while baseline upper envelope allows 150; final 100 RAW slow taper is intentionally retained for coast safety.
- [CODE] New Level1-only boot-OFF trial flag `steer_s144_rmin_catchup_enable=0` biases the existing calibrated angle+velocity P+D gap by up to +200 cdeg in favor of early RIGHT lead, only for D-pad LEFT toward R_MIN when both axes >320 RAW away and RIGHT not >2.5° ahead. Bias fades to zero over 380→320 RAW; within 320 RAW the old plan and final PWM taper are identical. Legacy S14.2 caps, rise, AS5600 freshness, per-axis SOFT, EXTI/NC STOP, START arm, R1/R2, 4-wheel controller remain authoritative. Actual S14.5 bonus PWM is not guaranteed; controller chooses correction within prior cap.
- [HOST] Add pure C test against exact helper plus existing planner; route verifier and CI before Release. No MCU Build/Flash, current/clearance measurements or hardware PASS for this source commit. User must A/B on stand (>=5 comparable short then full safe strokes per condition), collect M8S11 and S00. If stop/coast worsens do not enable, return to old S14.2. No ground/Level2 enable based on this trial.

## GitHub context handoff — 3 lớp, không Release-per-push (2026-10-31; chỉ hạ tầng/tài liệu)

- [USER] Ưu tiên giữ đầy đủ mục tiêu/quyết định/thử nghiệm lỗi và trạng thái xác minh khi chuyển chat, không được xóa/tóm lược đặc tả 386 dòng và hồ sơ 0–16. Nghiên cứu commit+docs chính, Actions verify, Release theo milestone/chủ động.
- [BEFORE] Ở parent `eb5f006e`, workflow cũ publish prerelease/ZIP sau mọi push; code/firmware và 17-section được kiểm tra nhưng job CI phụ thuộc quyền tạo Release; `RELEASE_STATUS.md` nói milestone S14.2 gốc; README/prompt ưu tiên release; handoff đầu SHA `605b937f` và bảng milestone 2026-10-17 còn gây nhầm nếu không đọc các mục mới.
- [PATCH] Workflow giữ file path, trên push chỉ chạy verify với `contents:read`, trên manual dispatch có thể `publish_release=true` chạy riêng release job sau verify PASS và `contents:write`. Checker nâng phạm vi tools/checker/workflow, manual fallback kiểm tra HEAD^; giữ SHA256 và 386-line, 17 mục/footer. Tests tạo synthetic commit thiếu doc để FAIL, code+docs để PASS, phát hiện thay byte gốc và direct SHA resume không có Release. ZIP chỉ xuất thủ công và dựng từ blob commit exact SHA, không lấy working copy bẩn.
- [DOCS] Chính sách, README, lời nhắn chuyển tiếp nhấn HEAD của đúng nhánh trước tiên, đọc đầy đủ 17 mục, roadmap hiện hành/lịch sử, diff và Actions cùng SHA; không bắt buộc Release. Handoff phần đầu thêm trạng thái hiện hành, giữ nguyên nội dung snapshot trước đó để truy vết. Không tự tải dữ liệu chat chưa commit; log riêng tư không đăng public khi chưa được chấp thuận.
- [TEST STATUS] Đây là thay đổi **source/tool/docs**, không firmware. GitHub CI commit mới và thử resume thực tế không có Release còn phải đối chiếu sau push. CI không xác nhận CubeIDE Clean Build, Flash hoặc phần cứng, và không thay đổi milestone M8-S14.5. Những bản Release/tag cũ được giữ nguyên.

## M8-S14.6 — Phân tích PWM thấp RIGHT R_MIN trước khi thay đổi vùng dừng (2026-10-31; DIAGNOSTIC SOURCE-STAGED)

- [USER] Sau S14.5 A/B không đem lại cải thiện, yêu cầu thực hiện hướng đo/điều chỉnh đặc tính RIGHT ở PWM thấp. Không có đo dòng hoặc khoảng dừng cơ khí độc lập, nên phạm vi triển khai hiện tại chỉ là **phân tích hồi cứu và công cụ lập phép thử**, không tăng duty hoặc nới soft limit trên firmware.
- [LOG] OFF 15:32 (1356 dòng, complete=True), ON 15:47 (1596 dòng, complete=True): trong mỗi phiên có 2 lượt D-pad LEFT MAX→MIN hoàn tất để so; RIGHT chậm trung bình 511.5 vs 546.5 ms (ON xấu hơn 35ms, cỡ mẫu nhỏ). RIGHT đi 100 RAW cuối: 542 vs 546.5ms. Tốc độ AS5600 tính theo timestamp mẫu ở 100–180 RAW ~327.9RAW/s (100CCR), 20–40RAW ~180–190RAW/s (~65CCR), 0–10RAW ~114.8RAW/s (52–53CCR). M8-S00 ON cho biết S14.5 biasFrames350/rightPriority80, nhưng arrival chưa đạt. Các số không đo dòng, lực hoặc cơ khí.
- [CODE TOOLS] `tools/analysis/analyze_m8_right_low_pwm.py` đọc CSV và meta, phân biệt complete/truncated, tính lag và stage 100 RAW, lập curve RAW/s theo PWM bins, SOFT crossings, có self-test chạy CI. Công thức dùng hai mẫu AS5600 liên tiếp cùng dpad giữ và board dt; sensor không hoàn toàn đồng bộ, độ phân giải ~50–61ms. Không có thay đổi `Core/`, `Drivers/`, motor PID, trần 375/150, SOFT 100 RAW, STOP/NC, FastStart hoặc S14.5 enable.
- [SAFETY BLOCKER] Quan sát RAW thấp LEFT 1429/1430 vs SOFT1454, RIGHT MIN 211 vs216, RIGHT MAX 1022/1023 vs999; không chứng minh clearance đến NC. Cần xác minh độc lập nguồn ngắt, khoảng hở dừng thực tế ở các đầu và dòng/nhiệt driver 50–100CCR; **chỉ sau đó** mới có căn cứ lựa chọn profile RIGHT mới. Không đề xuất thử đất hoặc tự tăng PWM gần R_MIN.
- [STATUS] Script pure Python test và GitHub CI của commit mới phải được kiểm tra theo exact HEAD sau push. Hardware/target Clean Build/Flash không được thay bằng CI PASS.

## M8 — Phát hiện R1 LEFT code8 trước log 16:07; mã9 do RX xen vào (2026-10-31, phân tích log)

- [DATA] `M8S11_six_motor_20261031_160757.csv` n1031, ms78246..138813, 60.567s, không mất mẫu; S14.5=0 (biasFrames0), S14.2 Level1, S14.3 grants14 fastAxis28 fallback0. 3 D-pad LEFT full MAX→MIN đưa cả hai tới SOFT: RIGHT muộn LEFT 547/548/607ms (mean567.3). Sample Lmin1430/Rmin209/Rmax1019; NC/trip/stop đều0 trên CSV. Bánh chỉ47 mẫu có target khác0; không tuyên bố kiểm thử +/-100RPM.
- [CRITICAL PRIOR SNAPSHOT] `M8_S00_20261031_160926.txt` FAULT left pos `code8` tick67140, **trước CSV đầu78246**. Manual STOP tick66899 L1740 R510 CCR342/125, FAULT L1652 R471 sau241ms đang chạy R1 PWM300/100. R1 LEFT cần tiến từ 1740 lên CENTER1873 nhưng snapshot sau lại giảm88RAW; `code8` tại firmware có thể là wrong-way/độ sai số tăng/stall, nguồn chưa đủ xác định trigger hoặc cơ khí. Không coi code8 là cùng lỗi mã9 và không đánh dấu FIX.
- [SECOND EVENT, REPRODUCIBLE INPUT] R1 từ MAX tick112083 bị `stop=9` khi LEFT chưa vào ±5RAW, RIGHT done. CSV cho thấy `rx`128→82 lúc114460, tiếp0, cùng lúc position_active1→0. Đây phù hợp hủy vì RX ra khỏi neutral theo guard thiết kế, không phải tự phát fault8. R1 từ MIN sau đó run18 hoàn thành BOTH, left1758ms,right2149ms,skew391ms,no fault.
- [BLOCKER] Chưa có capture đúng thời điểm code8, chưa đo current, độ trôi và khoảng hở NC. Chỉ có thể đề nghị thêm gate vẫn-đang-trôi cho R1 sau khi xác định chuyển trạng thái manual→R1; giữ PWM/SOFT/STOP/NC và firmware nguyên. Các log raw user private không push. Cần nếu thử tiếp: xác minh ngắt nguồn độc lập, STOP/NC, bắt CSV trước R1, RX trung tính và cơ cấu hết trôi; không tự test sát hard stop.

## Đính chính M8 R1 LEFT code8 — nguyên nhân vật cản được người vận hành xác nhận (2026-10-31)

- [USER] Xác nhận trực tiếp sự kiện `M8_S00_20261031_160926.txt` R1 LEFT `code8` trước CSV: cơ cấu bị **vướng vật cản** nên không về tâm; **không tính là lỗi của hệ thống**.
- [LOG/REPO] Giữ nguyên `event=5,axis=1,code=8` trong lịch sử chẩn đoán; code8 là điều kiện vận động bất thường và firmware đi vào đường ngắt PWM khi trục lỗi. Đó là hành vi bảo vệ, không phải bằng chứng mã điều khiển sai. Bản ghi phía trên đánh giá nguyên nhân chưa xác định/anti-coast là lịch sử trước khi người vận hành nêu nguyên nhân; **đã được đính chính**, không cần làm lại bài này hay viết patch firmware vì sự kiện này.
- [CURRENT OPEN] RIGHT về R_MIN chậm khoảng 0,5–0,6s, cần bằng chứng khoảng dừng cơ khí/dòng điện trước chỉnh PWM; nghiệm thu có tải và các bài bảo vệ khác vẫn riêng. R1 code9 hủy do RX rời neutral không phải code8. Không tự nâng kết luận R1 tổng thể thành fully PASS.
- [SCOPE] Chỉ cập nhật tài liệu theo dữ kiện người dùng, không chỉnh motor firmware, các mức giới hạn, cơ chế STOP/NC hoặc flags; không cần CubeIDE Build/Flash hay biến bật thử mới.

## M8-S14.7 — Dual AS5600 velocity PI (2026-10-31, opt-in firmware SOURCE-STAGED)

- [REASON] M8 16:07 log 3 D-pad LEFT full-stroke RIGHT về SOFT trễ LEFT 547/548/607ms, S14.5 ON không chứng minh cải thiện. Kiểm tra source cho thấy PI M7-S16 chỉ hiệu chỉnh LEFT theo RIGHT và bị bypass khi S14.2 Level1; M8-S14.2 đang dùng P+D angle/speed không phải PI riêng mỗi trục. Người dùng yêu cầu triển khai PID tốc độ hai motor lái thay vì tiếp tục tăng bias góc.
- [PATCH] `Core/Inc/steer_s147_velocity_pi.h` dual PI boost-only với normalized-progress targetL560/targetR680 permille stroke/s và hiệu chỉnh bên chậm max120; P/I antiwindup, dt mẫu riêng AS5600, I chỉ tích khi sample fresh; output boost max40, rise12, cap375/150 Level1; chủ trục taper100RAW và cắt bổ sung khi <=180RAW bất kỳ bên. `main.c` opt-in `steer_s147_velocity_pi_enable=0` boot, latch `steer_s147_latched=1` cho Level1 D-pad LEFT→R_MIN và S14.5 OFF trên lệnh mới sau neutral; thay planner S14.2 P+D trong pilot. R1/R2/RX/Dpad RIGHT/Level2, STOP, NC, firmware wheels không đổi.
- [EVIDENCE] `M8S00_S147` và `M8S00_S147_PI` cộng lifetime counters và tốc độ P/I; `tools/verify/verify_m8_s147_velocity_pi.py` + `tests/host/test_m8_s147_velocity_pi.c` host source C checks CI, docs hướng dẫn A/B tại `docs/milestones/m08/reports/M8_S14_7_DUAL_STEERING_VELOCITY_PI.md`. GitHub Actions PASS cần xem ở commit mới; source code không chứng minh CubeIDE target Build/Flash/bench. Không thêm Release per push.
- [USER OBSTRUCTION] LEFT R1 code8 trong log 16:09 do **vướng vật cản** được người vận hành xác nhận, không phải defect firmware và không thuộc S14.7.
- [PENDING] Gating cắt nguồn độc lập/clearance/current cơ khí trước thử hành trình mới; sau Clean Build+Flash xác minh S147 latch/frames/boostR, A/B 5 stroke có meta và M8-S00, so lag/coast/NC/STOP cùng các hồi quy motor bánh. Không bật mặc định nếu chỉ có host test PASS hoặc chưa có chứng cứ an toàn.

## M8-S14.7 — CI follow-up (2026-10-31)

- Commit `21e3f353` CI đầu FAIL tại static verifier `verify_m8_s147_velocity_pi.py` vì so chuỗi sai thụt lề `Steering_S142SyncApply\n`, trước khi host C test được chạy. Gate bản gốc 386/17 mục, S14.2/S14.3/S14.5 PASS. Sửa chỉ đúng hai chỗ anchor trong verifier; không thay firmware và chưa có cross-build/Flash. Chờ CI của commit mới PASS để hoàn thành host verification.

## M8-S14.7 — compiler host sign-compare correction (2026-10-31)

- CI ở `0d8f3503`: static 14 guard PASS, GCC -Werror FAIL vì 2 chỗ so `int32_t request` với macro `M8S147_MAX_EXTRA_CCR` uint. Sửa so sánh bằng `(int32_t)` cast đúng miền, không đổi mức tối đa40CCR, antiwindup, cap/soft/NC/STOP. Chưa tuyên bố host/PID PASS trước khi có CI chạy C testcase thành công.

## M8-S14.8 — Level2 boot default và PI/P+D positive boost hybrid (2026-10-31)

- [USER] Đồng ý triển khai phiên bản mới, yêu cầu `steer_s142_trial_level=2` mặc định, mong RIGHT nhanh mà không đánh đổi tốc độ LEFT.
- [SOURCE-STAGED] Level2 owner baseline LEFT405/RIGHT175, cap450/200 (không tăng limit). PI boot-OFF, latch Level1/2 D-pad LEFT->R_MIN, S14.5 OFF. MAX positive boost PI/P+D trên cùng PWM owner, không cộng, không trim LEFT; cutoff180RAW, owner taper100RAW, +12CCR rise, NC/EXTI/STOP/atomic và arming giữ nguyên; M8S00_S148 mới.
- [HOST] M8S148 pure helper C test + static verification và các regression S14.2/3/5/7 trong GitHub Actions; chỉ ghi PASS khi CI của exact new SHA chạy thành công. Handoff 17 mục theo 386 dòng không đổi.
- [PENDING] CubeIDE Clean Build, flashed SHA, gate nguồn độc lập, quãng trôi/NC clearance/current, A/B Level2 PI OFF/ON trên giá treo, kiểm R1/R2/wheel, thử mặt đất có tải. Không tự công khai log riêng tư, không tự cấp motor trên cơ sở CI.

## M8-S14.9 — RIGHT terminal lead opt-in, ON-only controller (2026-10-31)

- **[USER]** Đề nghị cập nhật firmware theo deep diagnosis log S14.8 ON; chỉ test bộ điều khiển ON, không lặp OFF.
- **[EVIDENCE]** 4 lượt D-pad LEFT Level2 Hybrid ON: skew @180RAW +18.4ms, @SOFT +355.4ms; RIGHT terminal 180→SOFT 782.8ms vs LEFT445.7ms. Khoảng 337.1ms xuất hiện sau cutoff; tăng Kp/Ki không trực tiếp tác động. Replay host xấp xỉ command request dương ~84% mẫu vùng >180RAW, không dự đoán được hiệu quả/cơ học.
- **[SOURCE-STAGED]** S14.9 header pure dự báo time-to-180 bằng tốc độ AS5600 riêng, cộng terminal skew337ms, deadband50ms, request<=25CCR; chọn MAX với hybrid S14.8, không SUM, không giảm LEFT; áp dụng owner cap 450/200 (Level2), 375/150 (Level1), +12 rise, >180RAW cả hai, STOP/NC/late IRQ/soft unaffected. PI boot OFF, early lead boot OFF, latch chỉ lệnh D-pad LEFT RMIN mới khi hai flags ON. M8S00_S149 và 4 bin snapshot.
- **[SAFETY]** Chưa Clean Build/Flashed/bench clearance/current/coast/ngắt động lực; giữ SOURCE-STAGED, không đánh dấu HARDWARE PASS, không thử đất. Không tăng PWM gần SOFT/taper 100 RAW.
- **[NEXT]** GitHub Actions exact SHA PASS → xác minh CubeIDE Clean Build/Flash → khi đủ gate an toàn mới test ON-only; ưu tiên absolute RIGHT arrival, Left, last 180/100, actual CCR, NC/stop/trip, current/coast. Không đẩy CSV/TXT riêng tư lên public repo.

[HOST DIAGNOSTIC] First CI of SHA 0b355fc failed only the static string-match 'new fresh stroke latch': source has no spaces around ==/!=, but verifier demanded spaces. Fix the verifier literal without changing firmware; strict C host test still needs to run in next CI. This is not a hardware failure.

[HOST TEST FIX] CI SHA bc633d33: tất cả 17 source/static checks PASS; GCC production helper chạy nhưng test sai kỳ vọng RIGHT=200 khi request theo công thức thực chỉ là 23 CCR trên owner175 -> kết quả 198 CCR. Sửa EXPECTED trong host test, firmware/giới hạn motor không đổi; cần CI SHA mới.

[HOST TEST FIX2] SHA 1def13e: M8S149 pure GCC C host expectation for Level1 used cap150 instead of calculated 125+23=148; adjust test to expect 148 (cap still150), no firmware/limits modification. Need rerun exact-SHA CI.


## M8-S14.9 passive S149_BIN restore after controller-ON test (2026-10-31)

- User provided 18:05 M8S11 and 18:07 M8S00; only controller ON experiments are requested. Complete 845/845 rows, 0 invalid/missed. Five MAX→SOFT strokes with Level2/PI/S149 ON: RIGHT 1838.3ms (S148 ON comparison 1917.6ms), LEFT 1541.7ms (old 1562.2ms), skew296.6ms (old355.4ms); at 180RAW RIGHT leads LEFT by34.4ms (old lags18.4ms). Interpolated UART ~55ms timing, not proof of motor safety/current/coast.
- Aggregate S149 active frames466, requests359, wins254; **all four M8S00_S149_BIN counters zero** due impossible passive condition left_direction<0 AND right_direction<0. D-pad LEFT is left_direction=+1, right_direction=-1. Fix only telemetry guard to >0,<0; add static invariant test, no change to PI/P+D, early lead forecast, CCR/NC/STOP/180RAW/caps.
- Position R2 NC events occurred outside the matched manual D-pad LEFT strokes and did not cause global trip. Do not misdiagnose NC as S149 fault. Keep raw CSV/TXT private.
- CI check must be verified on new fix SHA; current Level2 motor clearance/coast/current independent power cutoff not measured here. CubeIDE clean build/flash and ON-only test require hardware gates; never request repeating OFF.

## M8-S14.10 — speed-adaptive RIGHT terminal SHADOW-ONLY (2026-10-31)

- [USER] Explicitly asked to implement next improvement after S149 ON, and to test controller ON only. No more PI OFF comparisons needed.
- [DATA] 18:13 ON three full LEFT strokes: mean L1560ms, R1801ms, skew241ms; R leads44ms at180RAW but finishes later. S149 terminal 100-180RAW is unboosted; case supports investigating speed-dependent RIGHT taper but DOES NOT establish physical permission to raise PWM near SOFT.
- [SOURCE] Add pure `M8S1410_Plan` bounded hypothetical target `150+2*remaining` RAW/s and <=20CCR candidate within old owner cap, <=40RAW no boost, stale100ms guard. Reuse existing RIGHT AS5600 filtered RAW/s; no second I2C. Passive M8S00_S1410 + 4 bins 180/140/100/60/0 RAW with sample counts, means, proxy and last values.
- [NO ACTUATION] S1410 candidate NEVER fed to owner, CCR, PI, S149 or other motor controllers. No modification to independent STOP/NC/SOFT, existing owner taper, Level2 450/200, PI/S149 boot OFF, startup arm, wheel or R1/R2.
- [GATES] GitHub Actions exact SHA C/static HOST test, handoff17/386 preserved. MCU Clean Build/Flashed SHA, independent power cutoff, current, true post-PWM coast/NC clearance not verified. User wants ON-only safe review when gates met; never claim S1410 improved physical timing yet.

## M8-S15 — kiến trúc điều khiển hai TARGET độc lập trong cùng T (2026-10-31)

- [USER invariant] T LEFT = T RIGHT at a COMMON completion time, angles need NOT be equal; trajectory generator future input from vehicle kinematics. Never confuse one phase parameter with same angle, velocity or PWM.
- [BRANCH] S15 branch `feature/m8-s15-dual-target-common-time` from previous S14.10 HEAD `0bdb4412...`; old branch explicitly requested returned to exact **pre-PI** `bcf6c2a4e122de91ee8fdb864f5fe7cfd10cca5d` (parent of first PI commit), preserve modern history via S15.
- [KEEP] MCU/wheel PI/FF/Voice/PS2 arbitration, steering AS5600 sensors + M8-S00 piecewise calibrated ±45°, limit switches NC, independent STOP/SOFT/stall/direction faults, R1/R2 owners and diagnostics/logger. No automatic change to wheel motion.
- [REPLACE ON S15 PILOT] Single common smoothstep clock and two individually feedback-controlled CCR candidates; old PI/P+D/S149 NOT run in parallel. Same T computed from the slower modeled angle demand; requested too short rejected. Two independent end-goals from existing manual SOFT owner for D-pad LEFT only, generic pure C supports disparate targets. Current real motion owner cannot accept arbitrary external targets yet; future kinematics integration requires validated owner stop-at-interior-angle routing.
- [PRESERVE GATES] 450/200 Level2 cap, +12 CCR rise, 180 RAW no boost, 100 RAW owner coast taper, NC/STOP/EXTI atomic check. Actuation disabled at boot unless all original safety gates and explicit opt-in.
- [TEST] Exact production C host regression, static routing check, 17-section handoff spec; CI after source commit, then CubeIDE Clean Build, flashed SHA and physical stop/current/coast/clearance under independent supply cutoff. Only ON controller tests, no OFF replay.

### M8-S15 CI gate maintenance (2026-10-31)

M8-S15 has exclusive control ownership on fresh D-pad LEFT Level2 pilot. The S14.7 and S14.8 historical static verifiers originally required PI latch start with an exact pre-S15 substring and were misleadingly FAIL after adding the deliberate `steer_s15_latched==0U` guard. Update both verifiers to require this mutual exclusion plus original Level1/2 and other safety checks. **No motor-code change in this gate-maintenance commit**. CI exact SHA must be rechecked. Branch S15 separate from legacy pre-PI rollback.

## M8-S15 — kết quả CSV/M8-S00 19:34–19:35 (2026-10-31)

- **[REPO/CI]** GitHub HEAD nhánh S15 `cee4d8bce562d6c77c36dbe0991caab28b4d8d2b`, Actions run `41200962485` PASS trên SHA đó; job tạo Release SKIP đúng chính sách. Đặc tả 386 dòng và host C/static S15 được kiểm tra, không thay CubeIDE Clean Build, Flash hoặc nghiệm thu motor. Nhánh M7-S15 cũ đã xác minh ở `bcf6c2a4e122de91ee8fdb864f5fe7cfd10cca5d`.
- **[LOG RIÊNG TƯ]** `M8S11_six_motor_20261031_193425.csv` 1071 dòng × 60 cột, board ms 192384–250923, meta complete=True/rows1071/missed0/busy0/tx_errors0/invalid0/sequence_missing0. `M8_S00_20261031_193556.txt` cho thấy `M8S00_S15 enable=1,started=7,frames=844,skip=7,rejectedT=0,T=1200`; `last=0` sau các lệnh khác nên không phủ nhận pilot đã chạy. Log xác nhận **firmware có S15 chạy trên board**, không định danh SHA ELF đã flash.
- **[D-PAD LEFT]** CSV có 7 stroke, 6 stroke đến SOFT ở cả hai trục (`result=11` mỗi bên), 1 stroke nhả trước đích. **Đính chính tên đích:** D-pad LEFT đi từ gần L_MIN→**L_MAX SOFT 1454 RAW** và gần R_MAX→**R_MIN SOFT 216 RAW**; "MAX→MIN" trong ghi chép cũ chỉ mô tả chiều của RIGHT, không phải cả hai trục. Hai stroke đủ hành trình tại board ms 220532 và 227216: LEFT/RIGHT từ mẫu đầu đến SOFT 1995/2443ms (skew448ms), 1938/2607ms (skew669ms). Tại 180 RAW còn lại, RIGHT chỉ trễ LEFT 114/57ms; 180→SOFT mất LEFT 570/513ms, RIGHT 904/1125ms. Trong 100–180 RAW RIGHT giữ 100CCR, 0–40 RAW trung bình ~58/56,6CCR; đây là nơi độ lệch tăng mạnh. [USER] sau đó báo R_MIN→NC còn 3 mm; khoảng hở NC không cần để tính skew/tới T, và L_MIN không phải đích của lượt này. M8-S06 `id=11` ghi riêng LEFT1960/RIGHT2588ms, skew628ms cho lượt sau; sai khác với CSV do cadence ~50–57ms. `id=15` CENTER→MIN ghi LEFT1117/RIGHT1766ms, skew649ms. Không gộp các điểm đầu khác nhau thành một A/B định lượng.
- **[PHÁN ĐỊNH]** Sáu lượt đến SOFT là chức năng riêng từng bên; **chưa đạt yêu cầu hoàn thành cùng T**. `T=1200` trong M8-S00 là session cuối, không phải lịch sử T của tất cả stroke; CSV không có `ref/error/phase` per-row. Pilot chưa route target +35°/+30° hay target góc bất kỳ tới owner, phần đó mới được HOST test. Không thấy FAULT ở M8-S00, `trip=0`/`stop=0` trong CSV; `nc=4/6` xuất hiện trong R2, không phải manual S15. Bốn bánh có target khác 0 ở 31/1071 hàng nhưng không trong bảy stroke LEFT, nên không nghiệm thu sáu motor đồng thời.
- **[CHỜ]** Giữ `Core/` và các giới hạn PWM/STOP/NC/SOFT. Khoảng hở R_MIN→NC 3 mm đã được người vận hành báo; không yêu cầu đo lại chỉ để lặp thông tin đó. Có thể phân tích RAW/CCR/timing từ log hiện tại, không yêu cầu thêm motor hay thêm lượt chạy. Nếu đề xuất sửa T/controller hoặc thao tác phần cứng mới, cần đối chiếu bằng chứng CubeIDE Clean Build, flash SHA và các điều kiện điện/cơ liên quan; chẩn đoán T/ref/error theo từng stroke hiện còn thiếu. Không công khai CSV/TXT thô, không yêu cầu lặp PI OFF.

## M8-S15 — sửa hướng đề xuất sau câu hỏi về encoder (2026-11-01; DOCS ONLY)

- **[USER/ĐỀ XUẤT]** LEFT đang đáp ứng tốt; người dùng hỏi vì sao không dùng encoder của cả hai motor lái làm phản hồi tốc độ. Giữ LEFT hiện tại là ưu tiên cho phương án tiếp theo, không lấy việc kéo dài T và hãm LEFT làm hướng mặc định. Chưa có yêu cầu sửa firmware hoặc chạy thêm motor.
- **[SOURCE/LOG]** S15 đã có phản hồi tốc độ từ AS5600, còn hai encoder TIM4/LPTIM1 chỉ ghi counts/s chẩn đoán >=50 ms, `cpr=0` làm RPM không hợp lệ chứ không mất xung. M8S11 CSV không có encoder lái từng hàng; `denc_*` thuộc bốn bánh. Hai lượt đủ D-pad LEFT có 334/612 ms, tức khoảng 75%/91% skew SOFT, phát sinh sau mốc 180 RAW. RIGHT <=100 CCR tại 100–180 RAW và giảm về sàn50; LEFT <=300 rồi về175. Không kết luận một tham số duy nhất là nguyên nhân vật lý.
- **[KẾ HOẠCH ĐỀ XUẤT]** Ghi T/ref/góc AS5600, tốc độ AS5600 + encoder lái có dấu và timestamp, owner/cap/applied theo stroke; xác nhận tỷ số counts/góc và độ mới theo từng bên/chiều. Giữ AS5600 cho góc đích/SOFT/NC, dùng encoder làm phản hồi vận tốc cho RIGHT trong S15 trước tiên, thử bắt kịp trước 180 RAW trong envelope hiện có và giữ đáp ứng LEFT. T tính theo khả năng thực tế nhưng T dài hơn không tự rút ngắn RIGHT. Nếu các ràng buộc hiện hành không cho RIGHT cùng T, báo không khả thi; bất kỳ đổi terminal profile RIGHT là quyết định riêng, không tự copy CCR LEFT.
- **[XÁC MINH]** Nếu sau này có source mới: HOST/CI đúng SHA → CubeIDE Build → Flash SHA → thử controller ON với cùng mốc đầu và ghi góc, skew, SOFT, NC, khoảng hở R_MIN sau dừng. Không gọi đề xuất này là SOURCE-STAGED firmware, BUILD, FLASHED hay HARDWARE PASS; chưa sửa `Core/`, không công khai log thô, không tạo Release theo push.

## M8-S15.1 — Telemetry-only; RIGHT Level2 ceiling proposal (2026-11-01)

- [USER] LEFT đã tốt, không giảm LEFT để chờ RIGHT. Yêu cầu tăng RIGHT ceiling 100 CCR **chưa tăng PWM thực tế**.
- [SOURCE] RIGHT Level2 200 CCR ACTIVE không thay, 300 CCR PROPOSED khai báo riêng chỉ để ghi báo cáo; không nối vào các hàm owner, envelope hay TIM14.
- [SOURCE] Trace RAM 96 mẫu của stroke D-pad LEFT S15 mới nhất, 50ms hoặc state đổi; lưu T/elapsed, AS5600 RAW/góc/timestamp/speed, encoder signed delta và dt/valid, owner/cap/candidate/actual post-atomic CCR, hai state và NC. M8S00 xuất `M8S151_META` và cặp `M8S151_A`/`M8S151_B` sau disarm. Không đổi M8S11 CSV. Nếu vượt dung lượng báo dropped, dòng cuối STOP được giữ. Không có UART blocking lúc motor chạy.
- [VALIDATION] GCC/helper và static checks tích hợp CI, chỉ gọi HOST PASS sau khi xác nhận đúng SHA. CubeIDE Build, flashed SHA, current/coast/hardware vẫn chưa có bằng chứng. Không tự chạy motor hoặc công bố log riêng tư.

[M8-S15.1 CORRECTION] Chỉnh chỉ escape CRLF của 4 dòng UART M8S151 (không đổi cấu trúc/motor), bổ sung static regression; cần CI đúng SHA. Không cập nhật trần PWM đang kích hoạt.

## M8-S15 — Roadmap MANUAL ANGLE-RELATION + POSITION COMMON-T (chốt 2026-11-01, DOCUMENTATION ONLY)

**Quyết định hiện hành từ người vận hành:** D-pad và joystick RX cần **bám quan hệ góc hai bánh**, không ép đồng tốc góc tuyệt đối hoặc cố T chung khi không biết lúc nhả. Hai cung/hình học khác nhau khiến so RAW, góc đã đi hoặc speed bằng nhau có thể sai. **Giữ dự đoán sai lệch góc P+D, Fast Start S14.3 boot-ON và Level2 boot=2; không hãm LEFT để bù RIGHT**. RIGHT ưu tiên bám quan hệ góc trong cap, đo AS5600 và nghiên cứu encoder đã kiểm chứng. R1 có thể T chung khi khả thi; R2 **chỉ xét T chung từ CENTER của cả hai**, ngoài CENTER sử dụng điều khiển vị trí độc lập và NC-authoritative. Lệnh góc bất kỳ/Ackermann về sau dùng hai target và T chung khi feasible.

**Lộ trình:** S15.1 đã SOURCE/HOST/CI PASS (trace chỉ cho pilot S15, đề xuất RIGHT 300 CCR CHƯA kích hoạt; active 200 CCR); **S15.2 manual relation SHADOW** (bước kế tiếp, no actuation); S15.3 RIGHT-only manual pilot; S15.4 route mode R1/R2 theo điểm đầu; S15.5 target góc bất kỳ/Ackermann; S15.6 hồi quy Gate A và chuẩn bị Gate B riêng. S15.2–S15.6 là kế hoạch, CHƯA hoàn thành. Không có ngưỡng độ lệch góc, hạn hoặc geometry `f` được kiểm chứng. Không tự đổi 180/100RAW cap, +12CCR, STOP/NC/SOFT/PS2 semantics. Xem [kế hoạch S15 chi tiết](milestones/m08/M8_S15_MILESTONE_PLAN_2026_11_01.md).

## Quyết định giới hạn scope S15 và ưu tiên VC-02 (2026-11-01, DOCS ONLY)

[USER] Giữ S15.2 manual angle-relation SHADOW → S15.3 RIGHT-only → **S15.4 R1/R2 mode routing**, sau đó quay lại chức năng **VC-02 điều khiển xe**. S15.5 Ackermann/arbitrary angle tạm hoãn tới khi có động học; S15.6 legacy regression chuyển sang VC-02 integration / Gate A/B, không bỏ an toàn hoặc tuyên bố PASS. Bộ VC-02 hiện có parser/builder/STOP/PS2 priority, nhưng source executor chỉ tiến/lùi thẳng; các lệnh TURN/ANGLE/ROTATE hiện bị từ chối. Không tự nói đã tích hợp đánh lái Voice. Xem tài liệu `docs/milestones/m08/M8_S15_MILESTONE_PLAN_2026_11_01.md` để tiếp tục. Không sửa firmware trong commit này.

## M8-S15.2 implementation (2026-11-01; SOURCE-only)

Manual D-pad LEFT/RIGHT and RX passive angular-relation predictor, calibrated proxy not Ackermann, read-only latest-stroke RAM 96 rows, M8S152 META/A/B after disarm, hypothetical RIGHT output never applied. Level2/Fast Start unchanged; LEFT and RIGHT PWM output remains owner-authoritative. HOST/static CI pending exact SHA, STM32 clean build/flash/hardware not verified. S15.3 not started. See docs/M8_S15_MILESTONE_PLAN_2026_11_01.md.

## S15.2 terminal prediction flag correction (2026-11-01; SOURCE-only)

Last stop frame is forcibly written after manual motor CCR=0; a retained MOVING enum must not make its predictive-feedback eligibility valid. Updated `M8S152_Record` to require `force==0` for moving prediction, and kept shadow output zero in forced stop row. No actuation/owner/Level2/Fast Start/RIGHT300 change. First isolated fix commit failed workflow handoff-contract gate because it lacked paired handoff+roadmap files; this follow-up restores the required documentation. CI full retest needed at final SHA; host pass or code CI != MCU Build/Flash/HW PASS.

## S15.2 PowerShell-only four-run capture — USER requirement (2026-11-01)

Operator requires **only a PowerShell command to receive/file data**, no terminal app/Live Expressions/third-party serial tools. New `tools/capture/capture_m8_s152.ps1` uses built-in .NET SerialPort, listens continuously for FOUR disarmed short-USER M8S00 dumps and saves ONE TXT of M8S152_META/A/B frames. Each manual stroke must be exported before next because S15.2 RAM overwrites last stroke. Script validates kind/direction, end marker, final zero CCR; static and Windows syntax CI introduced. No MCU/owner/PWM behavior change. Read `docs/milestones/m08/reports/M8_S152_POWERSHELL_CAPTURE.md`. No hardware COM validation yet.

## S15.3 RIGHT-only source-stage (2026-11-02; empirical S15.2 completed)

[LOG, evidence] PowerShell S15.2 4 finished tests plus replacement D-pad LEFT: RIGHT later by D-pad LEFT **649ms**, D-pad RIGHT 25ms, RX LEFT **625ms**, RX RIGHT 133ms. RIGHT remains 51 RAW from SOFT when LEFT stops for replacement D-pad LEFT; S14.2 planner counts RIGHT trim44/boost LEFT89/boost RIGHT0 (requests, not proof of applied changes). 96-row recorder complete with dropped0; 4 test collection adequate. [IMPLEMENTED SOURCE CANDIDATE] `steer_s153_right_only_enable=0U` latch only Level2 fresh D-pad/RX, exclusive with S15/S14.7/9 and S14.2; pure helper `steer_s153_right_only.h` boosts RIGHT +<=12CCR within **active <=200 CCR envelope**, only above **180RAW on BOTH axes**, after 12RAW motion on BOTH axes, valid/stale-checked AS5600; never adjusts LEFT or right taper; after-atomic M8S153 diagnostics in M8S00 after disarm. No extra sensor I2C, no UART while motors are on, same PowerShell S15.2 capture. [LIMIT] This cannot correct last 51RAW directly and does not prove RIGHT catchup, may change LEFT response by removing legacy S142 LEFT positive boost: explicit A/B required. [SAFETY] physical current/coast/clearance near R_MIN, independent power cutoff, STOP/NC/SOFT must be proven prior to enabling; default OFF. [VALIDATION] HOST/CI exact SHA and target/hardware status must be independently checked. Read `docs/milestones/m08/reports/M8_S153_RIGHT_ONLY_STAGE_2026_11_02.md`.

[S15.3 CI validator follow-up, 2026-11-02] First check failed in `tools/verify/verify_m8_s153_right_only.py` because it looked for a nonexistent `Steering_PositionUpdate(void)` delimiter after the correct manual function; corrected the static function-slice to start at the actual manual definition and continue to EOF. This is verifier-only; no MCU source/behavior changed. CI exact new SHA remains required.

[REFINEMENT 2026-11-02] S15.3 owner-split preservation: invoke existing S14.2 calculation with a **separate unused RIGHT temporary**, retain its LEFT output or LEFT baseline max (never taper LEFT below baseline), and then invoke S15.3 to update **only actual RIGHT PWM** from original RIGHT baseline. Do not interpret historical S142 trimRf counters as applied RIGHT trimming while S15.3 is latched; inspect M8S153 appliedFrames and post-atomic M8S152_B. This preserves original LEFT response more faithfully than bypassing S14.2 entirely. No additional I2C; extra calculations while opt-in mode is ON must be profiled for PS2 latency.

## S15.3 actual STM32CubeIDE build failure and fix (2026-11-02)

Operator's **real CubeIDE build** of SHA `0cb9df9` failed in `Core/Src/main.c`: S15.3 function appeared at line 3422 **before** declaration of `Steering_PositionRawInRange(uint8_t,uint16_t)` at line 4071 and **before** `#define STEER_MANUAL_MOVING 1U` at line 5553. GCC reported 3 errors, 1 warning. Previous HOST/CI success did not compile full STM32 `main.c`: **do not call 0cb9df9 target build PASS**.

**Fixed source:** move the entire unchanged `Steering_S153RightApply` function down to immediately before `Steering_ManualUpdate` (after state macros and Range function). No motor-control algorithm, gating, PWM, logging or PS2 owner edits. Add explicit static source ordering check to `tools/verify/verify_m8_s153_right_only.py`. Verify CI exact updated SHA, then operator re-runs STM32CubeIDE Clean Build; cannot claim target PASS until this is reported. Physical safety/current/coast gates remain pending; keep `steer_s153_right_only_enable=0U`.

## 2026-11-02 — Build provenance for future M8S00/PowerShell logs

[USER LOG] `M8S152_four_tests_20261102_140417.txt` contained M8S153 `enable=0,last=0` and D-pad LEFT finishL=2006ms finishR=2534ms (RIGHT +528ms), 46 rows dropped0, but **NO firmware SHA**. Therefore exact flashed commit UNKNOWN and NOT S15.3 active. [SOURCE] New MCU `M8S00_FW,proto=1,sha=<full40>,dirty=0/1,branch=...,builtUtc=...,target=STM32F767ZI` emitted ONLY inside gated post-disarm M8S00 dump; `Core/Inc/firmware_build_id_generated.h` is generated/ignored and required for `main.c` compilation. Both Debug/Release `.cproject` prebuild invoke native Windows PowerShell `tools/stamp_firmware_build.ps1` to read exact Git HEAD + dirty + timestamp, fail closed without Git. No source SHA hardcoded in a self-referential commit. `capture_m8_s152.ps1` defaults expected SHA to current repository HEAD (or explicit -ExpectedCommit full40), checks each actual MCU identity, errors on missing/mismatch/dirty while preserving TXT; no serial apps/Live Expressions. SOURCE/CI don't prove CubeIDE prebuild in operator's setup or actual flash. [DOC] `docs/milestones/m08/reports/M8_FIRMWARE_LOG_IDENTITY_2026_11_02.md`. [KEEP] all controls, S15.3 boot OFF, STOP/NC/SOFT and PS2/VC-02 intact. [NEXT] Clean Build exact SHA, verify STAMPED console and generated header, program that ELF, capture first physical M8S00_FW; never reinterpret old logs as SHA-proven.

[2026-11-02 identity CI fix] First Windows PowerShell parser failed on interpolated `$complete:` in new capture warning (PowerShell treats colon as drive syntax). Replaced with `${complete}:`; firmware C and actual motor routing untouched. Await CI exact new SHA and CubeIDE clean build.

[FW identity CI parser correction, 2026-11-02] Windows runner found two more literal `$complete:` variable-colon interpolations in FW DIRTY/UNKNOWN warnings. Both now use `${complete}:`. No firmware/control changes. Require parser and end-to-end Windows stamping CI PASS at final exact SHA.

[FWID Windows runtime correction 2026-11-02] First script runtime under Powershell 5.1 failed: parameter default `Split-Path -Parent $PSScriptRoot` evaluated with empty `$PSScriptRoot`. Revised `param([string]$RepoRoot = '')` and after binding derive root via `$MyInvocation.MyCommand.Path`. This is build tooling only; no MCU algorithm change. Require Windows runtime stamp CI PASS and actual CubeIDE Clean Build.

## 2026-11-02 — PowerShell four-run S15.2 capture restored (host only)

[USER] 16:06 power-shell session received 4/4 complete frames (D-pad LEFT/RIGHT, RX LEFT/RIGHT), MCU reported SHA 815231a6f49d129f409a813925d6984fad643ad0 dirty1; old checker marked invalid4 due only to dirty from STM32CubeIDE tracked prefs. TXT preserved on user's PC, not published. [SOURCE] Updated capture script removes git rev-parse check in receiving path, retains MCU M8S00_FW source SHA per frame, treats dirty1 as warning not capture failure; optional unverified manual label and optional explicit ExpectedCommit. Structural four-run/zero PWM checks unchanged. [FIRMWARE] unchanged, flashed prior firmware still usable with new capture script, no CubeIDE Build/Flash needed. [SAFETY] S15.3 still OFF, RIGHT<=200, LEFT/STOP/NC/SOFT untouched; no active S15.3 PASS, current/coast and ~3mm R_MIN clearance gating unchanged. [VALIDATION] CI exact new SHA required, operator still must provide actual TXT for analysis.

## 2026-11-03 — AS5600 live-debug read displacement; CENTER LEFT 1886

[OBSERVED BY USER] S15.1 commit 17ff3d7 in CubeIDE on actual chassis CENTER produced valid LEFT1873 RIGHT665, while newer firmware S15.3 OFF Live Expressions showed invalid 19968 and 39175; PWM fine initialized85 appeared 21760, fine entry15 appeared3840. The hex values fit a one-byte displaced debugger read, but target data-path corruption and wrong ELF remain to be excluded. [SOURCE CHANGE] Add passive 32-bit RAW mirror variables updated from the same already successful I2C reads, plus M8S00_AS5600 disarmed UART crosscheck; preserve original 16-bit RAW used by motor controllers, 12-bit masked AS5600 driver, no I2C writes or extra I2C reads, STOP/NC/SOFT and owner logic. [CAL REQUEST] Change LEFT CENTER compile constant1873->1886; RIGHT remains662. Old S15.1 remains historical 1873; must validate mechanical center before any motor acceptance. [VALIDATION] CI to be checked at SHA, actual CubeIDE/flash/new MCU raw proof outstanding; do not claim active S15.3 safety PASS. RIGHT R_MIN ~3mm/current/coast still not accepted.

## 2026-11-03 — RIGHT R_MIN 50-to-60 CCR tail floor staged boot OFF

User suspects last-100RAW RIGHT terminal PWM floor50. 2026-11-03 a85438e baseline D-pad LEFT RIGHT lag396ms and RX LEFT lag517ms. Source-only pilot adds opt-in boot OFF right-min-only terminal floor60 (50 production baseline retained) and stopped-only M8S15_TAIL60 candidate telemetry. Never exceeds existing pre-taper owner, no new I2C, no LEFT, RIGHT_MAX, R1/R2 or STOP/NC/SOFT change. Fresh Level2 command latch and no competing mode. **DO NOT ENABLE for powered trial** until independently measured physical power cutoff, motor current/temperature and coast vs R_MIN→NC ~3mm clearances. S15.3 remains OFF; host CI and MCU compile/flash/hardware separated.

## 2026-11-03 — Fix default RIGHT R_MIN floor 60 trial to ON as explicitly requested

The operator rejected the prior boot-OFF candidate 9418d4a. Source now initializes `steer_right_min_tail60_trial_enable=1U` so each **new qualifying** Level2 manual D-pad LEFT/RX LEFT stroke uses the 60 vs 50CCR last-100RAW taper when safety/ownership permit; note this is not a flat 60 across the entire last 100RAW, but replaces the 50CCR taper floor. All control ownership, STOP/NC/SOFT, zero CCR stop, LEFT, RIGHT MAX, S15.3 boot OFF, R1/R2 and cap200 unchanged. More PWM near R_MIN may increase coast into the historical ~3mm NC gap; current/coast/external cutoff not measured, so full powered ON test remains gated. No target firmware build or flash proven by HOST CI.

## 2026-11-03 — Restore 50CCR baseline and optimize middle-stroke S15.3 RIGHT R_MIN

User explicitly requested deleting ALL failed 50→60CCR experiment source, not simply disabling. New forward-only firmware starts from a85438e 50CCR main.c (LEFT CENTER1886, RIGHT662, AS5600 RAW32 preserved); no `steer_right_min_tail60`, changed taper or M8S15_TAIL60 log. Historical commits remain. Based on 50CCR logs (D-pad LEFT RIGHT late 396/440ms, RX LEFT 517/561ms), S15.3 old positive-angle threshold missed mid-stroke D-pad LEFT proxy -20..-50pm despite late RIGHT; S14.2 frequently planned RIGHT trims. Pure S15.3 R_MIN-only early virtual +80pm preview now limited to each axis 320<remaining<=650RAW, max+12CCR under existing owner/cap, no changes to LEFT, RIGHT MAX, <=320RAW preview, <=180RAW terminal veto, STOP/NC/SOFT or last100RAW floor50. S15.3 boot OFF; disarmed M8S153 adds earlyFrames and avoidedReductionR for independent diagnosis. HOST static/pure C, actual CubeIDE build, FLASH, powered A/B acceptance must be reported separately. Old 60 notes are superseded historically.

## 2026-11-03 19:09 — S15.3 activated for R_MIN only

Faf628b 50CCR source logged S15.3 OFF all 4 runs. D-pad LEFT RIGHT did not reach SOFT (RAW225 vs216 at3157ms); other skews DpadRIGHT73ms RXLEFT541ms RXRIGHT109ms. Legacy S14.2 right trim proposals 41/27/57/23 per run. New source sets S15.3 boot ON but only latches new Level2 RIGHT->R_MIN D-padLEFT/RXLEFT; opposite direction remains original S14.2. Middle preview both remaining in (320,650]RAW <=12CCR; <=180RAW no S15.3 boost, terminal floor50 unchanged; LEFT/NC/STOP/SOFT unchanged. Need target clean build/flash and ON log to validate, no success claimed.

## 2026-11-03 — Update RIGHT R_MIN boot default 166→195 per operator (observed NC 195..197)

Operator confirms new RIGHT R_MIN physical contact RAW ranges195..197, chooses deterministic 195. Update main.c `steer_cal_right_min_runtime=195U` and R2 bounded approach `steer_pos_right_r2_target_raw=195U`; RIGHT D-pad/RX R_MIN margin50 unchanged yields SOFT=245 instead of216, early PWM zero by29RAW, 48..50RAW separation from observed NC. RIGHT CENTER662/MAX1029, LEFT CENTER1886 and all LEFT/R_MAX unchanged; 50CCR taper, S15.3 R_MIN-only ON, NC/STOP/SOFT and R2 NC-only completion unchanged. SELECT complete scan may override runtime min. New HOST CI geometry verifier; require actual CubeIDE Build/Flash and inspect M8S00_CAL_RUNTIME minR195 r2R195 plus M8S00_STEER softR245, then compare four-run arrival and M8S153 request/applied. Prior lag not proven solely due to old endpoint error.

2026-11-03 verifier follow-up: static right-RMIN guard needle corrected to actual C OR-subclause; this changes no firmware logic. RMIN boot195, R2 ref195, soft245 remain unchanged.

## 2026-11-03 — S15.3 RMIN ETA-only mid-stroke candidate from 19:33 evidence

With RMIN195/SOFT245, D-padLEFT RIGHT late220ms, RXLEFT late363ms, S15.3 ON but request/applied/early=0 because old ePred filter rejects all mid-frame samples. M8S152 velQ is q-permille/s, not raw/s. New active S15.3 estimates ETA from conversion rawSpeed=velQ*(moved+remain)/2000 and last180RAW measured tail L484/R886ms (mean of TWO 19:33 trials). Requires BOTH remaining (320,650]RAW, plausible full spans700..1000, both positive vel>=250q/s, ETA_R-ETA_L>60ms. RIGHT extra floor((lag-60)/16) capped+12CCR under owner/envelope; no S15.3 boost at <=320RAW including old reactive policy, last100RAW terminal floor50, LEFT, RMIN195, SOFT245, STOP/NC and R2 unchanged. Added disarmed M8S153 etaFrames/peakEtaLagMs. Two replay C tests and guard/property test. HOST CI vs target Clean Build/Flash and motor improvement distinct.


## 2026-11-03 — S15.3D diagnostic firmware, milestone still BLOCKED

19:59 OFF vs 20:01 ON matched-source A/B (f790f48, RMIN195 SOFT245) **did not produce a valid full comparison**. OFF D-pad LEFT RIGHT+385ms and RX LEFT RIGHT+660ms, but RX RIGHT LEFT fault13 STALL 1RAW from its SOFT. ON D-pad LEFT RIGHT fault13 at RAW257 vs target245 despite 31 applied ETA increments, RX LEFT incomplete stopCode5 despite 38 applied increments; other ON directions completed. Neither clean 4/4, so S15.3 NOT PASS. The cause of terminal stalling is not established; a fault also occurred in OFF, and stopCode5 is a neutral/reversal interlock rather than a stall.

New S15.3D diagnostic source changes **boot S15.3 default to OFF** while preserving opt-in ETA source, with no changes in LEFT/S14.2/RIGHT geometry, 50CCR terminal floor, 650ms stall, STOP/NC/SOFT or atomic PWM. Before manual fault own-axis CCR cutoff, one-shot `M8S153_FAULT` captures per-axis RAW/goal/remain/best/progress+sensor age, speed, encoder delta, PWM owner and actual CCR, NC and ETA latch. `M8S153_STOP5` records whether stopCode5 came from neutral-required or direct reverse. Export only via existing fully-disarmed M8S00 four-run PowerShell UART. Pure C HOST and source safety verifier added; target CubeIDE Build/Flash, runtime diagnostic evidence, motor mechanical/current/coast/cutoff inspection still PENDING. Further S15.3 tuning and three-mode A/B are deferred until those gates. **Do not advance S15.4 or VC-02 steering integration as passed.**

**UART gate note:** M8S00 without stop/fault/cal/joint event returns status3 (no frame), so a pure boot+USER dump is not a reliable test of new diagnostics. Do not deliberately force stall to obtain data. The PowerShell four-run capture remains gated by actual legitimate safe manual strokes and post-disarm USER.


## 2026-11-03 — D-pad/RX one-command NC departure repair
[USER] D-pad and RX need second press after first NC release; R1 is normal.
[SOURCE] Source-staged manual-only change: ESCAPE maintains original bounded AWAY PWM until 120ms clean NC release then MOVING without SETTLING. Own-origin EXTI edge in ESCAPE retains local CCR0 for entire pass, resets release timer; target, dual, wrong NC still fault. 1s escape, STALL650, STOP/hard/soft/atomic checks, R1/R2/SELECT, S14.2/S15.3 and RIGHT RMIN195/SOFT245 unchanged.
[TEST] tools/verify/verify_m8_manual_nc_escape.py static+actual C host test, Actions job. Exact SHA CI, CubeIDE Clean Build/Flash, physical 4 NC + independent cutoff and one-press outward bench observation all pending separately. S15.3D blocked by different STALL; do not advance S15.4/VC-02.


[2026-11-03 NC repair verification follow-up] At cc82185 own manual NC HOST extracted C PASS, but verify-handoff overall failed solely because S15.3D source verifier depended on the removed comment marker 'After a bounded departure'. Correct S15.3D verifier to extract Steering_ManualAxisFault by balanced C braces, not prose. Firmware unchanged; exact next SHA CI required. Target Build/Flash/physical acceptance still not proven.

## 2026-11-03 — S15.3 Mode B RIGHT trim isolation staged
Source-only trial, ETA still default OFF. Latest ETA-OFF 20:36 evidence 2/4 completed: RIGHT code13 at RAW257/CCR56 and RAW255/CCR55, SOFT245, progress661ms, NC0. Source boot mode1 selected on new Level2 RIGHT->RMIN manual stroke, discards S14.2 RIGHT trim while keeping LEFT positive boosts and RIGHT independent owner. Mode0=legacy, mode2=pre-existing S15.3 ETA only when separately enabled. New M8S153_MODE post-disarm UART; static verifier and CI. Never raise terminal floor50 or alter STOP/NC/650ms STALL/geometry; independent power cutoff/current/coast and new 4-run verification necessary. S15.3 BLOCKED, S15.4/VC02 pending. See docs/M8_S153_TRIM_ISOLATION_2026_11_03.md.

## 2026-11-04 — PS2 raw/decoded button diagnostic before any remap
User reports physical L1/L2/R1/R2 displayed as next uint8_t field in Live Expressions; four pairs match exact 1-byte struct displacement. PS2 driver itself maps conventional bit positions. L1/L2 powered spin separately requires both physical MIN NC inputs and MAX clear (0x06), else ps2_spin_nc_block_frames increments. Source adds passive 32bit raw PS2 byte3/4 pressed mirror and decoded/seen masks, actual ps2.c C-host 16-key layout regression, docs/milestones/m08/reports/PS2_BUTTON_LAYOUT_AUDIT_2026_11_04.md; no steering/wheel mapping, STOP/NC/SOFT or S15.3 behavior altered. Need exact SHA CI and motor-power-isolated CubeIDE/flash and paired physical button traces to distinguish debugger vs receiver. No hardware acceptance claim.

## 2026-11-04 — S15.3 shadow early-phase trim, based on fe4c58f mode1
After user mechanical NC repair, latest 12:51 log fe4c58f dirty1 shows ONE D-pad LEFT Level2 mode1 stroke: LEFT finished1741ms RIGHT1994ms (RIGHT+253ms), faults0 NC0 and bypassed 66 legacy RIGHT trim proposals. Midway RIGHT leads normalized relation as far as -291 per-mille; LEFT is capped at450 CCR and cannot just increase further. RIGHT near SOFT245 must preserve floor50 and original slow approach because real cutoff/current/coast and historical NC gap are not certified.

Source creates a distinct far-zone alternative phase-shaping candidate: M8S153_FarTrim pure C subtracts at most16 CCR from RIGHT owner, never below floor50, only while BOTH axes remain strictly >420RAW from independent SOFT and both valid fresh AS5600 Q feedback confirm current AND predicted start-relative RIGHT lead >120permille; fades to zero between548 and420RAW. Shadow calculation boot ON; real actuation OFF and latched only for a fresh Level2 RIGHT->RMIN mode1 stroke. Original fe4c58f mode1 output therefore unchanged by default. Extra M8S153_FAR post-DISARM proposed counters, actual host C property regression and stage documentation. The pilot could aggravate RIGHT late arrival and is not approved for powered testing without independent electrical/mechanical safety gate and real A/B. No PS2 button remap/change, STOP/NC/atomic, STALL650, RMIN195/SOFT245, RIGHT terminal50, R1/R2, opposite direction, S15.4/VC02 unchanged. HOST CI is not MCU/flash/physical acceptance.

## 2026-11-04 — Revert unauthorized S15.3 LEFT ETA Pacing completely
The operator rejects ALL intentional PWM LEFT reduction / holding / slowdown for manual synchronization (explicit original source of truth docs/milestones/m08/M8_S15_MILESTONE_PLAN_2026_11_01.md, "LEFT" rule, S15.3 RIGHT-only rule and no skew PASS through LEFT slowdown). We incorrectly staged a speculative algorithm in commits b21a973..0ad0040 that could reduce LEFT by up to72CCR, even though its output was boot-OFF and shadow-only. This did NOT respect the operator's requirement. Corrective forward commit restores the exact f2137556 main.c motor-control implementation and associated original workflow/test files, REMOVES Core/Inc/steer_s153_left_pace.h, tools/verify_m8_s153_left_pace.py, docs/M8_S153_LEFT_ETA_PACING_2026_11_04.md, and M8S153_PACE telemetry. Existing f2137556 S15.3 mode1 remains baseline, RIGHT independent owner and LEFT boosted-only relative to owner; new far RIGHT shadow remains default apply OFF. Add host source guard to ensure prohibited LEFT ETA pacing is absent. No deliberate LEFT trim in S15.3 mode1; do not infer this means all historical code is cleared: legacy Core/Inc/steer_s142_sync.h still contains conditional trim_l for other S14.2 paths and requires separate review against this operator rule, not unapproved silent modification. 4/4 completion was real but 7.18%/7.00%/19.29%/14.46% arrival difference remains unresolved; NOT under2%, no physical safety PASS.

## 2026-11-04 — USER chốt bảng 49 lệnh VC-02 cho thử S15.4
Theo 4 ảnh Product management → Control details: 49 command word đều UART1_TX, Send it; bảng nguyên các byte HEX/bit được commit tại `docs/milestones/m08/reports/VC02_OPERATOR_COMMAND_MAP_2026_11_04.md`. A4 = Rotate left, A7 = Rotate right mới (không A8); A5/A6 Turn; B0 = Zero degrees và center (hai alias); B1..B9 các mức 5–45°; C1..C5 speed; D0 XX duration 5–120s bước5; F0 Clear và FF STOP. USER đang **chuẩn bị** build và flash VC-02 — chưa có xác minh module đã nạp/byte đến STM32. **S15.4 sẽ đánh giá thông qua VC-02 với giá trị góc**; không tự nói góc bánh vật lý đã được xác lập. `vc02.c` chưa decode A7, A4 chưa có hướng; B0 đang là Voice_SetStraight, không phải physical CENTER. Voice executor vẫn chỉ tiến/lùi thẳng. Commit docs-only; motor/S15.3/NC/STOP giữ y nguyên, S15.4 chưa PASS.

## 2026-11-04 — Operator-approved S15.4 Independent Voice Command Contract
User explicitly changes design: A2/A3/A4/A7 wheel drive/spin require D0 XX duration to execute; A5/A6 plus B0..B9 steering angle completes immediately without duration, two independently calibrated LEFT/RIGHT targets determine speed/time feasibility. B0 alias center requests center position. Voice wheel and steering can coexist; STOP FF or PS2 input must cancel both groups' pending/ready/active commands, no automatic replay. A PS2 input used to cancel Voice does NOT actuate until all buttons release, both sticks neutral with valid Analog PS2; new press/push only. Existing PS2 continuous holds remain valid after new edge. `Core/Src/main.c` is NOT IMPLEMENTED for this: one monolithic voice command requires movement and D0, executor calls Turn_Motors_Stop; `Core/Src/vc02.c` does not decode A7. Full state/safety/test spec in `docs/milestones/m08/reports/M8_S154_VC02_INDEPENDENT_COMMAND_CONTRACT_2026_11_04.md`; map source in `docs/milestones/m08/reports/VC02_OPERATOR_COMMAND_MAP_2026_11_04.md`. No MCU control code changed in this docs-only commit. S15.4 not PASS; VC02 flash screenshot COM3 download complete is not end-to-end UART or motor proof.

## 2026-11-04 — [USER] S15.4 Speed độc lập và Voice Rotate tuần tự R2→Spin
**Ưu tiên yêu cầu mới**: C1..C5 từng lệnh speed hoàn chỉnh, không cần TIME và không tự chạy motor. A4 Rotate left và A7 Rotate right vẫn **cần TIME**, khi hợp lệ phải yêu cầu **R2-position trước**, xác nhận cả NC MIN vật lý & MAX clear rồi mới spin bốn bánh: **A4 → L2 (spin -1), A7 → L1 (spin +1)**. Lúc R2 chưa xong, không quay bánh. Không biến lệnh Voice thành giả lập PS2 raw input; tái dùng safe position owner, NC/STOP/atomic và wheel spin owner hiện hữu. Mọi thay đổi STOP/PS2 cắt cả pha chuẩn bị và pha xoay. Giới hạn độc lập voice wheel/steer: Rotate cần steering owner để đặt tư thế R2, nên không thể cho steering angle command xung đột ghi đè/được thực thi đồng thời. Mốc đếm duration từ lúc spin thật sự bắt đầu là đề xuất triển khai, USER chưa nói rõ điểm bắt đầu. Tài liệu trạng thái/kiểm thử chi tiết docs/M8_S154_VC02_INDEPENDENT_COMMAND_CONTRACT_2026_11_04.md. Ghi rõ chưa code hay hardware PASS.

## 2026-11-04 — VC02-I1 source implementation, pre-S15.4 sync
Operator requests to implement full VC-02 command scheme FIRST, validate it, THEN start S15.4 steering-speed synchronization. Staged source: Core/Src/vc02.c A7 decode; Core/Inc/voice_s154_route.h pure target/NC/duration; Core/Src/main.c splits four-wheel TIME from turn+angle/standalone CENTER, C1..C5 independent speed, Voice R2 NC physically verified before L2/L1 spin; PS2 first input cancels Voice streams and requires fresh analog neutral before next input, STOP FF cancels all. Angle target command4 uses existing position owner per-axis (AS5600+NC+atomic PWM), no manual S15.3 changes; per-axis normalized shaft targets are NOT certified 5..45 physical wheel degrees. All new powered VOICE steering/pivot paths boot OFF through voice_pos_enable/voice_angle_mapping_enable/voice_pivot_enable=0. Existing four-wheel forward/back mode unchanged. Two actual-C HOST verifiers + CI added; target CubeIDE Build, flash MCU, VC-02 real UART, safety cutoff/current/coast and powered tests NOT certified. S15.4 common-time/speed sync not implemented until I1 verified. Detailed documentation: docs/M8_VC02_I1_IMPLEMENTATION_2026_11_04.md.

[2026-11-04 VC02-I1 expanded HOST coverage] Third verifier tools/verify/verify_m8_vc02_executor.py compiles source Voice_StartExecution/Voice_ExecuteMotorControl/Voice_S154CancelAll with HAL and sensor-owner stubs. Checks no physical motion when Voice boot enable=0, R2/physical NC before spin, right/left L1/L2 sign, 400CCR spin limit, R2-only waiting before timer, missing NC/timeout fail closed, STOP cancels steering and wheel, and forward/back independent of steering. Actual C state simulation is not target CubeIDE/flash or real hardware, NC electrical timing and motor cutoff remain pending. Implementation doc docs/milestones/m08/reports/M8_VC02_I1_IMPLEMENTATION_2026_11_04.md remains scope source.

[2026-11-04 VC02-I1 host test-only repair] First 8ca3d8c run failed in the newly added mock executor-C verifier: mock variable voice_last_build_result undeclared plus vacuous unsigned >=0 assertion. Updated only tools/verify/verify_m8_vc02_executor.py with missing mock and meaningful test; firmware motor source unchanged, rerun exact SHA Actions. This is not a CubeIDE/physical outcome.


## 2026-11-04 — VC02 PLC latest-command source implementation branch (from e96ad4f)

- [USER] Đã duyệt quy tắc PLC latest-wins trên các câu chưa đủ thành phần, F0 xóa chỉ vùng nhớ lệnh dở, FF/PS2 hủy cả hai owner và yêu cầu nhả neutral rồi input mới.
- [SOURCE] Nhánh mới `feature/m8-vc02-plc-latest-command` từ chính `e96ad4f`, giữ các nhánh cũ nguyên trạng. Main: latest-wins MOVEMENT/A5-A6/angle partial, cả 2 thứ tự ghép, thời hạn 20s trên từng vùng; F0 pending-only; STOP/PS2/owner còn nguyên; neutral thêm toàn bộ nút và trục. USART6 thô có các counter độc lập decoded event.
- [SOURCE] Sau yêu cầu triển khai thực tế của USER, ba cờ Voice route được bật ở nhánh thí nghiệm để dùng chức năng; `steer_safety_motion_permit` vẫn boot 0 và PS2 START arm với NC/AS5600/neutral mới cấp quyền. Không sửa S15.3 active gains, không tự kết luận an toàn vật lý từ CI.
- [TEST/PENDING] HOST exact-source test builder/decoder/executor yêu cầu exact-SHA CI PASS. STM32CubeIDE Clean Build, flash đúng SHA, đo UART/NC/STOP và powered arrival đều CHƯA THỰC HIỆN. S15.4 common-T chưa code.

## 2026-11-04 — Continuous expiry of incomplete VC-02 PLC registers

- [SOURCE] Main loop now calls Voice_PendingExpire() even with no incoming UART event; stale partial wheel/steer state clears independently at 20s, with no effect on committed or active motor owners. No PWM/safety bypass.
- [CI] Requires exact-SHA handoff/milestone update in same checked range; initial main-only incremental commit 9ec079c failed context policy correctly (not a C compiler failure). Verification to be rerun after this documentation fix.


## 2026-11-04 — VC02 live wheel speed while current movement active

- [USER] SPEED C1..C5 must change active four-wheel speed **during** the existing Go forward/backward/Rotate+TIME, not only the next command. No requirement to reset TIME or alter direction/steering speed.
- [SOURCE] `Voice_ExecuteMotorControl` now reads updated `voice_speed_mode` for active wheel each cycle, recomputes signed FORWARD/BACKWARD target through existing shaper/PID and uses updated level for protected rotate spin; pre-R2 speed changes never spin early. `voice_speed_active_update_count` exposes application via Live Expressions.
- [SAFETY] ROTATE still caps speed at 400 CCR; C2..C5 saturate to the same spin target; unchanged NC/R2, STOP, PS2 owner, 20s partial timeout, F0 pending-only, independent steering. No PID/ramp changes or new firmware preflight grants.
- [TEST] Actual production C executor host regression includes live speed change up/down, signed reverse, BOTH spin directions/physical NC loss, unchanged TIME and inactivity. CI exact new SHA is required. STM32CubeIDE/flash/hardware tests still pending.


## 2026-11-04 — Experimental braking-policy swap isolated from a1396e7d

- [USER] Wants to retain a1396e7d as exact rollback point. Trial branch `feature/m8-vc02-stop-ps2-brake-swap` created FROM a1396e7d; original branch and commit unchanged.
- [SOURCE] Spoken FF Voice STOP now cancels Voice and requests existing M6 soft zero-target ramp for wheels. Control arbitration STOP stays latched until existing wheel-stopped guard is true; PS2 takeover while Voice active/pending OR during FF coasting immediately calls the pre-existing emergency wheel/steering stop and requires neutral+fresh PS2 input.
- [SAFETY] Existing NC/EXTI/safety-trip and RF-loss emergency paths preserved. During RF-loss in a braking spin, hard stop remains. Soft STOP does NOT serve as physical E-stop. No PWM, PID or S15.4 changes.
- [TEST] `tools/verify/verify_m8_vc02_stop_swap.py` compiles actual affected C, is wired into `.github/workflows/context-handoff-release.yml`. GitHub exact-SHA CI required. STM32CubeIDE Clean Build/Flash/physical brake measurement not yet verified.

## 2026-11-04 — STOP/PS2 HOST test compilation correction

- [TEST] Dedicated actual-C arbitration stub now defines pre-existing `steer_test_running` flag after exact-SHA CI caught its absence. Production firmware remains unchanged. Run the next exact-SHA CI for definitive test result.


## 2026-11-04 — Auto-ARM from sensor/NC preflight, START reserved for future logging

- [USER] Remove manual START ARM permanently; when unmet *non-latched* sensor/neutral/NC/wheel-stop conditions clear, ARM must become 1 automatically, not via another button. New branch feature/m8-vc02-auto-arm-guarded created from exact 536796e2051d6b43f0fb18532f48b85616e2100f; prior feature branch and a1396e7d untouched.
- [SOURCE] Steering_PS2ManualArmUpdate polls full PS2 neutral, wheel stop, four valid/noncontradictory NC, dual AS5600 transport+magnet+envelope and priority/owner guards every 500ms until successful. Then grants steering motion permit/manual+position enables; no motor request is generated by ARM. PS2 RF loss disarms and reconnection requalifies without START. START removed from PS2 takeover recognition.
- [SAFETY] Latched steer_safety_trip_latched is intentionally NOT cleared; it is still an error even if sensor readings return to normal and blocks automatic ARM. No automatic safety-trip reset; physical NC/fault emergency remains hard-cut. Boot permission remains 0 before preflight; no new hard safety bypass.
- [LOG TODO — next commit, not done] Repurpose PS2 START for RAM log capture/start-stop; existing RamLogger_ButtonUpdate USER trigger remains exactly as before.
- [TEST] Added tools/verify/verify_m8_vc02_auto_arm.py (production C functions in HOST) and workflow step, auto-retry after transient failures, fault latch, START not takeover. Exact SHA CI PASS required; CubeIDE Clean Build, flash, powered motor test not done.


## 2026-11-04 — Strict VC02 phrase order; discard orphan TIME and ANGLE

- [USER] VC-02 occasionally recognizes only D0 TIME or B1..B9 ANGLE but misses the leading movement/turn command; the parameter must NOT be cached to cause unintended motor motion as soon as the primary command is repeated.
- [SOURCE] New branch `feature/m8-vc02-strict-ordered-phrases` starts at last exact PASS SHA `9a315915129e5b577845a9e5806d27e86c467f6c`, leaving original auto-ARM and stop-swap branches intact.
- [SOURCE] Each new PRIMARY A2/A3/A4/A7 clears pending wheel group entirely before setting movement; A5/A6 clears pending steer group entirely before setting turn. Orphan D0 XX or B1..B9 ignored; B0 standalone CENTER remains. D0 and B1..B9 now MUST follow their corresponding PRIMARY in the same live pending phrase. The two groups remain independently executable and unaffected by one another.
- [SAFETY] All accepted/active owner commands still protected from overwritten pending input; F0 pending-only, FF soft-wheel STOP, PS2 hard takeover, C1..C5 live, R2/NC spin, guarded auto-ARM and physical faults unchanged. No PWM/PID/S15.4 changes.
- [TEST] Actual-C HOST `tools/verify/verify_m8_vc02_command_core.py` assertions updated: missed primary cannot cause premature motion; new primary clears stale parameter and same-primary resets as well; expiry and independent groups. Integration static checks updated in `tools/verify/verify_m8_vc02_i1.py`. Exact-SHA CI is required; no CubeIDE build/flash/physical tests performed.


## 2026-11-04 — Static check follow-up for strict-phrase parser

- [TEST] GitHub CI found a static test formatting mismatch: actual C clears `duration_valid = 0U;` and `angle_valid = 0U;`, while the test expected tokens without spaces. Updated `tools/verify/verify_m8_vc02_i1.py` exact source checks; production parser was not changed in this follow-up.
- [CONTEXT] Synchronized context handoff and milestones under the repo's exact-SHA code-change contract. Real C HOST command test and full CI remain verification gates; no CubeIDE build/flash/hardware PASS inferred.


## 2026-11-05 — VC-02 steering 45 physical NC endpoints, 5–40 calibrated RAW interpolation

- [USER] Operator approves 0 CENTER, 5–40 interpolated proportionally between CENTER and calibrated MIN/MAX, and 45 only after corresponding physical limit switch. NC mapping: LEFT45 L_MAX+R_MIN, RIGHT45 L_MIN+R_MAX. Default soft margins may not redefine 45°.
- [SOURCE] New isolated trial branch `feature/m8-vc02-45deg-nc-endstops` created from exact `b407c0dbb9f40c2843763483f55ce5bee936990b`; original branches untouched. `VoiceS154_AngleGoals` takes calibrated runtime physical MAX/MIN rather than manual SOFT endpoints; 5..40 continue protected RAW command4; 45 uses command5 with expected NC.
- [SAFETY] ISR always zeros corresponding CCR. Expected NC is recognized at initialization, early IRQ, late IRQ and atomic GPIO recheck. Unexpected/dual NC stays error. No RAW-only arrival for 45: reach calibrated boundary without NC -> local fault, timeout/stall unchanged. BOTH axes need physical NC result3 to report Voice45 success. R2 MIN-only behavior unchanged. Voice45 also requires stopped drive wheels. No increased duty, no longer approach beyond known endpoint, no tuning changes.
- [TEST] New exact-production-C HOST NC helper/edge validation `tools/verify/verify_m8_vc02_45_nc.py` plus updated command-core/route kernels and exact-SHA workflow. Full CI required. CubeIDE Clean Build, flashing, NC bench test and powered motion validation are NOT performed here.
- [OPERATION] Physical NC must be reached within calibrated RAW envelope BEFORE any hard mechanical collision/after-coast risk. If switch triggers beyond stored runtime landmark, intentionally fail safely rather than force contact. Do not bypass NC or widen hard envelope to make the test pass.


## 2026-11-05 — Voice45 must not inherit R1/R2 waypoint pacing

- [AUDIT] Additional source review found an R1/R2-only PWM coordination path gated by `steer_pos_command != 4U`; new Voice45 mode5 would have incorrectly used both R2 MIN targets. Explicitly excluded `STEER_POS_VOICE45_NC` from the existing waypoint/phase pacing; independent axis position toward left/right expected NC remains, unchanged R1/R2 pacing.
- [TEST] Strengthened tools/verify/verify_m8_vc02_45_nc.py to enforce this source isolation and monitor fail-closed NC behavior. Exact SHA CI and hardware preflight pending.


## 2026-11-05 — Correct HOST NC test function extraction

- [TEST] Full CI discovered our newly added production-C test extracted a forward declaration instead of Steering_SafetyExpectedNcMask implementation, falsely failing the NC expected-mask assertion. Corrected test extraction anchor; source logic unchanged. Exact SHA full CI rerun required.


## 2026-11-05 — M8-S15.4 Voice two-axis speed/progress synchronization staged

- [OPERATOR] Confirmed preceding physical 45° Voice NC steering works when direction A5/A6 and angle B9 are spoken separately with a short pause. This DOES NOT validate simultaneous arrival S15.4.
- [CODE] New independent branch `feature/m8-s154-voice-dual-steer-common-progress` based exactly on passed `66053b61ea3890ed7a56c80a98eced758908d911`; predecessor branch untouched. Voice command4 (5..40 encoder) and command5 (45 NC) now feed a bounded AS5600 normalized progress/velocity coordinator using individual stroke start and goal. Reuses existing M8-S00 speed feedback instead of stacking an experimental PI.
- [SAFETY] New Voice opt-out `steer_voice_s154_enable=1U` for trial; 0 restores independent Voice servos. Coordination executes after each motor validates AS5600/NC/stall and before original atomic late-NC/CCR checks, only when both move coarse with fresh samples and nonzero owner PWM. It never writes CCR, never holds leading motor at 0 PWM, never raises caps beyond LEFT300/RIGHT100, never overrules a DONE/ERROR/ESCAPING/fine axis. Original STOP/PS2 takeover/motion permit, hard NC and 5s timeout unchanged.
- [TRACE] Added `steer_voice_s154_progress_l/r`, `gap_permille`, `common_eta_ms` (read-only estimate), `steer_voice_s154_done_l_ms/r_ms` and `arrival_skew_ms`. No HARD guaranteed common T is asserted. 5..40 still requires encoder servo completion, 45 still requires BOTH own NC contacts result3; a motor already DONE keeps CCR0. Legacy R1/R2/manual progress statistics unaffected.
- [TEST] New exact-source HOST C and static wiring test `tools/verify/verify_m8_s154_voice_sync.py` added to GitHub Actions; also run previous VC-02 strict parser, 45 NC, auto-ARM, STOP/PS2, R1/R2/S15 legacy checks. CI verifies source only, not CubeIDE target or physical movement.
- [NEXT HARDWARE] Clean Build/flash matching ELF, NC/STOP test without motor power, then supported bench with two-way 15°/30°/40° and finally 45 NC. Use `steer_voice_s154_enable=0` for A/B rollback and compare gap, PWM, independent axis result, `arrival_skew_ms`; if loss of motion/oscillation, disable sync. Never force NC by widening limits or increasing PWM.


## 2026-11-05 — S15.4 HOST regression strict-warning repair

- [CI] Initial new tools/verify/verify_m8_s154_voice_sync.py test failed under gcc -Werror because its synthetic HOST fixture declared unused local start-observation fields; these fields are not part of the compiled production synchronizer. Removed the unused fixture declarations only. The code/test changes postdated the prior handoff snapshot; updated append-only handoff and milestones for exact-SHA checks. This is NOT a motor or target compiler failure.

## 2026-11-05 — S15.4 RIGHT Voice fine passive trace, boot enabled, no speed change
- [USER] Coarse S15.4 physical sync appears good; LEFT finishes well; RIGHT Voice 5..40 repeatedly reverses during fine correction before target. No measured cause yet.
- [SOURCE] New isolated branch feature/m8-s154-right-fine-passive-diag from 1f9334088f4d06349abc862316f5e5ef8800ee05. No changes to actuator PWM/NC/STOP/PS2/fine algorithm/LEFT/R1/R2/Voice45. Adds RIGHT fine entry time, direction reversal counter and completed-command summary.
- [DEFAULT] Existing steer_voice_s154_enable=1, steer_angle_wp_enable=1 and Voice route flags=1 retained; new steer_voice_s154_right_fine_diag_enable=1. No manual debugger settings needed. Auto-ARM safety guard unchanged.
- [UART] Auto after safe idle, existing nonblocking UART3 IT sends M8S154_FINE one line (SHA, target, RIGHT raw, pulses, reversals, time, result); Windows PowerShell tools/capture/capture_m8_s154_right_fine.ps1 collects TXT without button presses/serial TX.
- [CI] New actual-C HOST test + static UART guard check wired to exact-SHA workflow. Still requires CubeIDE Build/Flash and protected rig testing; only tune after privately received hardware logs. See docs/M8_S154_RIGHT_FINE_PASSIVE_DIAG_2026_11_05.md.

## 2026-11-05 — Diagnostic first-CI repair (test anchor + on-wire CRLF only)
- At SHA 00c63930a762834a70975a80c07d990739188129 all preexisting S15.4/STOP/NC HOST steps passed, but new passive verifier failed to locate M8S11 definition because its Python string used a literal slash-n; correct the new verifier.
- Also correct the newly added UART log suffix to real CRLF in emitted M8S154_FINE. No motor algorithm, servo timing, NC, PWM, flags or 5–40 goal change. Exact new SHA CI is required before CubeIDE Build/Flash/physical log.

## 2026-11-05 — M8S154 PowerShell parser correction after first operator attempt
- [OPERATOR TEST] `capture_m8_s154_right_fine.ps1` failed before any COM capture with `InvalidVariableReferenceWithDrive` on `$MaxEvents:` in Write-Host. No measured fine tuning data yet.
- [FIX] Host-only change to `${MaxEvents}:`; add S15.4 capture to Windows PowerShell 5.1 parser CI list so exact SHA validates the newly added script. No firmware rebuild/flash needed, only pull script from branch.
- [PENDING] Actual COM capture and user private log, hardware A/B, possible subsequent fine tuning (after real data only).

## 2026-11-05 — S15.4F RIGHT RAW-rise Voice fine-entry 10RAW A/B trial
- [REAL PRIVATE LOG] MCU SHA a47d7e7... six Voice 15/30/40 across both directions, all result=2 and ±5 RAW; RAW increase (right turns) requires 1/6/6 pulses with 0/1/1 reversals vs decreasing 1/1/2 without reversals. First fine error14..15, first quiet coast +6..7 RAW. Original fineMs ends at entire command finish; do NOT interpret it as right-only, and old peakGap=0 needs active-frames corroboration.
- [NEW BRANCH] feature/m8-s154-right-voice-rise-late-fine-10raw from exact logged baseline a47d7e7fb057a9b817c64a4c2eb99c82cf30125e. Voice4 RIGHT with RAW increasing, clear own NC and voice goal >=30 RAW from R_MAX uses 10 RAW for coarse->fine handoff instead of 15, boot default ON. ALL other directions/modes and S15.4 coordinator, LEFT, 45NC, R1/R2, PWM/fine pulse/tolerance, STOP, NC and PS2 unchanged.
- [DIAGNOSTIC] M8S154_FINE adds entryLimit,syncFrames,leftDoneMs,rightDoneMs,rightFineMs automatically over idle USART3; test flags boot 1. Existing PowerShell collector, no manual vars or USER button.
- [TEST] HOST helper from actual C and static safety regressions in tools/verify/verify_m8_s154_right_late_fine.py; exact-SHA CI needed. Physical efficacy and target CubeIDE build unverified until user repeats six safe test commands and sends private log.

## 2026-11-05 — S15.4F first HOST harness fix
- New read-only sync run counter introduced on trial required adding corresponding declaration to preexisting extracted-C HOST fixture in tools/verify_m8_s154_voice_sync.py. First SHA ad15c893 failed this test-only fixture, not an STM32 motor-run result. No core motor-control/NC/fine threshold correction here; re-run entire exact-SHA CI before operator build.

## 2026-11-05 — S15.4F right passive HOST fixture extension
- New fields for individual motor finish timestamps and run sync frames require the existing extracted actual-C capture test's fixture struct/globals to match production. Add fixture and assertions; no additional motor-code changes. Exact-SHA CI again required.

## 2026-11-05 — S15.4F entryLimit telemetry latch correction
- Review found later sign reversal in RIGHT fine could rewrite entryLimit from 10 to 15 in a completed log. Fix passive assignment at the first IDLE->FINE entry only, preserving actual motor PWM, thresholds and all safety logic. Original exact-SHA 946adba8 passed CI but is superseded by this log correctness change; run CI again.

## 2026-11-05 — S15.4 fresh sample-clock investigation after RIGHT10 physical success
- [OPERATOR LOG] New six-run hardware TXT at firmware 699932ab... confirms RIGHT RAW-rise 10 RAW fine entry completes 15/30/40 with 0 fine pulses, no reversals, terminal errors +4/+1/+2 RAW; total time 3159/3710/4226ms old vs 1563/2319/2835ms new. LEFT direction remains 1/2/3 fine pulses with errors -4/-5/-5. No data published in repository.
- [BLOCKER] New syncFrames=0,peakGap=0 across all six: S15.4 cooperative coarse PWM not physically demonstrated, regardless of qualitative visual impressions. Code records initial now before two AS5600 samples; unsigned future timestamps may cause stale rejection.
- [TRIAL BRANCH] feature/m8-s154-fresh-tick-sync-telemetry forks proven physical SHA 699932ab... and passes fresh HAL_GetTick() solely into S15.4 coordinator after two AS5600 reads. Adds per-run auto logged syncDisabled/syncPhase/syncStale/syncNc/syncWaypoint rejection counters. All flags boot1, RIGHT10, fine PWM/tolerances/LEFT, R1/R2, Voice45 NC, STOP/PS2/NC and motor ceiling unchanged.
- [HOST] Add actual integration assertions, uint32 age arithmetic HOST test and preserve Windows PowerShell capture syntax validation. Need exact-SHA full CI before operator CubeIDE Build/Flash. This change may for the first time actually engage coarse pacing, so test protected 5/15 deg first, then only expand if safe; no speed improvement claim until next physical TXT. See docs/M8_S154_SYNC_SAMPLE_CLOCK_2026_11_05.md.

## 2026-11-05 — First fresh-tick HOST fixture-only correction
- New read-only status counters must be declared in old extracted-C S15.4 verifier fixture. Fix new verifier's suffix formatting to assert correct names. CI at initial 1ece00a failed test fixture before running the new test; production logic unchanged. Check exact new HEAD Actions before hardware.

## 2026-11-05 — S15.4 active coarse sync; RIGHT Voice RAW-fall guarded fine trial
- [PHYSICAL] Real MCU c2c2d09e... 6 Voice15/30/40 all results=2. S15.4 active syncFrames80..232, eligibility skip disabled/stale/NC/waypoint=0. RIGHT RAW-rise entry10, zero fine pulse all three; preserve.
- [NEXT A/B] RIGHT RAW-decrease still uses entry15 and one fine pulse each. New separate feature/m8-s154-right-voice-fall-10raw, source from exact tested c2c2d09e, boot1 flag with RIGHT Voice4 err<0 and R_MIN clearance>=30 allows fine threshold10. Everything else untouched. At 30 RIGHT was already 154ms early, so don't claim uniformly better sync.
- [TEST] C HOST helper regression broadened; exact CI before user CubeIDE Build/Flash, guarded first small angle and six-row PowerShell log. Roll back physical-good SHA c2c2d09e if worse. docs/M8_S154_RIGHT_FALL_10RAW_2026_11_05.md.

## 2026-11-05 — M8-S15.5 Voice LEFT15 only: aim worst-point >90% normalized progress
- [USER GOAL] All six Voice15/30/40 directions >90% worst-point progress match (peakGap<100permille). Latest real log exact 9cd6067c shows peak gaps 214/52/40/25/49/62, only LEFT15 misses. All six motors DONE, RIGHT0 pulses, S15.4 active.
- [A/B TRIAL] New isolated feature/m8-s155-voice15-left-early-taper from known physical SHA9cd6067c. Boot1 steer_voice_s155_left15_taper_enable. Only Voice4 15LEFT with both axes coarse: shorten existing leading motor PWM taper ramp120 to70 (deadband30), reaching PREVIOUSLY tested nonzero floor when gap100 instead of150. Does not alter follower boost, PWM max300/100, floor175/50, AS5600, NC/STOP/PS2, LEFT servo, RIGHT10 fine, Voice45.
- [PASS CRITERIA] auto M8S154_FINE has added peakLeader,peakAtMs,earlyTaperFrames; compare all6 peakGap<100, done2/2, error±5, no pulses/reverse or fault, syncFrames>0, and total duration/skew not unsafe. Compile actual C HOST plus bit-for-bit inactive fallback test, WindowsPS parser CI, then user CubeIDE Build/Flash guarded rig. Trial safety not confirmed from HOST. See docs/M8_S155_VOICE15_LEFT_EARLY_TAPER_2026_11_05.md.

## 2026-11-05 — S15.5 first CI HOST test fixtures
- First trial 2d486d... failed old isolated-C S15.4 test due to missing three new read-only peak diagnostic globals and start timestamp. Add fixture globals, extend passive capture test struct/fixtures and assertions, correct new verifier assert. No production firmware modification. Re-run complete CI.

## 2026-11-05 — S15.6 voice15 LEFT early leading-RIGHT startup cap hardware A/B
- [PRIVATE PHYSICAL LOG] S15.5 exact SHA 2f3b3a250601d77add3bdab219e6385a98e4456d still only 79.9% at LEFT15 worst point (peakGap201, RIGHT leads at245ms, earlyTaperFrames17). Other recorded cases >=94.4%, but sixth command repeated RIGHT30 rather than RIGHT40, so S15.5 six-case coverage incomplete. All six terminal result2, fine pulses0, sync active.
- [NEW ISOLATED BRANCH] feature/m8-s156-voice15-left-start-right-cap, fork from S15.5 tested source. Boot1 steer_voice_s156_start_cap_enable limits ONLY RIGHT final coarse PWM to existing nonzero floor50 when Voice4 LEFT15, RIGHT progress>=LEFT, first350ms of run, after existing S15.4 sample/NC eligibility and before atomic safety. Immediately release when RIGHT falls behind or time expires; never increase PWM, touch LEFT, or bypass STOP/NC/PS2.
- [TELEMETRY] Append startCapFrames to auto idle M8S154_FINE; previous peak gap leader, atMs, earlyTaper and other fields unchanged. Native PowerShell collector as before.
- [VERIFY] Full exact-SHA CI including compiled production C gate/bounds, existing actual-C sync, passive snapshots, and Windows PowerShell 5.1 parser. Operator must Clean Build/Flash the verified SHA, safe static rig Voice15LEFT first, then all SIX DISTINCT angle/turn pairs if safe. Require peakGap<100 every case, result2, ±5 final error and no faults/reverse; otherwise inspect and return to known physical baseline SHA 9cd6067c. Source-only is NOT hardware >90 proof.

## 2026-11-05 — M8-S15.4/S15.6 physically PASS; RIGHT R1/Voice CENTER shared fine-hunting A/B
- [USER ACCEPTANCE] Real private MCU 9db12228... six distinct Voice 15/30/40 left/right reach target with 94.4..97.2% worst-point tracking, RIGHT0 fine pulses, all result2/error<=5RAW. User explicitly said "ghi nhận pass". Preserve this known-good branch; no assumptions about untested 45/NC/STOP.
- [NEW OPERATOR OBSERVATION] RIGHT cycles forward/back several times when Voice B0 CENTER or PS2 R1, both position-mode1 center target662RAW. Before R1 log, cause not proven. Current center RIGHT entry15RAW whereas proven Voice4 RIGHT fine entry10; hypothesize earlier cutoff leads to extra fine pulses after coast.
- [ISOLATED A/B] feature/m8-r1-voice-center-right-late-fine-10raw from physical 9db12228..., new default1 flag only RIGHT mode1 after valid calibrated NC geometry => cutoff10RAW, fallback15. LEFT R1, Voice4, R2, Voice45, PWM/fine pulse/tolerance/STOP/PS2/NC unchanged.
- [AUTO DIAG] M8R1_FINE for both R1 sources, includes trigger origin, last pulse stats, reversals, endpoint precision and timings; native tools/capture/capture_m8_r1_center.ps1 default8. Exact CI compiled actual C/PowerShell then CubeIDE clean Build/Flash + guarded PS2 R1 & Voice CENTER physical log needed. No target/hardware PASS claimed yet. See docs/M8_R1_VOICE_CENTER_RIGHT_LATE_FINE_2026_11_05.md.

## Milestone repair 2026-11-09 — M8 Voice Rotate, M9 paused

- Đổi phạm vi theo người dùng: dừng M9 HOLD; dùng đúng nền d367618d, giữ nhánh M9 riêng.
- Nguồn chứng minh lỗi: Voice gọi `WheelControl_SetSpinDirection` một lần rồi hủy
  ngay nếu API chưa active; API thực có thể defer vì PID target/encoder/RPM/PWM.
  PS2 L1/L2 giữ nút thì gọi lại. Chưa có log Rotate trên xe để kết luận đây là
  nguyên nhân duy nhất của hiện tượng người dùng báo.
- Sửa: stage2 chờ API chấp nhận tối đa 2000ms, không tiêu hao duration;
  bắt đầu đồng hồ khi accepted; đã vào spin mà mất owner thì hủy, không tự khởi động lại.
  R2 giữ deadline6500ms, cả hai MIN physical NC và không MAX; đang chờ/spin mất NC
  vẫn emergency; FF/PS2 và PID/ramp/cap400 không đổi.
- `M8_ROTATE` là snapshot thụ động, UART IRQ sau motor idle, lưu lý do dừng,
  R2/wait/spin duration, NC và kết quả hai trục. Pending chưa gửi không bị ghi đè.
- HOST integration dùng actual C executor + arbiter + PS2 ownership + real wheel
  spin admission/target API. Mã cũ fail tại lần defer đầu; mã mới PASS LEFT/RIGHT
  5/10/120s, R2/wait excluded, C1..C5, FF/PS2/NC, timeout, lost owner, rollover.
- Chưa có CubeIDE target build, flash hoặc xác nhận chuyển động trên xe của bản sửa.
  GitHub CI của SHA mới phải được kiểm tra riêng; không tự ghi PASS trước khi run xong.
- Bước tiếp theo: switch nhánh M8 và ff-only, Clean Build/flash/Resume từ thư mục
  Windows chính; chạy `tools/capture/capture_m8_vc02_rotate.ps1`, thử LEFT5/RIGHT5/LEFT10/RIGHT10.
  Không yêu cầu bật Live Expressions. Nếu còn dừng ngắn, đọc result/started/NC trong
  chính log MCU mới, không tăng lực hoặc bỏ NC theo giả thuyết.


## Cập nhật R2 continuation — 2026-11-09

- Evidence mới: MCU d4894029, cả LEFT/RIGHT, duration5–30s đều hủy stage1,
  R2 170–350ms, pos9/result4, started0/spinMs0, NC0/trip0. File gửi lại có cùng
  nội dung, không phải một lần test độc lập. Không đưa raw log riêng tư lên repo.
- Bản sửa trước chỉ giải quyết defer lúc bắt đầu spin; lần đo này chưa tới bước đó.
  Lỗi source bổ sung: gate Voice R2/45 tái kiểm tra RPM đứng yên ở mọi vòng điều khiển.
  Khi đĩa lái kéo bánh thụ động, gate hủy position9 rồi Voice result4. PS2 R2 không
  có điều kiện RPM này. HOST với actual production guard tái hiện đúng chuỗi lỗi;
  log cũ không đủ để khẳng định RPM là nguồn hủy thực tế duy nhất.
- Sửa admission/continuation riêng: admission vẫn full WheelsStopped; active
  Voice NC seek chỉ chấp nhận wheel command/ramp/PWM idle, không spin/FF test.
  NC/AS5600/timeout/STOP/PS2/motion permit vẫn kiểm tra. Sau R2, real wheel spin API
  vẫn đợi RPM dừng, giữ bounded startup wait và đồng hồ từ lúc accepted.
- Test actual guard + arbiter + executor + wheel admission bao phủ 4 thời điểm log,
  RPM từng bánh ±3 và biên2, 14 điều kiện cấm thực, Voice45, 5..40, spin/time/STOP.
  Source cũ fail pos9/result4/started0, source mới PASS. Per-axis servo/HAL mô phỏng;
  chưa chứng minh chuyển động thực, CubeIDE target build hoặc flash bản mới.
- Telemetry mới snapshot trước cleanup: passiveFrames, abortSrc, abortMask, permit;
  UART IRQ chỉ sau toàn bộ motor idle. Script PowerShell cũ tự nhận các trường mới.
- Tiếp tục bằng update ff-only trên nhánh M8, Clean Build/flash/F8, thu 2 lần
  Rotate LEFT5/RIGHT5; nếu được cả hai thì kiểm tra thêm10s. Không yêu cầu thao tác
  Live Expressions; đọc MCU SHA và result của log mới trước khi đánh dấu hardware PASS.
## 2026-11-06 — Chính thức mở milestone M9: software-only Steering Active Position Hold

- **[USER REQUEST]** Muốn khóa/giữ trục bằng mô-men ở motor DC kể cả khi đứng yên, có lo hiện tượng tải đột ngột biến mất khiến bánh bị văng góc. Chọn phát triển **chương trình** thay vì đầu tư phanh/driver khác; thống nhất milestone mới **M9** và branch riêng từ đúng `d367618d`.
- **[COMPLETED REPO ACTION]** Đã tạo và xác minh `feature/m9-steering-active-position-hold` HEAD khởi đầu `d367618d4d9c4c382a9a7208f9b878dfefa21ace`. Commit này kế thừa trial M8 RIGHT CENTER/Voice B0; chưa phải firmware HOLD. Các tài liệu M9 được commit riêng tiếp theo; xác minh HEAD mới qua Git.
- **[DESIGN DECISION]** Active Position Hold bằng PID không tích phân giai đoạn đầu (PD position+velocity), không cấp PWM cố định, mặc định không bật/không chiếm owner. M9-H0 MONITOR read-only; H1 SHADOW output read-only; H2 bounded ACTIVE thử giá treo sau bảo vệ; H3 integration wheel drive/PS2/VC-02.
- **[M9-H0 ACCEPT]** Lấy góc/target/sensor age/velocity/owner/NC/STOP/PWM0, tính độ trôi sau DONE và độ nhiễu idle; không thay lệnh motor, không làm tăng UART bận lúc đang chạy; host/CI kiểm tra và ghi nhận baseline nếu có log.
- **[M9-H1 ACCEPT]** HOST actual-C tests/simulation: PD chống văng khi thả tải, không I windup, lọc noise, wrap, timeout, AS5600 invalid/stale, MC stop/NC/owner arbitration; **shadow không được chuyển CCR khác 0**.
- **[M9-H2 ACCEPT]** Điều kiện riêng: branch exact-CI, CubeIDE Clean Build/Flash đúng SHA, xác minh driver PWM0/brake-coast và motor thermal/current trong phạm vi thực tế đo được, ngắt nguồn động lực độc lập, NC/STOP preflight, từng trục và góc nhỏ rồi mới tăng phức tạp. ACTIVE opt-in mặc định boot-OFF; không giữ mô-men ép vào NC, không hứa khóa cứng khi tắt nguồn.
- **[M9-H3 ACCEPT]** Kiểm tra chuyển quyền mới, R1 CENTER, Voice B0/5..40, manual, NC R2/45, STOP, mất sensor, wheel-drive khi chạy và bài thử tải riêng, không suy PASS giá treo là PASS tải mặt đất.
- **[TEST STATE]** Hiện chỉ M9 docs/roadmap được viết; **H0/H1/H2/H3 đều PLANNED**, không có HOLD firmware, HOST/HARDWARE pass. M8 sáu lệnh Voice đã PASS tại SHA 9db12228, M8 R1 10RAW chưa có hardware pass.
- **[NEXT]** Rà soát `Core/Src/main.c` thật tại HEAD M9: `Steering_PositionFinish`, `Steering_PositionAxisDone`, `Steering_PositionTelemetryIdleUpdate`, PWM/NC/STOP/owner; dựng H0 passive với tests; M8 source tests và 386-line requirement bất biến. Xem `docs/milestones/m09/M9_STEERING_ACTIVE_POSITION_HOLD_PLAN_2026_11_06.md`.

## 2026-11-06 — M9-H0 passive post-DONE drift: SOURCE-STAGED (không phát PWM HOLD)

- **[DONE SOURCE]** Tạo `Core/Inc/m9_h0_drift.h`, `Core/Src/m9_h0_drift.c`; đưa read-only `M9H0_StartAfterDone` / `M9H0_IdleUpdate` vào `main.c` và nhánh UART3 `M9H0_DRIFT` an toàn sau stop; không gọi AS5600 I2C mới, không ghi PWM/DIR/owner.
- **[SCOPE]** Chỉ bắt đầu khi cả LEFT/RIGHT result=2 và command tổng DONE2; R1 CENTER PS2/Voice hoặc Voice5..40 mode4. Không bắt đầu R2/Voice45 NC, fault/STOP; window 3000ms rồi gửi summary lúc safe idle, không đè pending. New owner hoặc STOP/safety tạo trạng thái ended reason2/3.
- **[METRICS]** source/mode/goal/start/end, peakDrift, peakError, peakVel RAW/s, valid/invalid/jump/zeroDt counts, sample age, wheelsMoved, dropped, MCU build SHA. AS5600 12-bit shortest delta; raw/s đo bằng mẫu ~100ms mỗi bên, chưa phải speed wheel degrees/s.
- **[HOST]** Pure C GCC host test + wiring verifier `tools/verify/verify_m9_h0_drift.py` đưa vào Linux CI, PowerShell5.1 parser mới trên Windows CI; không dùng HOST PASS thay CubeIDE target build.
- **[PENDING]** Đúng commit CI, CubeIDE Clean Build, Flash, test trên giá treo và PowerShell `tools/capture/capture_m9_h0_drift.ps1`; không có kết quả của motor/chống tải. H1 PD shadow chưa triển khai.
- **[RISK]** Pending log chờ motor/wheels idle, preemption / sensor failure làm giảm giá trị mẫu; dữ liệu không chứng minh PWM0 CCS_SHB12 short-brake hay motor stalled thermal. Giữ nguyên M8 user PASS Voice6 và M8 RIGHT CENTER trial unresolved. Đọc `docs/milestones/m09/reports/M9_H0_PASSIVE_DRIFT_2026_11_06.md`.

## 2026-11-06 — M9-H0 UART static observation: 4/4 records, limited DATA CAPTURE PASS

- [USER-PRIVATE UART] 4 dòng hoàn chỉnh M9H0_DRIFT seq1..4 từ MCU tự báo SHA `8c2b3fe7d57154db7d11f8abca40351c4753d362`. Mỗi cửa sổ reason1, 3002–3003ms; ba Voice vị trí source3 và một Voice B0 CENTER source2. Chưa có PS2 R1 source1. **Không commit file TXT riêng tư**.
- [MEASURED] Với bánh không chạy (`wheelsMoved=0`): peak drift chỉ 0..1 AS5600 RAW mỗi trục, sai số góc so với đích đỉnh ≤5 RAW; 268–269 mẫu/trục/cửa sổ, age1ms, zero bad/jump/zeroDt/dropped.
- [SOURCE CROSSCHECK] 89.2–89.6 samples/s/axis theo log; khi motion permit1, safety path trong main loop đã đọc cả hai AS5600 trên mỗi pass, xen với 50ms alternating idle polling. Không phải H0 mới tạo I2C. Nhịp sample thực tế không được coi là cam kết 89Hz bất biến.
- [INTERPRETATION] Peak velocity 90 RAW/s phù hợp 1 RAW trong khoảng 11ms; derivative theo single sample có thể nhiễu, **không được dùng trực tiếp cho H1 KD**. Tĩnh ổn định nhưng **không hề chứng minh moment giữ trục**, tải phản lực, PWM0 brake/coast hoặc nhiệt.
- [STATUS] H0 SOURCE/HOST CI/MCU DATA CAPTURE PASS đối với bốn cửa sổ tĩnh; CubeIDE Build/Flash logs không được user cung cấp, nên không coi là bằng chứng build/flash độc lập. H1 PD SHADOW là bước nghiên cứu tiếp theo, H2/H3 chưa cấp lực/thử dưới tải.

## 2026-11-06 — M9-H1: PD SHADOW no-activation source, HOST load-release harness

- [USER REQUEST] Sau khi H0 4/4 cửa sổ static pass, triển khai H1: tính điều khiển PD chống văng khi tải bị bỏ, **không phát PWM**. Nhánh M9 giữ nguyên từ d367618d, không thay M8 tested firmware.
- [IMPLEMENTED SOURCE] Pure-C `Core/Src/m9_h1_shadow.c` + header; feed khi H0 đang hoạt động nhờ mẫu AS5600 cache thành công/lỗi, không thêm I2C. START/STOP theo H0, trừ mode R2/Voice45 NC, STOP/trip, owner đổi. H1 mặc định chỉ tính (shadow enable1) không có đường ghi CCR/DIR.
- [FORMULA] Encoder shortest signed raw, position enter8/exit4RAW/deadband5RAW; speed trong cửa sổ >=100ms, 1RAW suppressed, stale>250ms, jump>90RAW mẫu bị bác; `Kp_q8=256`, `Kd_q8=128`, giới hạn ±40 **shadow units**, KHÔNG phải motor PWM.
- [HOST CASE] Synthetic applied disturbance pushes RAW away; after sudden release, RAW speed toward target causes proposal sign reverse BEFORE target crossing. Other tests: quantization jitter, wrap4096, stall/stale invalid, zeroDt, sensor jump, cap and no owner/NC/STOP bypass. No physical load test.
- [OUTPUT] New `M9H1_SHADOW` UART3 record safe-idle, after M8/H0 priority; `tools/capture/capture_m9_h1_shadow.ps1` captures both H0 and H1 without sending any serial commands; workflow Linux GCC actual-C + Windows parser.
- [PROOF GATES] SOURCE-STAGED until exact SHA Actions results; CubeIDE Build/Flash/STM32 real H1 logs and any load/thermal checks remain separate and not yet verified. H2/H3 remain PLANNED.

## 2026-11-06 — H1 first exact-C CI signedness fix

- First H1 CI run `42237554302` on `524ab68`: Windows PowerShell parser **PASS**, handoff contract **PASS**, Linux M9-H0 **PASS**; H1 GCC build failed `-Werror=sign-compare` on the new int32 error-vs-unsigned RAW threshold. This is **not** a CubeIDE/motor defect or hardware result.
- Fix: explicit int32 cast on deadband threshold and positive/negative e_eff arithmetic in `m9_h1_shadow.c`. No PWM/I2C/NC/STOP code changed. Full CI must PASS at new exact SHA before any target claim.

## 2026-11-06 — H1 exact-SHA HOST CI VERIFIED PASS

- Commit source `7d8c98e14a0fd0cc35fc95c1a45d51988d464c2b`, Actions run `42237917589` **COMPLETED/SUCCESS**: Linux GCC H1 actual C PD release-load, strict source no-motor-write; H0 and old M8 regression; Windows PowerShell syntax; full context contract.
- Initial CI on `524ab68` failed signed/unsigned type in `M9H1_Candidate`, fixed in `7d8c98e`. Distinguish compiler fix from any STM32 motor defect.
- Milestone H1 evidence upgraded to **HOST CI PASS**, **NOT target Build/Flash/bench/HOLD PASS**. No H2 PWM/driver output changed; next receive `M9H1_SHADOW` private on-MCU UART if operator chooses.

## 2026-11-07 — M9-H1: kiểm chứng 4 cặp H0/H1 UART trên STM32 (quan sát tĩnh)

**[USER-SUPPLIED PRIVATE MCU LOG, 2026-11-07 17:57 local filename]** `M9H1_shadow_20261107_175758.txt`, 8 dòng: bốn `M9H0_DRIFT` và bốn `M9H1_SHADOW`, ghép cặp `seq=1..4`; toàn bộ `sha=00ccaeace99a6948880ecf85061dea5d2f77514e`, đúng HEAD firmware GitHub trước commit tài liệu. Đây là dữ liệu người dùng gửi riêng; **không commit nội dung TXT vào GitHub**.

| Seq | Source | H0 duration | H0 peak drift L/R | H0 peak error L/R | H1 peak velocity L/R | H1 peak candidate L/R | H1 noise L/R |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | 3 Voice position | 3000ms | 0/1 RAW | 0/4 RAW | 0/0 RAW/s | 0/0 SHADOW | 0/10 |
| 2 | 3 Voice position | 3000ms | 1/1 RAW | 6/6 RAW | 0/0 RAW/s | 0/0 SHADOW | 6/3 |
| 3 | 3 Voice position | 3000ms | 1/1 RAW | 3/3 RAW | 0/0 RAW/s | 0/0 SHADOW | 5/0 |
| 4 | 2 Voice CENTER | 3010ms | 1/0 RAW | 2/4 RAW | 0/0 RAW/s | 0/0 SHADOW | 4/0 |

- [OBSERVED] Mỗi trục có **294..296** mẫu/cửa sổ (~98 mẫu/s/trục), `reason=1`, `shadowOnly=1`, `wheelsMoved=0`, mọi `bad/stale/jump/zeroDt/dropped=0`; mọi `brake/reversal/sat=0`. Cả bốn H0 peak drift ≤1 RAW, error peak ≤6 RAW.
- [SIGNAL] H0 vẫn thấy `peakVel=100 RAW/s` một số trục (có thể 1 RAW / 10ms), nhưng H1 `peakVel=0` ở cả 8 trục-cửa sổ; tổng `noise=28` cửa sổ loại biến thiên 1 RAW (0+10+6+3+5+0+4+0). Thể hiện lọc nhiễu lượng tử trong tình huống tĩnh, **không** chứng minh giữ được vận tốc thực nhỏ hoặc load-release trên chassis.
- [CONTROLLER] Tất cả sai số H1 cuối |e|≤6 RAW, dưới ngưỡng position engage **8 RAW**. `peakCmd=0` là phù hợp deadband/hysteresis đã chọn, nhưng **không kiểm chứng PD khi sai lệch lớn, mô-men hồi vị, tăng giảm tải hoặc phanh ngược khi tải mất**. HOST synthetic release-load vẫn là bằng chứng mô phỏng riêng, không biến thành hardware PASS.
- [SCOPE] **M9-H1 ON-MCU UART STATIC DATA CAPTURE PASS giới hạn (4/4)**, cùng HOST CI đã PASS trước đó. Không có bằng chứng độc lập CubeIDE Clean Build, flash command/output, NC/STOP under load, dòng/nhiệt hoặc CCS_SHB12 coast/brake ở PWM0. Chưa dùng `M9H1_SHADOW` để gửi PWM. Không có PS2 R1 `source=1` ở tập này.
- [NEXT] Cần chứng cứ đặc trưng của `u_shadow` khi có độ lệch ≥8 RAW/động học, trước khi quyết định bộ thông số H2. Thực hiện bằng HOST injection hoặc thử quan sát có kiểm soát trên giá an toàn; **không chuyển sang H2 active chỉ vì 4/4 log tĩnh**. Nếu thử phần cứng, giữ quy trình nguồn motor độc lập và NC/STOP trước, không cố ép tay khi chưa bảo đảm an toàn.


## 2026-11-07 — M9-H1 flight recorder cho dữ liệu động thật, không tác động PWM

- **USER:** muốn 1 lần thu dữ liệu động thực trên xe để tối ưu PD; không muốn mô phỏng/thao tác Live Expressions hoặc tạo project mới.
- **SOURCE:** `Core/Src/m9_h1_real_trace.c/.h` lưu RAM-only tối đa80 sample mỗi lệnh đã cấp phép M8 R1 center/Voice5..40, khoảng cách 80ms, không tạo AS5600 I2C mới, không ghi TIM CCR/GPIO, không chiếm motor owner. Raw, goal error, velocity window100ms, shadow u, measured CCR, age, NC state; frame result/overflow. Kết thúc cũ H0/H1 3s vẫn xuất.
- **UART:** `M9H1_REAL_BEGIN/FRAME/END` qua UART3 IRQ safe idle, ưu tiên sau M8/H0/H1; `tools/capture/capture_m9_h1_real.ps1` đếm 4 END, lưu cả H0/H1 và chuỗi sample thật vào TXT local. Nếu user phát lệnh mới trước khi trace cũ gửi hết, `dropped` tăng và không ghi đè trace cũ.
- **CI:** Linux GCC actual-C host only as software safety regression + source wiring verifier `tools/verify/verify_m9_h1_real.py`; Windows syntax parser new collector. Hardware dynamic log PENDING, no external-force release result yet.
- **NEXT:** exact SHA CI PASS, CubeIDE Clean Build/Flash đúng SHA, NC/STOP preflight on rig, run 4 previously safe Voice position/CENTER commands and collect log; no physical pushing/forcing. Model tuning only after analyzing real measured trace.

## 2026-11-07 — M9-H1 REAL source exact CI PASS

- GitHub Actions run `42368389841` **COMPLETED/SUCCESS** on source `93551551422559914052ec8b8671a521715714b4`, Linux exact-C GCC actual C recorder no actuator and old H0/H1/M8 tests PASS, Windows PowerShell syntax PASS.
- No firmware target Clean Build/Flash or new REAL motion TXT from MCU. No claims of physical H1 dynamic PASS, external-force release or current/thermal data.

## 2026-11-07 — M9-H1 REAL data: 4 lượt motor M8 thật, UART PRIVATE

**[USER-PROVIDED REAL MCU TXT]** File gốc `M9H1_REAL_20261107_183513.txt` gửi trong hội thoại; mọi dòng có `sha=3dbdfaf678b700f03f3517cf0e70664c5557f6ba`. **Chỉ lưu phân tích tổng hợp trong GitHub, KHÔNG commit 146 dòng TXT riêng tư.** Đây là số đo từ motor/AS5600 thật dưới bộ lái M8; thuật toán H1 chỉ tạo `u` SHADOW không cấp lực.

| seq | source | goal L/R RAW | M8 result | M8 elapsed ms | REAL frames | peak v L/R RAW/s | final M8 error L/R RAW | H0 post-DONE reason, ms |
|---|---|---|---|---:|---:|---|---|---|
| 1 | 3 Voice position | 1716 / 507 | 2 DONE | 1550 | 19 | 277 / 240 | −2 / −4 | 1, 3000 |
| 2 | 3 Voice position | 2160 / 906 | 2 DONE | 3098 | 37 | 324 / 296 | +5 / +3 | 1, 3003 |
| 3 | 3 Voice position | 1431 / 247 | 2 DONE | 2954 | 36 | 370 / 324 | +2 / −3 | **3, 1180** |
| 4 | 2 Voice CENTER | 1886 / 662 | 2 DONE | 3110 | 38 | 407 / 333 | +4 / +5 | 1, 3010 |

### Data quality / movement observations

- **4/4** REAL_BEGIN/REAL_END `result=2`; **130/130** FRAME present (19+37+36+38), every `i` contiguous, uniform 84ms spacing, every frame `ageL/ageR=0..1ms`, `nc=0`, `overflow=0`, `bad=0`, `stale=0`, `skipped=0`, `dropped=0`; `shadowOnly=1`. No measured lost frames. Max stored 38, far below 80.
- M8 measured CCR peak L/R = **300/100** on all 4 runs; this is *drive output*, not H1 output. Some later `ccr=0` samples have position state MOVING/quiet, followed by brief fine corrections, not necessarily completed DONE. Example seq2 LEFT t=2858ms `ccrL=175` while `eL=+6`; seq4 LEFT t=2606/2858 `ccrL=175` while eL≈+7/+6. The 84ms recorder cannot resolve exact fine-pulse width; do not tune pulse duration from these sparse frames.
- Position error after M8 DONE is within **±5 RAW** both sides for every run; peak filtered movement speeds ranged L=277..407 and R=240..333 RAW/s (different path lengths/conditions, not stand-alone motor datasheet ratings). No persistent large final overshoot is observed. Seq3 LEFT crosses goal by roughly **2 RAW** at sampled t=2690ms; modest overshoot is observed, not proof of perfect transient control.
- **H1 SHADOW on REAL motion is nonzero**: `peakCmdL=40, peakCmdR=40` for all four runs; 69/130 frames LEFT and 72/130 RIGHT reach ±40 arbitrary shadow-unit saturation. This diagnoses **a controller design ceiling, not an over-current measurement**.
- **Critical: damping term dominates far from goal on real motor movement.** Seq2 at t=1178ms: LEFT e=+150 RAW, v=+305 RAW/s, `uL=-7` although actual M8 `ccrL=300`; RIGHT e=+116,v=+268,uR=-23,ccrR=88. Seq4 t=1010ms LEFT e=+180,v=+361,uL=-5 while `ccrL=300`. H1 candidate proposes an **opposite sign of position error** while M8 is still driving normally. With `Kp_q8=256` and `Kd_q8=128` (effective Kd/Kp 0.5s), sign flip expected near `e≈0.5v` counts; **do not map current u_shadow to real PWM/DIR or claim it is already tuned for H2**.
- The per-axis `brakeL/R` 59..88 and `reversalL/R` 1..3 reported in REAL_END are *per-sensor-feed, calculated SHADOW diagnostics*, not 59..88 actual motor brake pulses. Actual motor DIR was not logged. Velocity data on M8 move indicates response under active drive, not passive response to external force after DONE.
- Post-DONE H0/H1 `peakCmd=0`, `peakVel=0` for four logs, and H0 drift max 0..1RAW. **seq3 H0/H1 `reason=3` after 1180ms**: observer aborted on a STOP/safety-neutral/STOP-mode/monitor-disable condition, not on a 3000ms complete window. Other three reason1. This field by itself **does not determine whether physical STOP was pressed or the exact trigger**, so do not label seq3 H0 static complete or a confirmed NC fault. Its REAL movement `result=2` remains valid.

### Evidence-based decisions (no new actuator code)

1. **H1 REAL DYNAMIC DATA CAPTURE: PASS 4/4**; H1 source/host CI and earlier static sensor-filter also PASS. We have demonstrated PD SHADOW calculation and filtered velocity with real AS5600 movement, **not** H1 force/hold active PASS.
2. **H1 gains/cap are uncalibrated for physical H2.** Current D component / 40-unit saturation would propose early sign reversal during transit. Segregate transit M8 from any prospective post-DONE holding controller; do not replace M8 owner, disable existing NC/STOP or route shadow candidates directly to H-bridge.
3. To design actual position hold, still need **external disturbance/release under physically safe conditions**, motor current and thermal/stall constraints, driver PWM=0 coast/brake behavior, DIR polarity and PWM→torque relation. These cannot be inferred from the 130 normal-motion samples. Changing gains based solely on them risks unsafe actuation.
4. **Next engineering improvement without requesting repeat of these four runs:** analyze M8 free-coast/quiet fine-pulse segments and motor response asymmetry offline; require explicit safety gates for owner/NC/STOP and bounded torque/current before any H2. An H1 read-only reason-bitmask for abort3 and finer post-DONE observation may help only if a specific new test is later justified.


## 2026-11-07 — M9-H2-A GUARD triển khai source, MOTOR OUTPUT HARD OFF

- [IMPLEMENTED] Pure C H2 guard + C unit tests + main integration after both DONE2, safe-idle UART3 one-line M9H2_GUARD with blockBits, script collector PowerShell. R2/Voice45 excluded, H1/H0/M8 retained.
- [SAFETY] All H2A states have dutyL=dutyR=0, M9H2_POWER_PERMITTED=0 and no H2 GPIO/CCR writes, no new I2C; runtime bench_request cannot bypass. 250ms sensor stale, 32RAW deviation, 3sec observation, distinct STOP/NC/owner/mode/wheel cancel.
- [EVIDENCE] Until exact SHA Actions complete, source staged only; CubeIDE Build/Flash/H2 MCU guard log pending. H2B powered active and loaded motor response NOT PASS/NOT IMPLEMENTED. No current/thermal/PWM0 brake-coast data; no active PWM tuning.

## 2026-11-07 — H2-A lần CI đầu: sửa cú pháp PowerShell 5.1

- Commit `b9b75aff0bba91fedf62e4e67b244ad8f91fa1b4`, Actions `42370416232`: Linux exact-C H2-A `verify_m9_h2_guard.py` cùng full context contract **PASS**; Windows PowerShell parser phát hiện biến `$MaxEvents:` trong interpolated string (`:` theo sau tên biến), không phải lỗi motor hay logic NC.
- Đã đổi thành `${MaxEvents}:` để parser PowerShell 5.1 hiểu chính xác. Mã H2/C motor guard không thay đổi; kiểm tra lại tất cả workflow ở SHA commit mới là bắt buộc.

## 2026-11-07 — H2-A verified CI PASS at real SHA

- Exact SHA `55db22f67c81517ada48106f5a506b7b367b7e4c` Actions `42370515934` COMPLETED/SUCCESS including Linux GCC real H2 C fault/owner/STOP/NC tests, no actuator-source wiring, M8/H0/H1 regressions and Windows PowerShell 5.1 H2 capture syntax.
- Initial `b9b75a` Windows parser failed due `$MaxEvents:` in interpolated string; only collector syntax fixed, motor code unchanged. Target Build/Flash/H2-A private MCU logs pending.
- H2-B physical HOLD still no code/active proof, fixed duty0, no current/thermal and no reliable driver PWM0 behavior.

## 2026-11-08 — H2-A on-MCU log: abort 13ms caused by normal VOICE -> IDLE handoff

**[USER-PROVIDED PRIVATE UART]** `M9H2_GUARD_20261108_142137.txt` has exactly one valid `M9H2_GUARD` record, MCU SHA `8214610cadac396f7502dea5fbde847de784fe9d`: `seq=1,source=3,state=0,reason=3,durationMs=13,goalL=1545,goalR=351,updates=1,freshL=0,freshR=1,deniedOwner=1,blockBits=256,deniedNC=0,sensorErr=0,dutyL=0,dutyR=0,powered=0,shadowOnly=1`. **Hardware H2-A no-actuation confirmed for this one 13ms window; H2-A 3-second MONITOR not yet PASS.**

**[INDEPENDENT SOURCE INSPECTION]** `M9H2_StartAfterDone()` latched `m9_h2_owner_mode=control_mode` at M8 Voice position DONE. `Steering_PositionFinish()` then clears `voice_pos_owned`, and `Control_Arbitrate()` normally transitions `CONTROL_MODE_VOICE` to `CONTROL_MODE_IDLE` on the next poll. Old H2-A treated any difference `control_mode != m9_h2_owner_mode` as takeover, explaining bit8/13ms; we have source evidence of this path, but no old-mode values in the uploaded record itself.

**[SECOND UPLOAD DATA QUALITY]** `M9H2_GUARD_20261108_142244.txt` has one incomplete **physically concatenated** line starting with `M9H0_DRIFT`, truncated after `peakDriftR=1,peak`, immediately followed by `M8R1_FINE` record. This is **not** a complete H0 line and has no `M9H2_GUARD` event. The file cannot establish why bytes were concatenated (UART sender arbitration, COM reception or capture timing all remain hypotheses). Do not treat it as a valid H0 3sec pass or as evidence of hardware safety incident. Do not publish either private original TXT.

**[FIX]** Introduce pure-C `M9H2_ModeAllowed(source,started_mode,current_mode,voice_busy,ps2_manual,ps2_cancel)`: only source3/2 VOICE -> same VOICE or normal IDLE with no pending Voice/PS2 job, and source1 PS2 -> same PS2 or IDLE when manual inputs released. STOP, PS2 takeover, new Voice request/command, cancel-hold and unexpected transitions are **revocations**, not whitelisted. Legacy `steer_pos_active/manual/cal/test`, both CCR=0, STOP/neutral/trip/motion-permit, NC, sensor fresh, wheel-stopped remain independent guards. No change to M8 PWM/owner/AS5600 I2C, H2 guard still HARD POWER LOCK `M9H2_POWER_PERMITTED=0U`, all `dutyL=dutyR=0`.

**[DIAGNOSTIC]** New `M9H2_GUARD` includes `modeStart/modeNow/modeOK/voiceBusy`, so a new 3sec passive log can confirm normal 1->0 transition without guessing. Pure-C GCC host regressions cover normal Voice DONE->IDLE and PS2 R1->IDLE plus reject STOP/PS2 takeover/new voice/manual/cancel while power remains zero. CI must be checked on NEW SHA separately; CubeIDE Build/Flash and new MCU log pending. **H2-B powered not implemented**.


**2026-11-08 SOURCE CI VERIFIED — H2-A owner handoff fix:** Source commit `977533f79194e2ac3a6b97768675b6647348dbd8`, GitHub Actions run `42459137638` **completed SUCCESS**: Linux exact-C GCC host covers normal Voice->IDLE after DONE, PS2 release and reject takeover/STOP/new Voice/PS2 cancel, H2 hard duty0; older M8/H0/H1 regressions and full context contract PASS; Windows PowerShell5.1 capture parser PASS. Exact MCU build/flash and new 3-second H2 log **not yet available**. No H2-B powered output or HOLD load PASS. Any later docs-only commit will have a different SHA; distinguish it from source flashed SHA.


### 2026-11-08 — M9-H2-A MCU UART 3000ms VALIDATION (real hardware, one Voice CENTER run)

**USER-ATTACHED PRIVATE UART:** `M9H2_GUARD_20261108_143827.txt`, firmware MCU exact SHA `5dd1502ac606c5e254ddda3484baffbf2a70a534` (post normal Voice->IDLE fix). File contains three complete records, same `seq=2`:

- `M9H0_DRIFT`: `source=2,mode=1,reason=1,durationMs=3000,goalL=1886,goalR=662,startL=1882,startR=659,endL=1882,endR=659,peakDriftL=1,peakDriftR=1,peakErrL=5,peakErrR=3,peakVelL=100,peakVelR=100,samplesL=295,samplesR=294,badL=0,badR=0,jumpL=0,jumpR=0,zeroDtL=0,zeroDtR=0,wheelsMoved=0,dropped=0`.
- `M9H1_SHADOW`: `reason=1,samplesL=295,samplesR=294,errL=4,errR=3,peakVelL=0,peakVelR=0,peakCmdL=0,peakCmdR=0,brakeL=0,brakeR=0,reversalL=0,reversalR=0,badL=0,badR=0,staleL=0,staleR=0,jumpL=0,jumpR=0,satL=0,satR=0,zeroDtL=0,dropped=0,shadowOnly=1`.
- `M9H2_GUARD`: `source=2,state=6 (COMPLETE),reason=1 (WINDOW_DONE),durationMs=3000,updates=294,freshL=294,freshR=293,peakErrL=5,peakErrR=3,peakScoreL=0,peakScoreR=0,deniedNC=0,deniedOwner=0,sensorErr=0,blockedPower=0,blockBits=0,modeStart=1,modeNow=0,modeOK=1,voiceBusy=0,dutyL=0,dutyR=0,powered=0,shadowOnly=1,dropped=0`.

**EVIDENCE VERDICT:** M9 **H2-A MCU POST-DONE STATIC 3s GUARD PASS** for this one healthy `Voice CENTER` run. 294 guard updates with 0 owner revocations proves normal `VOICE(1)->IDLE(0)` handoff fix no longer falsely aborts. H0/H1 static window 3s PASS in the same run. Both shadow scores 0 near target, so this log does **NOT** demonstrate the guard reacting to externally disturbed angle or nonzero command, nor an active motor hold.

**PENDING:** H2-B actual powered position hold, force disturbance/release, motor current/stall, thermal envelope, CCS_SHB12 PWM0 coast/brake, independence of hardware motor cutoff, NC/STOP physical tests. Remain HARD POWER LOCK `M9H2_POWER_PERMITTED=0U`. **No user log TXT is published to public GitHub; only this aggregate.** Source and MCU SHA remain `5dd1502`; any follow-on docs-only HEAD is NOT a new flashed firmware revision.



## 2026-11-08 — H2-B0 candidate SOURCE, physical power hard-locked

- USER yêu cầu tiến hành H2-B sau khi H2-A 3s trên MCU PASS (source firmware 5dd1502). Source mới xây pure C bounded near-goal policy m9_h2b_hold_policy.c/.h, liên kết H2-A guard cùng seq/timestamp; hysteresis 8/4 RAW, score cap 20 arbitrary, slew 3/tick, reject sign away from goal; STOP/NC/owner/sensor/timeout trúng guard thì policy hủy.
- Không có H2 GPIO/DIR/CCR write. Compile hard locks M9H2B_POWER_STAGE_ENABLED=0, verified motor PWM0 và on-time0 cùng H2-A PERMITTED0. Candidate score tuyệt đối không có đơn vị PWM/torque. Các bản ghi M9H2_GUARD mới gồm bState/bReason/bPeak/bEligible/bVeto/bBlocked/bCcr nhưng powered/duty vẫn0.
- Manual CCS_SHB12 uploaded by USER ghi board 12A continuous/30A peak, iLIMIT and overcurrent/overtemperature, tùy chỉnh ACCE/DECCE; đây KHÔNG phải đặc tính stall/thermal an toàn của motor DC riêng. PWM0 coast/brake, motor current/temp và cắt nguồn độc lập chưa xác minh.
- Test source tests/host/m9_h2b_policy_host_test.c + tools/verify/verify_m9_h2b_policy.py với GitHub Actions strict Linux GCC và Windows PS parser. MCU H2B0 3s log cần Build/Flash sau exact CI; không phải H2-B1 powered PASS.
- H2-B1 active motor duty/wiring cần thêm dữ liệu vật lý, STOP/NC owner safety + current/thermal commissioning; chưa code bật công suất. Tài liệu docs/M9_H2B_POWER_GATE_2026_11_08.md.

**M9 H2-B0 SOURCE CI PASS 2026-11-08:** Firmware commit 9e4f4533b9c7de820295f9c36ceab28541048dc0, GitHub Actions 42460572191 completed SUCCESS: Linux GCC exact-C H2-B0 candidate + hard-power-lock verifier and H0/H1/H2-A regressions; Windows PowerShell 5.1 syntax PASS. Target CubeIDE Build/Flash/H2B0 MCU log remains PENDING. H2-B1 powered hold not implemented (unknown motor stall current/temp, driver PWM0 coast/brake and independent cutoff). Docs-only HEAD after this report is not new firmware.


## 2026-11-08 — H2-B0 on-MCU: one healthy static 3003ms window PASS

Nguồn: file UART riêng tư do người dùng gửi, `M9H2_GUARD_20261108_151606.txt`. Đã kiểm tra đủ ba dòng H0/H1/H2, cùng firmware `819f635aafbe9dde3ee0e4b9c5c8e6cbc282e0c2`, `seq=1`, `source=2` (Voice CENTER). Chỉ công khai kết quả tổng hợp này; không đưa TXT gốc vào repository.

| Hạng mục | Kết quả quan sát |
|---|---|
| Phiên H2-A | COMPLETE state6, reason1; 3003ms; 268 updates; fresh L/R267/268 |
| H2-B0 | COMPLETE bState3, bReason1; bPeak L/R0, bEligible L/R0, bVeto L/R0, bBlocked0 |
| Quyền / cảm biến | deniedOwner0, deniedNC0, sensorErr0, blockBits0; modeStart1 -> modeNow0, modeOK1, voiceBusy0 |
| Đầu ra HOLD | bCcrL/R0, dutyL/R0, powered0, shadowOnly1, dropped0 |
| H0 đối chiếu cùng phiên | 3003ms; peak drift1/1RAW; samples268/269; bad/jump/drop0; wheelsMoved0 |
| H1 đối chiếu cùng phiên | error cuối5/2RAW; filtered peak velocity0/0, peak command0/0; noise suppressed7/0; bad/stale/jump/drop0 |

**Kết luận:** H2-B0 **MCU STATIC INTEGRATION/TELEMETRY PASS giới hạn một lượt Voice CENTER khỏe mạnh**. H0/H1/H2 khớp phiên; bình thường VOICE->IDLE không hủy guard, policy kết thúc đủ cửa sổ và các giá trị đầu ra HOLD bằng0. UART chứng minh firmware đã chạy trên MCU tại SHA nêu trên; phiên này không cung cấp riêng transcript lệnh CubeIDE Build/Flash.

**Giới hạn:** H2 peak error6/3RAW, thấp hơn ngưỡng engage8RAW; không xuất hiện candidate khác0. Vì vậy chưa kiểm chứng thực tế ngưỡng vào/nhả, chặn sai dấu, phản ứng ngoại lực/nhả tải, fault-injection STOP/NC/sensor hoặc mô-men giữ. Những bài HOST đã có vẫn là bằng chứng phần mềm riêng. Không mở khóa PWM hoặc suy an toàn điện/nhiệt từ cửa sổ tĩnh.

**Điểm tiếp tục:** Không yêu cầu người dùng lặp H0/H1 130 frame hay chính lượt CENTER này. H2-B1 powered và H3 integration còn chờ đặc tính motor current/thermal/stall, CCS_SHB12 PWM0 coast/brake/ACCE-DECCE và thiết kế cấp quyền actuator có STOP/NC/cắt nguồn phù hợp. Bản cập nhật này chỉ sửa tài liệu; firmware đã chạy vẫn là `819f635`, không yêu cầu build/flash lại vì commit docs mới.

**USER clarification (2026-11-08):** Động học chưa hoàn thành để tích hợp/nạp vào firmware; SELECT tạm hoãn. Không tự đồng nhất hai trạng thái hoặc coi nội suy RAW của Voice là động học bánh xe hoàn chỉnh.


## 2026-11-08 — Motor-lead current baseline and H2-B1 bench design

**Nguồn:** người dùng báo số đo trực tiếp trong chat, xác nhận vị trí đo là dây từ driver ra motor. Không phải dòng nguồn cấp driver và không phải telemetry dòng do STM32 ghi.

| Trạng thái được người dùng mô tả | LEFT | RIGHT |
|---|---:|---:|
| Đang chạy về CENTER | 0,8–1 A | khoảng 2 A |
| Sau khi đến đích, đã dừng | đồng hồ đọc 0 A | đồng hồ đọc 0 A |

**Phân loại dữ liệu:** số đo do USER cung cấp, chưa có tệp đo theo thời gian, model/băng thông đồng hồ, giá trị peak/RMS hoặc nhiệt độ. Chưa thể coi là dòng khởi động đỉnh, dòng stall hoặc dòng HOLD liên tục an toàn. Các mức 5A trái/10A phải trước đó chỉ được ước lượng từ công suất80/200W đang thảo luận; không lưu chúng như rating dòng của nhà sản xuất. Driver12A là thông số khả năng driver trong manual; chưa xác minh ngưỡng bảo vệ/iLIMIT thực trên từng board.

**Ý nghĩa đối với M9:** đã có baseline dòng chạy trên motor để đối chiếu bài thử sau. Đồng hồ đọc0A khi dừng phù hợp firmware819f635 không cấp PWM HOLD; riêng quan sát này không xác định PWM0 là coast hay short-brake. Không suy PWM thành ampere hoặc cho rằng LEFT1A/RIGHT2A là giới hạn giữ lâu. Firmware hiện không có đường phản hồi dòng/nhiệt từ đồng hồ; giới hạn PWM/thời gian không được gọi là giới hạn dòng thực.

### Phần thiết kế H2-B1 có thể tiếp tục từ source đã kiểm tra

- B1 bench phải thử riêng từng trục; bốn bánh và trục không được thử giữ đầu ra0; boot OFF, một yêu cầu kích hoạt có chủ đích và phiên hữu hạn. Cơ chế kích hoạt, PWM cap, on-time và duty/thermal budget chưa chốt; không thay khẩu lệnh49 byte hoặc nút PS2 đang dùng mà không có đặc tả.
- Source `Steering_PositionFinish()` tắt cả hai CCR trước khi gọi H2; `Control_Arbitrate()` ở IDLE gọi `Turn_Motors_Stop()`, còn `M9H2_IdleUpdate()` hiện yêu cầu cả hai CCR0. Vì vậy H2-B1 cần thiết kế quyền actuator riêng có giám sát, không nối thẳng score vào TIM và không bỏ điều kiện chủ sở hữu của H2-A để lách gate.
- NC ISR `Steering_SafetyOnLimitInterrupt()` đang cắt trực tiếp TIM12_CH2 hoặc TIM14_CH1 theo trục; STOP, fault, sensor stale/invalid, NC, chủ sở hữu mới và hết phiên phải hủy quyền HOLD, ngăn superloop cấp lại sau cắt. M8 Position/Manual/SELECT/Voice45/R2 giữ quyền ưu tiên hiện có.
- Bài thử đầu cho phần cấp lực cần mục tiêu là đo dòng khi HOLD thực sự hoạt động, trên gá, giới hạn phiên và từng trục; chưa đưa ngoại lực/nhả tải vào bài đầu. Mức thử dựa đặc tính motor/driver và phép đo thực, không lấy arbitrary score20 hoặc dòng chạy vừa báo làm giới hạn an toàn.
- Phản ứng ngoại lực/nhả tải và nhiệt độ dưới thời gian giữ dài hơn là nghiệm thu tiếp theo; phối hợp khi xe chạy thuộc H3. Không đánh dấu HOLD/thermal/load PASS từ baseline dòng chạy.

**Trạng thái:** đây là cập nhật dữ liệu và thiết kế bài thử, KHÔNG phải firmware H2-B1 đã triển khai hoặc được phép cấp điện. Không thay Core/tools/driver setting. Firmware đang chạy vẫn819f635; không yêu cầu build/flash hoặc lặp130 frame H1 vì commit docs này.

## 2026-11-08 — Phạm vi và source H2-B1 liên tục hai trục

**2026-11-08 — USER clarified FULL H2-B1 (not H1):** delivery is persistent TWO-axis position HOLD, no3s expiry and no single-axis/short-session substitute. Full C controller + atomic HAL owner route + main idle/PS2/Voice/NC handoff are now SOURCE-STAGED with local strict GCC tests120s(controller)/60s(main hooks) PASS. Physical commissioning remains CLOSED0; PWM caps/gains/reversal timings are unverified, so no powered HOLD is enabled or claimed. GitHub CI on the new source and CubeIDE/MCU validation remain separate. See docs/M9_H2B1_FULL_HOLD_2026_11_08.md.

**Nguồn hiện hành:** [H2-B1 full HOLD](milestones/m09/reports/M9_H2B1_FULL_HOLD_2026_11_08.md). Các đề xuất bench từng trục/phiên ngắn phía trước được giữ làm lịch sử, không phải phạm vi bàn giao đã chốt. H2-B0 và guard3s vẫn là quan sát cũ riêng; H2-B1 không dùng timer đó để kết thúc mục tiêu.



## 2026-11-08 — MCU H2-B1 chưa commissioning và nhận diện motor

**2026-11-08 — H2-B1 MCU uncommissioned integration observed:** private UART firmware `4d004757f48f67c1b1b5192b8020c3e8d196ba9a`, four complete lines across seq1/source2 CENTER and seq2/source3 Voice angle. Both retain two goals beyond5s (5002/5001ms), active1/state2/reason7, commissioned0/lease0, all PWM/peakPWM/appliedMs/everApplied0. This is LIMITED MCU target-retention/telemetry PASS, not powered HOLD, current/thermal/load or fault-injection acceptance. Latest DOCX identifies DC775 geared motors: wheel110rpm x4, TURN LEFT30rpm, TURN RIGHT32rpm; manufacturer/winding/gearbox model and safe stationary current are not specified. See docs/M9_H2B1_FULL_HOLD_2026_11_08.md. Earlier pending/819f635 notes below are dated history.

Thông số motor theo DOCX mới: DC775 giảm tốc, bánh110rpm x4, láiLEFT30rpm, RIGHT32rpm. Chưa có hãng/mã cuộn dây/hộp số hoặc giới hạn dòng đứng giữ. `dropped=1` ở seq2 là trạng thái chờ bị thay thế khi Begin phiên mới theo adapter, không phải bộ đếm lỗi cảm biến. Bản ghi tổng hợp và giới hạn: [H2-B1 full HOLD](milestones/m09/reports/M9_H2B1_FULL_HOLD_2026_11_08.md). Không thay source hoặc cần nạp lại cho commit tài liệu này.


## 2026-11-09 — H2-B1 powered tuning source

**2026-11-09 — USER-authorized powered H2-B1 tuning:** USER requests actual continuous two-axis HOLD using existing STOP/NC, without a prerequisite motor-supply disconnect test. New profile1=TUNING permits PWM after fresh eligible BOTH-DONE; POWER_COMMISSIONED remains0 and means current/thermal acceptance is pending, not power locked in profile1. Initial engineering caps LEFT30/RIGHT10CCR (3%/1%), independent PD/slew,200ms reversal blank; no-progress1s and recoverable output-time budget cut BOTH axes on tuning fault, with no auto-resume. No fixed HOLD session expiry. Boot has no target/output. Source/HOST verified locally; new CubeIDE build/flash/physical test still pending. See docs/M9_H2B1_POWERED_TUNING_2026_11_09.md. Older closed-power/pending notes below are dated history; do not demand the rejected disconnect pretest or repeat validated H1/H2-B0/unpowered B1 logs.

Cấu hình thử có thể cấp lực thật, không tương đương nghiệm thu motor. Xem [quy trình hiện hành](milestones/m09/reports/M9_H2B1_POWERED_TUNING_2026_11_09.md). Bản cập nhật thay Core/tests/collector nên cần build/flash mới; không dùng log4d004757 để nghiệm thu bản này.


## 2026-11-09 — First powered-tuning MCU log received

**2026-11-09 — First MCU powered-tuning register-output/cutoff evidence (NOT HOLD response PASS):** private UART M9H2B1_HOLD_20261109_172834.txt has3 complete rows, SHA621a5ce87385600314404bc8866662c0102f4df4 seq1/source2 CENTER/profile1. WAIT_DATA at37ms -> HOLDING at109ms -> FAULT reason11(NO_PROGRESS) at1868ms, active0/lease0/faultAxes1. LEFT peakCCR30, acknowledged nonzero output1007ms, final/peak error23RAW (goal1886,raw1909); RIGHT peakCCR/output-time0, peak error3RAW. Firmware cut both on its response guard, not a captured Voice STOP. Driver torque, release timing, current and thermal result are not established. No automatic PWM increase; next required observation is whether LEFT was released promptly or still externally held during the no-progress interval. Docs-only update: keep MCU621a5ce, do not reflash or repeat old static logs for this record.

Số liệu và giới hạn: [báo cáo powered tuning](milestones/m09/reports/M9_H2B1_POWERED_TUNING_2026_11_09.md). Chưa có dữ liệu nhả tác động/dòng/nhiệt; không kết luận nguyên nhân hoặc tự tăng cap.



## M9 resumed — Rotate foundation

**HIỆN HÀNH 2026-11-09 — TIẾP TỤC M9 TRÊN NỀN ROTATE ĐÃ FIX.**
Theo chỉ thị mới, M9 đã được tiếp tục trên `feature/m9-steering-active-position-hold`.
Nền firmware là `b382354ec1592589843f4b579643e5b1abbbecf0`, đã có xác nhận Rotate
RIGHT5s/LEFT10s; hồ sơ nền là `22e7eb5cd18c2441e89af1170831efe39fbc38a8`.
Tích hợp toàn bộ M9 mới nhất từ `3df43edde8f53b5e84561704189a83ac8286a56b`.
Commit tích hợp dùng22e7eb5 làm parent thứ nhất và3df43ed làm parent thứ hai,
giữ cả lịch sử, không force-push và không đổi nhánh M8 đã thử thành công.
Các ghi chú M9 tạm dừng bên dưới là lịch sử đã được chỉ thị này thay thế.
Cả hai fix Rotate được giữ: R2 tiếp tục khi chỉ có RPM bánh thụ động; timer spin
chỉ tính từ lúc wheel API nhận lệnh. M9 nhường HOLD ngay khi Rotate hoàn chỉnh
đang chờ arbitration, cắt lease/deadline cũ trước khi R2 ghi PWM đầu tiên.
Giữ candidate M9 LEFT300CCR/<=200ms, RIGHT85CCR/<=12ms và PD30/10 như3df43ed;
chưa có log hardware xác nhận candidate HOLD này. Rotate PASS của b382354e
không tự chuyển thành hardware PASS của bản M9 tích hợp. Xem [báo cáo tích hợp](milestones/m09/reports/M9_ROTATE_BASE_INTEGRATION_2026_11_09.md).
