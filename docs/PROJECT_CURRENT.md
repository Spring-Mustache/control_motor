# PROJECT CURRENT — XE TĂNG CƯỚP BÓNG

## 1. Mục đích

Đây là tệp điều hướng trạng thái hiện hành của dự án STM32F767ZI.

Repository: https://github.com/Spring-Mustache/control_motor

Các phiên ChatGPT mới phải đọc tệp này để tìm nhánh phát triển đang được chỉ định, sau đó kiểm tra lại dữ liệu GitHub thực tế.

**Không được coi nhánh, SHA hoặc milestone ghi trong tệp này là bất biến.**

### Hồ sơ phần cứng toàn cục — 11/12/2026

**Bắt buộc đọc [docs/HARDWARE_CURRENT.md trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md)** khi tiếp quản hoặc cải tiến bất kỳ milestone nào, kể cả M6/M7/M8/M9. Đây là nguồn chuẩn duy nhất cho cấu hình và quy hoạch phần cứng chung, độc lập với nhánh/milestone; mọi cập nhật phần cứng chung ghi tại đây trên main.

Khi làm milestone cũ, đọc thêm IOC/source và tài liệu lịch sử tại SHA mục tiêu; phân biệt hardware thực tế, cấu hình firmware và đề xuất chưa triển khai. Không tự áp pin mới hoặc merge main vào nhánh cũ. Không duy trì bản pin map chung song song trong từng milestone. Snapshot phục vụ tái lập giữ nguyên theo commit.

Ngày 11/12/2026: bản quy hoạch 16 GPIO mở rộng, LiDAR/IMU/đo pin/HMI/CAN/RTK được chuyển về hồ sơ toàn cục. Chỉ thay Markdown. HEAD M10 tại lần cập nhật điều hướng: `e2c26b623531b3b79953a04c0b4675f177116ee2` (docs-only; source baseline `adb381c8` không đổi). CI exact SHA cần kiểm lại; đây không phải chuyển milestone, Generate Code, flash hoặc hardware PASS. Các mốc 13/11 ở dưới là lịch sử.

## 2. Trạng thái được ghi nhận

Ngày đối chiếu: **13/11/2026**

| Trường | Giá trị |
|---|---|
| Milestone hiện hành | M10 — Ethernet STM32F767ZI ↔ Laptop (Windows → Ubuntu) |
| Nhánh phát triển được chỉ định | `feature/m10-ethernet-windows-ubuntu` |
| HEAD M10 đã xác minh — CubeMX-safe source patch | `3ecefbf744461e4059bb2f4e7abcc87f8744e073` |
| Mốc M10 CubeMX-safe + HOST/ARM CI PASS | `3ecefbf744461e4059bb2f4e7abcc87f8744e073` (baseline Ethernet cũ: `2b96e0ea`) |
| Hồ sơ bàn giao | `docs/M10_SESSION_HANDOFF_2026_11_13.md` |
| Bộ điều khiển M9 được bảo toàn | PI vị trí + D vận tốc, không sửa thuật toán |
| Giai đoạn M10 | S01 — 9 bước CubeMX đã kiểm; đã sửa source CubeMX-safe, CI HOST/ARM PASS; **chưa Generate Code/flash/hardware PASS** |
| Động học tổng thể | Chưa hoàn thành tích hợp |
| SELECT tự động | Tạm hoãn theo quyết định người dùng |

HEAD M10 trên là ảnh chụp lúc lập hồ sơ ngày 13/11/2026, không thay thế việc lấy HEAD mới từ GitHub khi tiếp quản hoặc sau mỗi commit trên M10.

**M9 được đóng băng ở nhánh `feature/m9-steering-active-position-hold` HEAD `7fd8ab82552efb59de12d12e6960eaeda8149d16`.** Mốc source Profile 4 `b1c1e9c4d8f7d191b21123a328ee1dea550595da`; CI ARM/HOST M9 và kết quả quan sát trên xe vẫn được bảo toàn. M10 được tách từ chính HEAD M9, không từ main. M10 đã có thay đổi firmware Ethernet chỉ trên nhánh M10; M9 giữ nguyên và không tự merge ngược M9.

