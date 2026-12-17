# Trạng thái dự án Xe tăng cướp bóng

## 1. Trạng thái hiện hành

Cập nhật **17/12/2026** (phiên 16–17/12). Người vận hành duyệt toàn bộ phương án M11. Khi tiếp quản, kiểm tra HEAD thật và CI đúng branch/SHA.

| Trường | Giá trị |
|---|---|
| Milestone hiện hành | M11 — Smart HMI & AI Integration |
| Nhánh phát triển được chỉ định | `feature/m11-esp32-hmi-ai` |
| HEAD nhánh đã xác minh | `977b5feddfdedbabe65eea33966747d1526427cd` (docs-only bàn giao AI; CI mới pending) |
| Firmware ESP32 đang thử | `337ad8d60a0f9472596d137586c980de1e9f06dd` (CI 3/3 SUCCESS, HMI boot ảnh xác nhận, Talk chưa hoạt động) |
| Mốc source firmware HMI V1.5.1 | `33962c1717effb9c1c2f6ef9dc38c53084046bcc` |
| Hồ sơ bàn giao | `docs/milestones/m11/M11_SESSION_HANDOFF_2026_12_16.md` |

[Nhánh M11](https://github.com/Spring-Mustache/control_motor/tree/feature/m11-esp32-hmi-ai) · [Hồ sơ M11 tại SHA](https://github.com/Spring-Mustache/control_motor/tree/33962c1717effb9c1c2f6ef9dc38c53084046bcc/docs/milestones/m11) · [Source ESP32 V1.5.1](https://github.com/Spring-Mustache/control_motor/tree/33962c1717effb9c1c2f6ef9dc38c53084046bcc/firmware/esp32/HMI_V15_1_Landscape) · [Phần cứng chung](HARDWARE_CURRENT.md) · [Roadmap](PROJECT_MILESTONES.md).

## 2. Điểm dừng và bằng chứng

**17/12/2026 — ĐIỂM TIẾP QUẢN:** S04.3 debug Talk. Ảnh LCD V1.7-alpha boot, LIVE, trang AI - Xiaozhi, Wi-Fi tắt, STM32 chưa kết nối, `AI needs LIVE + Wi-Fi` xác nhận voice::tap() đã xử lý ít nhất một lần. Operator bật Wi-Fi nhưng vẫn không Talk được; chưa xác nhận Wi-Fi Online/Internet, status sau tap mới, log serial hoặc nguyên nhân. Không cần nối STM32 để hội thoại. Không reflash/reset tài khoản/đổi baseline trước chẩn đoán. Đọc [bàn giao debug AI](https://github.com/Spring-Mustache/control_motor/blob/977b5feddfdedbabe65eea33966747d1526427cd/docs/milestones/m11/M11_AI_DEBUG_HANDOFF_2026_12_17.md). Bước kế xin ảnh AI sau bật Wi-Fi và tap một lần; phân biệt Wi-Fi bật với Online, nếu Online mà không tiến triển thì thu log USB COM3 115200 và thêm diagnostic nếu cần. Backup 16MiB giữ local, chưa thử restore. S03 UART V1.5.1 bench PASS theo operator, V1.7 UART chưa retest; sensor/jitter hoãn. Docs-only, không thay source firmware hoặc artifact. Local git cuối xác nhận 607ddd2; không giả định đã pull mới.


**17/12/2026 — V1.7-alpha target CI PASS:** Exact SHA 337ad8d60a0f9472596d137586c980de1e9f06dd: 50014594651 (STM32/handoff), 50014594645 (HMI regression), 50014594613 (IDF target + package) đều SUCCESS. Artifact 17096992971, ZIP SHA256 2fdae07085d3374401b5c027835f5bc2d6dfc50fa5503ca58cf2b6fcf6641e87; build manifest log ESP32-S3 DIO 16MB 80m, 0x0 bootloader/bootloader.bin (20848), 0x8000 partition_table/partition-table.bin (3072), 0xe000 ota_data_initial.bin (8192), 0x10000 hmi_v17_xiaozhi.bin (1680704). Node.js deprecation và ESP_SR partition warning (wake word chưa tích hợp); không coi là hardware PASS. Operator đã có backup 16MiB SHA256 ghi trước, restore chưa thử; verify backup/artifact hash trên laptop, ESP32 riêng COM3, ngắt UART khi flash, không erase all, không đổi STM32. Nạp thử và nghiệm thu HMI/AI/account còn OPEN; chưa thực hiện flash. Không tạo release. Local operator trước đó 607ddd2, chưa xác nhận pull 337ad8d.


**17/12/2026 — V1.7 target CI fix #2:** 607ddd2 exact run 50008485880 FAIL ở 2007/2013 compile; 4 errors cùng 2 dòng Telemetry.h:14,16 bị IDF nâng warning misleading-indentation thành error; chưa link. 50008485967/50008485925 SUCCESS. Local operator đúng 607ddd2. 337ad8d sửa scope pragma quanh parser frozen, include order, giữ strict warning khác, không đổi baseline V1.5.1/STM32; CI timeout 60m, packaging kiểm toàn bộ manifest (chip, offsets, size, overlap, SHA). CI mới chưa kết luận, chưa flash. Không yêu cầu operator cài IDF, nạp stock hoặc re-run commit lỗi.


**17/12/2026 — V1.7-alpha candidate:** Loa/mic/Xiaozhi stock đã hoạt động theo operator, bỏ echo test. Backup 16 MiB file local private, esptool 5.7.0, COM3 ESP32/COM4 STM32, hash operator đã ghi ở handoff, restore chưa thử. Candidate riêng firmware/esp32/HMI_V17_Xiaozhi (Arduino 3.3.12 as ESP-IDF 5.5.5 component, esp_xiaozhi/ES8311/Opus, manual Talk/Stop/Cancel, read-only MCP H1). Baseline STM32 + V1.5.1 giữ nguyên, chưa flash, chưa nghiệm thu audio/AI/hardware. CI a39515c run 50008270211 FAIL host format-security, target skipped; sửa 607ddd2, exact CI 50008485880/50008485967/50008485925 pending. Chỉ review artifact sau build PASS; không flash/erase tự động; no wake/AEC/voice nav alpha, tài khoản cũ chưa xác nhận tương thích. M11 docs a52c956 CI 50004201229/50004201177 SUCCESS.


**17/12/2026 — S04.1:** STM32 sender 36aa4ce CI 2/2 SUCCESS; operator báo Build, Debug, HMI LIVE nhận sau khi nối đủ TX/RX, Suspend mất kết nối và Resume phục hồi. Chốt UART bench USER-REPORTED PASS, không kết luận nguyên nhân dây thứ hai, chưa xác minh exact flash/capture/timing và Live Expressions bất thường. Sensor/status/jitter hoãn đến khi có thiết bị. Giữ nguyên firmware, không đổi dây; source HMI thực `Serial0.begin(115200,SERIAL_8N1,44,43)` (khác nhãn tài liệu hãng). S04.1 board audit tìm được upstream ES3C28P SHA 8b51b123bcbc4bd7877f5fcab326fb774bff4f78, ES8311 audio, I2C chung touch, stock chưa touch/H1. Không flash stock; next xác minh speaker HORN và chuẩn bị môi trường/backup. Kế hoạch: docs/milestones/m11/M11_S04_AI_INTEGRATION.md. Không đổi STM32/ESP32 source, chưa build Xiaozhi.


**17/12/2026 — M11-S03.3:** 51645de CI 2/2 SUCCESS (49907951438/49907951343); operator log local đúng SHA sạch, đã build CubeIDE user-reported chưa có console errors/warnings. HEAD `36aa4ce1d1df8d47829fa5ca828ae96ab0086cdb` thêm Services H1 sender/scheduler + hook foreground, không đổi IOC/pin/linker/M9/M10; USART2 IT 115200 8N1 10Hz, bỏ lượt busy, snapshot dữ liệu hiện có, no I2C bổ sung. Wheel validity dựa firmware availability và sample age, steering group chỉ valid với target thật + sensor/cache hợp lệ, battery invalid. CI mới chưa kết luận, chưa pull/build/flash/đấu dây/cấp motor bản sender. Kiểm CI exact SHA rồi local ff-only + build và S03.4 bench; chưa nghiệm thu timing/jitter/hardware.


**17/12/2026 — S03.2 Generate Code:** Người vận hành cấu hình USART2 PD5 TX/PD6 RX, 115200 8N1, 48MHz, NVIC15/0, không DMA, Generate tại thư mục chính. Diff 9 file; tái tạo 6 source/IOC blob khớp prefix hash cung cấp. HEAD `51645de4fe31824d344a219828a9528997318ba5` giữ cấu hình USART2, phục hồi I2C Timing 0xB0420F13, huart3 EV, .cproject Services Debug/Release và baseline settings; thêm guard USART2/USART3; không đổi thuật toán, M9/M10 branch, chưa sender. CubeMX GUI vẫn tự tính lại Timing, guard không tự sửa. Local chưa pull bản này, cần stash bản generate rồi ff-only, không pop/drop; CI mới chưa kết luận; chưa build CubeIDE/flash/đấu dây/cấp motor. Tiếp theo verify CI và build rồi S03.3 nonblocking H1.


**M11-S03.2 — cập nhật 17/12/2026:** Người vận hành chốt sử dụng một thư mục `D:\STM32 task\control_motor` với workspace CubeIDE quen thuộc. M10 local đã stash -u (nhãn Backup M10 local before switching to M11); fetch/switch/pull M11 thành công, sạch tại a251053 theo log. Clone phụ không dùng, chưa xóa. CI a251053 [STM32/guard/handoff](https://github.com/Spring-Mustache/control_motor/actions/runs/49884476713) và [HMI](https://github.com/Spring-Mustache/control_motor/actions/runs/49884476813) SUCCESS; Release tùy chọn skipped. HEAD docs-only `a9207ecdd3cc9f69a2c6263dc89ae0fd427ce852` cập nhật README và bàn giao; không đổi firmware/IOC/guard. Tiếp theo pull ff-only trong thư mục chính, Refresh CubeIDE, kiểm I2C1/2 trước USART2/Generate Code. Không flash/đấu UART/cấp motor. Các chỉ dẫn clone riêng, trạng thái CI pending hoặc local M9/M10 phía dưới là snapshot lịch sử.


**S03.2 CI bổ sung:** `dc58ee8` ARM build/link và Windows PASS, context gate FAIL do thiếu roadmap trong cùng commit. Đã bổ sung roadmap ở `a251053f16267999aa3a835a7190abff72e5bc14`; không nới guard, chưa có kết luận CI mới. Chưa Generate Code/flash. HMI run 49883936721 và context run 49883936620 của dc58ee8 cần phân biệt.

**17/12/2026 — S03.2:** Người vận hành chốt M11 trên M10 kế thừa M9 Profile 4, giữ AS5600, hoãn Koyo TRD-NA720NWF5M/MCU UART/PCB. M11 clone riêng sạch `D:\STM32 task\control_motor_M11` ở `eaf62bb`; giữ nguyên local M10 dirty. M11 HEAD `dc58ee8357e379571f1f85bf9ff4847ab7d8a29a` đồng bộ IOC I2C1/2 Standard 0xB0420F13 với source, guard Timing và Services Debug/Release; không đổi firmware C, pin, linker, M9/M10. CI eaf62bb cả hai run 49877014591/49877014496 PASS; CI bản vá chưa kết luận. Bước tiếp theo kiểm CI rồi ff-only M11, mở CubeMX kiểm Timing thực tế trước USART2/Generate Code, rà diff/guard/build; chưa flash/đấu dây. Các ghi chú cũ dưới đây là snapshot lịch sử.


**Cập nhật bổ sung 17/12/2026:** 7/7 mục thao tác S03.1 đã USER-REPORTED PASS: USB receipt, timeout xóa số, recovery, LIVE isolation, Wi-Fi off, bốn mức sáng và giữ 50% sau reboot, boot LIVE. Chưa có exact flash/font, đo timeout, Wi-Fi NVS và font/Back riêng; chưa đóng nghiệm thu tổng thể. CI exact source `33962c17` cả hai workflow PASS (host, ESP32 target, ARM build; Release skipped). HEAD docs-only `eaf62bbc588bd3ff9d4f9aa3bf52409eb3d6b500`, [acceptance cập nhật](https://github.com/Spring-Mustache/control_motor/blob/eaf62bbc588bd3ff9d4f9aa3bf52409eb3d6b500/docs/milestones/m11/M11_ACCEPTANCE.md); CI của HEAD docs-only chưa có run tại lần kiểm tra đầu tiên. Bước kế tiếp S03.2 audit chỉ đọc USART2/IOC, bảo toàn M9/M10, chưa Generate Code/flash/đấu UART hoặc cấp motor. Các ghi chú S03.1 bên dưới là snapshot trước xác nhận này.


- **M11-S03.1 đang mở.** Baseline ZIP HMI V1.5.1 SHA256 e61bfb49491b39e99bb41a157fa51cb9985b07618e739fb05b2d4222b1009e9b; 19 file Git blob khớp nguyên byte. Nhánh tách từ M10 `b66badd37c6ae302acec0e03c502b4129b79d082`; Core/Drivers/Services/IOC/linker STM32 không đổi (đã kiểm diff).
- HMI V1.5.1 LCD tạm ổn theo người vận hành; USB TEST nhận dữ liệu ở V1.5 theo người vận hành. V1.3.1 có build log; V1.5.1 chưa có log target/flash exact baseline hoặc nghiệm thu timeout/recovery riêng. Hai host tests C/C++ chạy PASS, riêng C++ warning misleading-indentation được miễn lỗi giữ baseline. AI placeholder chữ, chưa Xiaozhi/TTS; Wi-Fi tùy chọn, web chưa triển khai.
- CI exact SHA/branch: [M11 HMI run 49873658971](https://github.com/Spring-Mustache/control_motor/actions/runs/49873658971) và [inherited regression run 49873658759](https://github.com/Spring-Mustache/control_motor/actions/runs/49873658759) đã xuất hiện ở trạng thái queued khi ghi bản này; phải kiểm tra lại conclusion/job thực tế, không coi là PASS. Không phát hành Release tự động.
- **Việc tiếp theo:** kiểm V1.5.1 LIVE/USB TEST cách ly, dừng gửi >1 giây + render phải xóa số/báo mất kết nối, gửi lại tự phục hồi; nghiệm thu font/nút/brightness/NVS/Wi-Fi theo phần còn thiếu. Sau đó S03.2 audit USART2 và IOC/source, chuẩn bị workspace STM32 riêng. Chưa Generate Code, chưa flash STM32. [Acceptance](https://github.com/Spring-Mustache/control_motor/blob/33962c1717effb9c1c2f6ef9dc38c53084046bcc/docs/milestones/m11/M11_ACCEPTANCE.md).
- **M10 vẫn mở, không bị thay thế hoặc đóng nghiệm thu:** nhánh `feature/m10-ethernet-windows-ubuntu`, HEAD `b66badd37c6ae302acec0e03c502b4129b79d082`, source STM32 `adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d`. [Hồ sơ M10](https://github.com/Spring-Mustache/control_motor/tree/b66badd37c6ae302acec0e03c502b4129b79d082/docs/milestones/m10), [CI M10](https://github.com/Spring-Mustache/control_motor/actions/runs/48847725889). Windows link 100 Mbps/IP user-reported; chưa Generate Code/flash/ping/UDP trên MCU, Ubuntu S02 và S03 chưa làm. I2C1/I2C2 .ioc 0x2010091A vs main.c 0xB0420F13 phải xử lý trước Generate Code; bảo toàn local M9 b1c1e9c4 và hai .settings thay đổi theo ghi nhận cũ. Kiểm lại máy trước thao tác.
- **M9 giữ nguyên:** HEAD `7fd8ab82552efb59de12d12e6960eaeda8149d16`, Profile4 source `b1c1e9c4d8f7d191b21123a328ee1dea550595da`; chống ngoại lực/no hunting chỉ user-reported định tính. [Hồ sơ M9](milestones/m09/README.md).

Trạng thái M10 trước khi chuyển đầu việc M11 được giữ tại [snapshot main aab48e59](https://github.com/Spring-Mustache/control_motor/blob/aab48e594f2a4e9a3a35faa15c2532a42d654eee/docs/PROJECT_CURRENT.md).

## 3. Tiếp quản và làm tiếp

1. Đọc yêu cầu mới nhất, trang này và HARDWARE_CURRENT.md tại HEAD thực tế của main. M11 là đầu việc hiện hành; nếu người vận hành yêu cầu M10/M9, dùng đúng nhánh và SHA của mốc đó.
2. Xác định nhánh/SHA từ mục tiêu; đọc CONTEXT_HANDOFF.md đủ 17 mục, roadmap, CHAT_B_START_PROMPT.md, hồ sơ milestone, source và IOC có liên quan; đối chiếu history/diff. Handoff root main là lịch sử, không thay thế hồ sơ nhánh hiện hành.
3. Kiểm Actions theo cả head_branch và head_sha; ghi riêng host, ARM/CubeIDE build, ESP32 target build, flash, user-reported và hardware. Không suy CI PASS là hardware PASS. Không tự Generate Code, flash, điều khiển hoặc sửa workspace local khi chưa đủ điều kiện.
4. Báo điểm dừng và bước tiếp theo; nếu chat cũ không truy cập được, nói rõ hồ sơ GitHub là nguồn đang có. Ghi đầy đủ quyết định, lỗi, cách đã thử, bằng chứng và phần còn mở.
5. Khi code thay đổi, cập nhật handoff 17 mục và roadmap cùng commit; giữ nguyên đặc tả gốc 386 dòng. Khi HEAD nhánh đổi, xác minh rồi cập nhật pointer tại main. Giữ phần cứng chung trên main, không merge các nhánh lịch sử chỉ để lấy docs. Release chỉ khi user yêu cầu thủ công publish_release=true.

[Lời nhắn tiếp quản](CHAT_B_START_PROMPT.md) · [Chính sách CI/Release](CONTEXT_RELEASE_POLICY.md).