## 3. Kết quả và bằng chứng

**CẬP NHẬT MỚI NHẤT 13/11/2026 — M10 ĐÃ SỬA CUBEMX-SAFE (SOURCE + CI):** Người dùng đã cho phép thực hiện sửa trên nhánh `feature/m10-ethernet-windows-ubuntu`; HEAD mới nhất đã xác minh `3ecefbf744461e4059bb2f4e7abcc87f8744e073`. M10 đưa MPU/MAC và hai lời gọi M9 pin-park/debug vào vùng `USER CODE`; chuyển các module Ethernet tự viết sang `Services/Src` và `Services/Inc`; `.ioc` M10 bật backup/tắt delete/tắt latest FW và ghim FW_F7 V1.17.4; linker Flash giữ nguyên và có bản lưu độc lập `config/M10_FLASH_LINKER_BASELINE.ld`. CI run https://github.com/Spring-Mustache/control_motor/actions/runs/43384508013: HOST protocol + CubeMX guard + ARM link/build + PowerShell job SUCCESS tại exact SHA. **ĐÂY KHÔNG PHẢI kết quả Generate Code, FLASHED hay HARDWARE PASS.** Chi tiết `docs/M10_CUBEMX_SAFE_PATCH_2026_11_13.md` và **mục 18** của `docs/M10_ETHERNET_PLAN_2026_11_13.md`. Mục 17 và 9 ảnh cấu hình vẫn là bằng chứng lịch sử; `.ioc` M10 sau bản vá cố ý khác `.ioc` M9 ở một số cờ ProjectManager. **M9 HEAD `7fd8ab8` đóng băng.** Windows local `D:\STM32 task\control_motor` vẫn do người dùng báo đang M9 SHA `b1c1e9c4` với hai file `.settings` modified; trợ lý **không** chuyển nhánh hoặc thay đổi thư mục local. Bước kế tiếp là chuẩn bị thử CubeMX Generate Code **chỉ trên bản làm việc M10 an toàn**, đọc diff, chạy guard và build; chưa flash, chưa mở Ethernet→motor.

**MỐC LỊCH SỬ TRƯỚC BẢN VÁ — 13/11/2026, HANDOFF QUA CHAT / CUBEMX 9 BƯỚC (USER-REPORTED SCREENSHOTS):** Trước khi mở chat mới, đọc **mục 17** trong `docs/M10_ETHERNET_PLAN_2026_11_13.md` trên nhánh M10 tại HEAD tài liệu `0a7aae9221e6c76e3b9d2d727771318400f9621b` và dòng mở đầu của `docs/M10_SESSION_HANDOFF_2026_11_13.md`. Người dùng đã gửi 9 ảnh/cấu hình: ETH RMII 4 Rx/4 Tx descriptor ở SRAM2, polling NVIC OFF, Cortex-M7 MPU NOT USED + I/D cache OFF, PB0 GPIO partial-conflict không chặn 9 chân RMII, toàn bộ 9 GPIO Ethernet, 96 MHz clocks/HSE BYPASS, CubeMX Code Generator và Project Manager. **Kết luận: nền tảng .ioc đã cấu hình sẵn ETH và khớp M10; KHÔNG yêu cầu cấu hình lại ETH; KHÔNG có bằng chứng đã Generate Code hoặc flashed.** `control_motor.ioc` trên M9 và M10 có cùng blob SHA `eaa38ed3069acc16e5c03f208cf9cb6511d778b0`.

**TRẠNG THÁI GIT WINDOWS (người dùng đã báo cáo):** đúng workspace `D:\STM32 task\control_motor`; local branch **`feature/m9-steering-active-position-hold`**, SHA `b1c1e9c4d8f7d191b21123a328ee1dea550595da`; hai file đang sửa `.settings/language.settings.xml`, `.settings/stm32cubeide.project.prefs`; remote `https://github.com/Spring-Mustache/control_motor.git`. Đã đối chiếu bằng `git ls-remote --heads`: M9 `7fd8ab82552efb59de12d12e6960eaeda8149d16`, M10 source `2b96e0eae999e91157a68b3f6dd5069525642d22` (tại thời điểm quan sát), main `98eec12c34a27394e73a07108df64aed3c639510`. M10 docs-only mới hơn ở `0a7aae9221e6c76e3b9d2d727771318400f9621b`. **Không tự chuyển branch/clone vào C:\Users\Home, không reset/restore/pull gây mất hai thay đổi local**. Người dùng quen thao tác PowerShell Git ngay trong đường dẫn trên, muốn từng bước một.

**LỊCH SỬ ĐIỂM NGHẼN TRƯỚC KHI SỬA M10 (không còn là việc cần làm):** CubeMX ETH MAC đang `00:80:E1:00:00:00` trong khi M10 `main.c` tự đặt `02:6D:31:30:00:01`; đoạn gán trong `MX_ETH_Init()` nằm ngoài `USER CODE`. M10 có các chèn thủ công có khả năng bị CubeMX Generate Code ghi đè; `Keep User Code` ON không bảo vệ mã ngoài vùng; Backup OFF và Delete previously generated files ON. M10 runtime MPU code xử lý riêng khi CubeMX MPU NOT USED, cần kiểm nhất quán. **Không Generate Code/flash/hướng dẫn chạy ping/UDP ngay bây giờ.** Bước tiếp theo DUY NHẤT khi tiếp quản: **audit read-only** M9→M10 với `.ioc`, `Core/Src/main.c`, `Core/Src/m10_eth_bringup.c`, linker, MAC/init/USER CODE; đề xuất cách sửa M10 tương thích CubeMX, chờ user chỉ thị cho chỉnh code. Nhánh M9 đóng băng, không thay motor. CI ở source SHA `2b96e0eae999e91157a68b3f6dd5069525642d22` PASS HOST/ARM/PS, chỉ phần mềm; M10 **chưa hardware PASS**.


### M10 Ethernet — tình trạng ngày 13/11/2026

**Windows, USER-REPORTED:** adapter `Ethernet 2` = `192.168.10.10/24`, `Preferred`, link `Up / 100 Mbps`, không gateway. Windows và Wi-Fi giữ nguyên. **Source M10** đã cấu hình IP tĩnh STM32 `192.168.10.20/24`, MAC cục bộ `02:6d:31:30:00:01`, ARP reply, ICMP Echo Reply và UDP Echo cổng 5005 (payload tối đa 512 bytes), không cần LwIP/TCP. **MCU chưa FLASHED và chưa có ping/UDP trên phần cứng**.

**Ethernet bench:** cặp địa chỉ Windows `192.168.10.10/24` và STM32 firmware M10 `192.168.10.20/24` đã chốt cho kết nối riêng hai thiết bị. Trước khi flash/truyền thực, bảo đảm không trùng IP, motor không được cấp nguồn và có firmware M9 để rollback.

**Quyết định mới của người vận hành:** dùng cổng RJ45 tích hợp NUCLEO-F767ZI, không dùng PHY/module rời. Theo ST UM1974, Ethernet onboard dùng LAN8742A, CN14, RMII và yêu cầu JP6/JP7 ON. **Bằng chứng Windows S01.1 ngày 13/11:** người vận hành báo Ethernet 2 (Intel I219-LM) Up/100 Mbps. Đây là bằng chứng link ở đầu laptop, chưa xác minh end-to-end PHY/DMA, ping hoặc UDP trên MCU. Subnet /24 đã được xác nhận trong bước tiếp theo; không đổi Wi-Fi.


Nhánh M10 đã được tạo và có hai tài liệu `docs/M10_ETHERNET_PLAN_2026_11_13.md`, `docs/M10_SESSION_HANDOFF_2026_11_13.md`. `CONTEXT_HANDOFF.md` đủ 17 mục, roadmap và Chat B entrypoint đã bổ sung chỉ thị M10 mà không xóa lịch sử M9.

**Đóng gói cho người thử (13/11/2026):** Đã build CI mới tại exact SHA M10 và đóng gói `control_motor_M10_source_2b96e0eae999.zip` từ `git archive HEAD`, kèm SHA256 và `control_motor_M10_ethernet.{hex,bin,elf,map}` theo cùng manifest SHA. GitHub Actions 43315675126 PASS cả ba job; source và firmware đã được trích ra và giao bằng tệp ZIP trực tiếp trong cuộc trò chuyện. Chưa flashed/hardware PASS.

**M10 SOURCE + HOST + ARM:** tại exact SHA `2b96e0eae999e91157a68b3f6dd5069525642d22`, triển khai Ethernet HAL polling trong `Core/Src/m10_eth_bringup.c`, xử lý gói tại `Core/Src/m10_eth_protocol.c`, DMA descriptors/RX/TX trong SRAM2 noncacheable MPU và linker riêng; không có lệnh điều khiển motor từ Ethernet. GitHub Actions run https://github.com/Spring-Mustache/control_motor/actions/runs/43315675126 **PASS cả 3 job**: 17-section context + C host regression, compile/link ARM exact SHA và cú pháp PowerShell 5.1. Artifact firmware tên `M10-ethernet-2b96e0eae999e91157a68b3f6dd5069525642d22`, chứa `control_motor_M10_ethernet.{elf,hex,bin,map}` và manifest. **Chưa FLASHED, chưa kiểm chứng ping/UDP hoặc thử nghiệm không hồi quy với động cơ hoạt động.**

### M9 đã đóng băng — phần mềm

Firmware Profile 4 đã được triển khai trên nhánh M9.

GitHub Actions của mốc firmware:

https://github.com/Spring-Mustache/control_motor/actions/runs/42759998485

Kết quả: PASS các kiểm tra bắt buộc, bao gồm biên dịch và liên kết firmware STM32F767ZI.

GitHub Actions của commit tài liệu M9 ngày 11/11:

https://github.com/Spring-Mustache/control_motor/actions/runs/42980764616

Kết quả: PASS.

### M9 — kết quả phần cứng

Ngày 11/11/2026, người vận hành xác nhận cơ cấu có phản lực chống tác động bên ngoài và không còn quay qua lại nhiều lần để dò góc trong lần thử đã thực hiện.

Mức chứng cứ: **USER-REPORTED trên xe**.

Lần xác nhận này chưa kèm log SHA firmware MCU, số đo lực, sai số góc, thời gian ổn định, dòng điện, nhiệt độ hoặc nghiệm thu đầy đủ từng trục và tải.

Không được tự nâng kết quả này thành HARDWARE PASS toàn diện.

## 4. Công việc còn mở

**M10 (ưu tiên hiện hành):** 9 bước CubeMX đã kiểm và bản vá source CubeMX-safe đã được commit trên nhánh M10, CI exact-SHA HOST/ARM PASS. **Chưa chạy CubeMX Generate Code thực tế**, vì vậy chưa có bằng chứng generator bảo toàn hoàn toàn source/linker/project trên Windows. Bước kế tiếp là bảo toàn local M9 và hai thay đổi .settings, chuẩn bị bản làm việc M10 riêng khi người dùng cho phép, thử Generate Code có backup, so diff và chạy `tools/verify_m10_cubemx_safe.py` rồi build. Trước khi xác nhận toàn bộ, không flash hoặc cho robot chạy thử; giữ đường rollback M9. Windows S01 chưa ARP/ping/UDP PASS, Ubuntu S02 chưa bắt đầu. Không mở điều khiển motor qua Ethernet.

**M9 (đóng băng, giữ lịch sử):**

- Hoàn thiện động học phối hợp chuyển động của toàn xe và tích hợp khi được yêu cầu.
- Nghiệm thu hệ thống dưới tải thực tế khi có điều kiện phù hợp.
- Chưa có bộ số liệu định lượng đầy đủ về lực giữ, sai số góc, thời gian ổn định, dòng và nhiệt.
- SELECT tự hiệu chuẩn đang tạm hoãn; không tự khởi động lại.
- Giữ nguyên những chức năng M6, M7, M8 và các sửa lỗi Rotate đã được xác nhận, trừ khi có yêu cầu thay đổi mới.

Không tự sửa thuật toán M9 chỉ vì gặp ghi chú lỗi thuộc các phiên bản lịch sử.

## 5. Quy trình bắt buộc cho phiên ChatGPT mới

Khi người dùng yêu cầu "bắt đầu" hoặc "tiếp tục dự án":

1. Đọc chỉ thị mới nhất của người dùng.
2. Đọc tệp `docs/PROJECT_CURRENT.md` và `docs/HARDWARE_CURRENT.md` từ nhánh `main` tại HEAD thực tế, kể cả khi yêu cầu cải tiến milestone cũ.
3. Liệt kê và kiểm tra các nhánh liên quan, commit và lịch sử cập nhật trên GitHub.
4. Đối chiếu nhánh được chỉ định ở đây với các chỉ thị và hồ sơ mới nhất.
5. Nếu nhất quán, lấy HEAD SHA hiện tại của nhánh được chỉ định.
6. Đọc source và hồ sơ tại đúng SHA đó; đối chiếu IOC với hồ sơ phần cứng toàn cục trên main, không mặc định các quy hoạch đã được triển khai:
   - `CONTEXT_HANDOFF.md`, đủ 17 mục (0–16).
   - `docs/PROJECT_MILESTONES.md`.
   - `docs/CHAT_B_START_PROMPT.md`.
   - Tài liệu bàn giao của milestone hiện hành.
7. Kiểm tra GitHub Actions tại đúng SHA.
8. Báo cáo milestone, tiến độ, kết quả kiểm chứng, vấn đề còn mở và bước tiếp theo.
9. **Với M10 hiện hành:** đọc mục 17 (9 bước CubeMX đã kiểm) và mục 18 (source patch đã CI PASS) cùng `docs/M10_CUBEMX_SAFE_PATCH_2026_11_13.md`. Giữ local M9 và hai file .settings; không tự clone/switch/pull/reset, không Generate Code trên local M9 hoặc flash. Chỉ thử generator trên bản M10 đã bảo vệ với git diff và guard.

Nếu tài liệu này chưa được cập nhật nhưng GitHub hoặc chỉ thị mới của người dùng cho thấy dự án đã chuyển milestone, **không được kết luận dự án vẫn ở milestone cũ**.

Phải làm rõ mâu thuẫn bằng bằng chứng và cập nhật tệp chỉ dẫn sau khi xác nhận.

Không tự chọn nhánh chỉ vì nó có commit mới nhất.

## 6. Quy tắc chuyển milestone

Khi người dùng quyết định chuyển sang milestone mới, ví dụ M10:

1. Xác nhận tên milestone và nhánh phát triển được lựa chọn.
2. Cập nhật mục trạng thái hiện hành trong tệp này.
3. Cập nhật hồ sơ bàn giao và roadmap tương ứng.
4. Ghi rõ source baseline, HEAD đã kiểm tra và trạng thái CI.
5. Giữ milestone cũ trong lịch sử; không xóa kết quả nghiệm thu.
6. Kiểm tra lại tệp này sau commit. Khi tiếp tục commit M10, cập nhật snapshot HEAD trong tệp này và đối chiếu CI; không để tài liệu trỏ tới SHA M10 đã lỗi thời.

Không chỉ thay tên milestone mà bỏ qua trạng thái nguồn và bằng chứng.

## 7. Giới hạn và an toàn

Luôn phân biệt SOURCE, HOST TEST, ARM/CUBEIDE BUILD, FLASHED, USER-REPORTED và HARDWARE PASS.

Không tự nhận firmware đã nạp hoặc phần cứng đã nghiệm thu chỉ dựa trên CI.

Không tự thay đổi PWM, STOP, NC, sensor, ownership hoặc giới hạn an toàn.

Không đăng dữ liệu UART/CSV riêng tư công khai khi chưa được phép.

Giữ nguyên đặc tả bàn giao gốc tại `docs/CONTEXT_HANDOFF_REQUIREMENTS_ORIGINAL.md`.

**Nguyên tắc cuối cùng: xác định nhánh hiện hành trước, xác minh bằng chứng sau, rồi mới kết luận tiến độ dự án.**
