**12/12/2026 — TIẾP QUẢN M10.** Tìm phiên bản và lần chạy CI từ [trạng thái trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_CURRENT.md). Mốc source gần nhất trước khi dọn repo là [adb381c8](https://github.com/Spring-Mustache/control_motor/commit/adb381c82bff2fd16c5eb751ed4a2d4cf3ad1f6d), bản sửa tắt checksum offload TX vì giao thức tính checksum bằng phần mềm. M10 vẫn dừng trước Generate Code, flash và kiểm tra Ethernet trên MCU. Khi rà .ioc và source trước Generate Code, kiểm tra cả chênh giá trị timing của I2C1 và I2C2 được ghi trong [IOC](https://github.com/Spring-Mustache/control_motor/blob/e2c26b623531b3b79953a04c0b4675f177116ee2/control_motor.ioc#L12-L17) và [mã nguồn trước đợt sắp xếp](https://github.com/Spring-Mustache/control_motor/blob/e2c26b623531b3b79953a04c0b4675f177116ee2/Core/Src/main.c#L15930). Guard CubeMX hiện chưa kiểm mục timing này. Vị trí công cụ guard là `tools/verify/verify_m10_cubemx_safe.py`. Tra [mục lục cùng hồ sơ](README.md) để biết vị trí kế hoạch và báo cáo.

**11/12/2026 — HỒ SƠ PHẦN CỨNG TOÀN CỤC (DOCS ONLY):** Đọc [docs/HARDWARE_CURRENT.md trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md) khi tiếp quản M10 hoặc cải tiến bất kỳ milestone cũ nào. Đây là nguồn chuẩn chung, không thuộc M10. Đối chiếu IOC/source tại SHA nhánh đang làm; phân biệt cấu hình thực tế, source và quy hoạch chưa triển khai. Không tự áp pin mới lên firmware cũ. [Snapshot lịch sử 11/12/2026](https://github.com/Spring-Mustache/control_motor/blob/50c3e886f602c8bd503a396813fc31bc01806598/docs/HARDWARE_CONNECTION_UPDATE_2026_12_11.md) được giữ tại commit gốc; đường dẫn trong M10 nay chỉ điều hướng về main. Không đổi firmware, không mở M11, không nghiệm thu M10 từ kết quả ping LiDAR. Các bước M10 còn mở giữ nguyên.

**CẬP NHẬT MỚI NHẤT 13/11/2026 — NGƯỜI VẬN HÀNH ĐÃ CHO PHÉP SỬA SOURCE M10:** M10 CubeMX-safe code patch: MPU/MAC trong USER CODE, M9 pin-park/debug calls trong USER CODE, các module Ethernet trong Services, .ioc M10 bật backup/tắt delete/latest FW, giữ FW_F7 V1.17.4, linker baseline và CI guard. Đọc docs/milestones/m10/reports/M10_CUBEMX_SAFE_PATCH_2026_11_13.md và kế hoạch M10 mục 18. M9/Windows local không thay đổi; **chưa Generate Code, flash hay hardware PASS**. CI phải đối chiếu SHA mới.

**BÀN GIAO MỚI NHẤT 13/11/2026 — ĐÃ HOÀN THÀNH 9 BƯỚC KIỂM TRA STM32CubeMX, CHƯA GENERATE/FLASH.** Người vận hành xác nhận trực tiếp bằng ảnh: ETH RMII, descriptor SRAM2, polling/NVIC OFF, 9 GPIO RMII, SYSCLK/HCLK 96 MHz, HSE BYPASS, Cortex-M7 MPU NOT USED + I/D cache OFF, cảnh báo PB0 GPIO không chặn RMII, Code Generator Keep User Code ON nhưng backup OFF/delete ON, Project đúng `D:\STM32 task\control_motor` và FW F7 V1.17.4. `control_motor.ioc` M9=M10 (SHA blob `eaa38ed3...`). Lỗi còn mở của **source M10**: MAC CubeMX `00:80:E1:00:00:00` so với MAC runtime `02:6D:31:30:00:01`; một số chỉnh sửa `MX_ETH_Init()` ngoài USER CODE; Generate Code có thể ghi đè. **ĐỪNG Generate Code, flash, switch local branch, pull/reset hay cập nhật firmware** cho đến khi audit và sửa an toàn với sự cho phép. Local repo `D:\STM32 task\control_motor` đang M9 SHA `b1c1e9c4`, modified hai file .settings. M10 firmware SHA `2b96e0ea` CI PASS nhưng chưa thử board. Chi tiết 9 bước + SHA + quy trình chat mới: `docs/milestones/m10/M10_ETHERNET_PLAN_2026_11_13.md` mục 17. **Ưu tiên đoạn này so với những mốc lịch sử phía dưới.**

**M10 GIAO CODE PHIÊN BẢN — 13/11/2026.** Người vận hành nhắc phải gửi ZIP source code STM32CubeIDE và firmware HEX/BIN trực tiếp trong chat khi bàn giao thử, không chỉ link GitHub. Workflow được bổ sung `git archive HEAD`, gói source ZIP theo exact SHA, kiểm tra tính toàn vẹn và tải cùng binary artifact. Sau CI PASS trợ lý cần trích và gửi file thật; không coi đây là hardware PASS. M9 giữ nguyên.

**M10 CI and artifact labeling — 13/11/2026.** CI run 43313758582 tại firmware SHA \`752569d6759fb29e33d09c1d762f463f83a522d3\` PASS 3 job, vẫn chưa flashed. Đã chuẩn hóa build output M10 thành \`control_motor_M10_ethernet.{elf,hex,bin,map}\` trong script CI và artifact upload; chờ CI exact SHA của commit đổi tên. Không sử dụng binary có tên M9 cho bản firmware mới; M9 branch không thay đổi.\n\n**13/11/2026 — M10 PHY MDIO FIX.** Candidate M10 source SHA \`a6951d45...\` CI run43313309315 đã PASS host C/ARM/PowerShell, nhưng rà HAL cho thấy \`HAL_ETH_Init\` không tự gọi \`HAL_ETH_SetMDIOClockRange\`; đã bổ sung set MDIO clock trước polling PHY. Kiểm CI của commit sửa mới trước khi đưa cho người vận hành. Artifact đổi nhãn M10-ethernet-SHA; script PS UDP được đưa vào Windows syntax check. M9 không đổi; MCU chưa flashed, mạng Windows chưa ping/UDP PASS.\n\n**M10 SOURCE IMPLEMENTATION CANDIDATE — 13/11/2026:** Trên nhánh M10, triển khai giao thức thử nghiệm **raw ARP/ICMP/UDP** (chưa cần LwIP). IP tĩnh STM32 \`192.168.10.20/24\` và Windows \`192.168.10.10/24\`, UDP echo cổng 5005; driver HAL ETH polling + RX/TX DMA trong SRAM2 16 KiB noncacheable MPU, MDIO timeout 2ms. Bổ sung native C HOST tests và PowerShell 5.1 echo script. Mọi kết luận HOST/ARM chỉ đưa ra sau CI exact SHA. **Không flash hoặc chứng nhận hardware PASS**, M9 giữ nguyên, không có motor-over-Ethernet. Đọc \`docs/milestones/m10/M10_ETHERNET_PLAN_2026_11_13.md\` mục 13.

**CẬP NHẬT 13/11/2026 — WINDOWS /24 VERIFIED, M10 HOST READY.** Người vận hành gửi `Get-NetIPAddress`: `Ethernet 2` = `192.168.10.10`, `PrefixLength=24`, `AddressState=Preferred`. Gateway trống, link 100 Mbps được báo trước đó. Chốt cặp IP thử: PC `192.168.10.10/24` **không đổi**, STM32 M10 `192.168.10.20/24` **chưa triển khai**, gateway không cần. S01 Windows host config confirmed (USER-REPORTED), ICMP/UDP/STM32 firmware chưa PASS. Source audit: M9-derived `main.c` có HAL_ETH_Init nhưng chưa thấy HAL_ETH_Start/ReadData/IP handler; linker FLASH hiện không có mapping tường minh các ETH descriptor sections. Trước khi code/flash cần DMA-address/MPU/cache audit + LwIP/ICMP/UDP echo M10, exact-SHA ARM build, tách bench motor và giữ rollback M9. Không hỏi người dùng thêm để xác nhận /24 đã có.

**CẬP NHẬT 13/11/2026 — WINDOWS ETHERNET 2 IPv4 `192.168.10.10`.** Người vận hành chạy `Get-NetIPConfiguration`: Ethernet 2 có `192.168.10.10`, default gateway trống. Đây là quan sát cấu hình Windows, không phải ping/UDP. Giữ nguyên IP laptop thay vì dùng dải 192.168.50.x ví dụ trước đó; IP STM32 `192.168.10.20` chỉ là ứng viên, chưa cài. Bước tiếp theo đọc PrefixLength bằng `Get-NetIPAddress -InterfaceAlias "Ethernet 2" -AddressFamily IPv4 | Format-Table IPAddress,PrefixLength,AddressState -AutoSize` để xác nhận subnet, sau đó mới đề xuất cấu hình firmware mạng trên nhánh M10 và kiểm tra trùng địa chỉ. Không thay Wi-Fi/M9/flash.


**CẬP NHẬT 13/11/2026 — M10-S01.1 WINDOWS LINK 100 Mbps (USER-REPORTED).** Người vận hành cung cấp kết quả PowerShell: `Get-NetAdapter -Physical` hiển thị **Ethernet 2 / Intel I219-LM / Up / 100 Mbps**; Wi-Fi Up. Với kế hoạch kết nối RJ45 onboard NUCLEO-F767ZI, ghi nhận link vật lý tại NIC laptop. Chưa có kiểm tra MDIO PHY trên MCU, IP, ARP, ping, UDP echo hoặc flash M10; chưa nghiệm thu S01. Bước quan sát tiếp theo duy nhất: đọc IPv4 hiện tại của `Ethernet 2` bằng `Get-NetIPConfiguration` trước khi thay IP. Không tự thay Wi-Fi. M9 bất biến.

**BỔ SUNG 13/11/2026 — USER CONFIRMED RJ45 TÍCH HỢP.** Người vận hành cho biết dùng cổng RJ45 ngay trên NUCLEO-F767ZI. Đây là **xác nhận phương án phần cứng**, chưa phải kết quả link hoặc truyền dữ liệu. ST UM1974 xác định cổng CN14, PHY U9 LAN8742A, RMII và JP6/JP7 ON để chạy Ethernet. Kế hoạch S01 ưu tiên thử đường dây và trạng thái NIC Windows bằng kiểm tra chỉ đọc; chưa tự chỉnh IP hoặc flash, chưa có ICMP/UDP. M9 không đổi.

# M10 CONTEXT HANDOFF — Ethernet Windows → Ubuntu

Ngày bắt đầu 13/11/2026, giờ Việt Nam. Đọc cùng `CONTEXT_HANDOFF.md` và `docs/milestones/m10/M10_ETHERNET_PLAN_2026_11_13.md` tại **cùng HEAD nhánh M10**. Không biến các mốc SHA lịch sử thành HEAD cố định.

## 0. Thông tin hồ sơ và phạm vi
Tạo M10 riêng cho giao tiếp Ethernet laptop–STM32F767ZI. Dự án kế thừa toàn bộ M6–M9 nhưng không mở lại hoặc sửa thuật toán M9. Hồ sơ toàn bộ 17 mục và lịch sử M9 được giữ tại `CONTEXT_HANDOFF.md`.

## 1. Đọc mục này để tiếp tục ngay
Repo `Spring-Mustache/control_motor`. Nhánh **`feature/m10-ethernet-windows-ubuntu`** được tạo từ `7fd8ab82552efb59de12d12e6960eaeda8149d16` (HEAD M9 xác minh ngày 13/11). Firmware M9 Profile4 nguồn `b1c1e9c4d8f7d191b21123a328ee1dea550595da`, đã có CI ARM/HOST PASS và quan sát giữ góc định tính ngày 11/11. M10-S00 đã có tài liệu thiết kế; chưa có chương trình Ethernet ứng dụng, build/flash/test M10.
**Mục tiêu:** thử Ethernet trên Windows trước, sau đó Ubuntu bằng cùng giao thức. Giữ M9 nhánh và mã nguồn không thay đổi.

## 2. Bối cảnh, mục tiêu, phạm vi
STM32F767ZI dùng 4 motor truyền động, 2 motor lái, AS5600 và cầu H; dự án sử dụng PS2/VC-02, NC/STOP. M10 thêm đường truyền Ethernet laptop↔STM32. Ban đầu ưu tiên Ethernet-only và dữ liệu echo, không điều khiển motor qua mạng.

## 3. Yêu cầu người dùng và quy tắc làm việc
Người dùng yêu cầu chính thức tách M10 để không ảnh hưởng M9; Windows là giai đoạn đầu, Ubuntu là giai đoạn sau. Không thay đổi PWM/limit/cảm biến, không flash hoặc thao tác cơ cấu khi chưa có điều kiện an toàn phù hợp. Cập nhật docs, phân biệt SOURCE/HOST/ARM/FLASHED/USER/HARDWARE.

## 4. Roadmap
M10-S00 audit phần cứng/IOC/HAL/linker/cache và an toàn; M10-S01 Windows link/IP/ping/UDP echo; M10-S02 Ubuntu chạy cùng protocol; M10-S03 regression, tài liệu, rollback, tích hợp chỉ khi được yêu cầu. Không tự khởi động SELECT/động học hoặc thay sửa M9.

## 5. Kết quả đã thực hiện
Đã tạo nhánh mới từ SHA M9; `control_motor.ioc` có ETH RMII, địa chỉ PHY 0, LAN8742A, chân PA1/PA2/PC1/PA7/PC4/PC5/PG11/PG13/PB13. `main.c` có `MX_ETH_Init()` và `HAL_ETH_Init`, chưa tìm thấy middleware LwIP hay UDP/TCP endpoint trong source. **Không suy từ cấu hình này rằng liên kết mạng đã chạy.**

## 6. Điểm dừng chính xác
M10 ở bước lập hồ sơ M10-S00, trước bất kỳ sửa firmware Ethernet, build/flash hoặc thử gói tin. M9 nguyên vẹn. Lúc cập nhật lần tiếp theo phải kiểm tra HEAD thật trên GitHub và GitHub Actions tại SHA ấy.

## 7. Tài nguyên
`docs/milestones/m10/M10_ETHERNET_PLAN_2026_11_13.md`, `control_motor.ioc`, `Core/Src/main.c`, `Core/Src/stm32f7xx_hal_msp.c`, linker scripts, UM1974, `docs/milestones/m09/M9_SESSION_HANDOFF_2026_11_11.md`, `CONTEXT_HANDOFF.md`, `docs/PROJECT_MILESTONES.md`. Main có `docs/PROJECT_CURRENT.md` là nguồn chỉ định nhánh hiện hành.

## 8. Quyết định đã chốt
Chọn branch M10 chuyên biệt từ M9 HEAD; không chuyển sang `main` và không tạo nhánh từ firmware M7/M8. Windows trước Ubuntu. Dự kiến IP tĩnh + ICMP/UDP echo trước ứng dụng phức tạp. Chưa chốt TCP/telemetry/điều khiển từ xa.

## 9. Vấn đề và bài học
Lịch sử M9 có lệnh điều khiển và giới hạn an toàn đã được thử; lỗi lịch sử không đồng nghĩa tồn tại ở baseline. ETH HAL init không phải IP/UDP stack. Git branch cách ly mã, nhưng nạp M10 sẽ thay ảnh firmware đang chạy trên MCU chung.

## 10. Rủi ro/giả định
Chưa xác minh board thực tế có jack RJ45/PHY/clock phù hợp, dây nối, nguồn, IP laptop, linker DMA và D-cache coherency. Cần kiểm tra MAC, PHY link, IRQ và cách ly motor trước test. Các IP thí dụ là giá trị thiết kế, không phải thiết lập thực tế. Không publish log hay thông số mạng riêng tư.

## 11. Kế hoạch tiếp tục
Rà phần cứng hiện có, HAL ETH init và mapping DMA/linker; thiết kế gói M10 chỉ trao đổi dữ liệu không ra lệnh motor; đưa lên nhánh M10 kèm kiểm tra HOST/ARM. Khi có firmware và điều kiện bench phù hợp, thử link rồi ICMP/UDP trên Windows. Chỉ sau khi Windows PASS chuyển sang Ubuntu mà không đổi giao thức.

## 12. Câu hỏi còn mở
Loại board/jack RJ45 đang dùng và cổng Ethernet laptop sẽ ảnh hưởng cách nối; chỉ hỏi khi sắp thực hiện kết nối thật. Đặc tả TCP/UDP sản phẩm và hệ thống điều khiển mạng chưa được người dùng giao, tạm dùng UDP echo làm mục tiêu bring-up.

## 13. Dòng thời gian
11/11/2026: M9 Profile4 có xác nhận định tính trên xe. 13/11/2026: xác minh HEAD M9 `7fd8ab8...`, tạo nhánh M10, lập kế hoạch Ethernet Windows→Ubuntu. Mốc tạo nhánh không chứng minh tác vụ Ethernet đã hoạt động.

## 14. Phụ lục nguyên tắc
IP thí dụ mạng thử riêng: Windows `192.168.50.1/24`, STM32 `192.168.50.2/24`; cần tránh xung đột trước cấu hình. Bài đo tối thiểu gồm Ethernet link, ARP, ICMP, UDP echo payload/sequence, kiểm tra mất kết nối và số lỗi. Không gán PORT hay mật khẩu nếu ứng dụng thực tế chưa quyết định.

## 15. Chỉ dẫn cho chat tiếp theo
Đọc `docs/PROJECT_CURRENT.md` trên main; xác minh HEAD đúng M10; đọc đủ 17 mục tích lũy và kế hoạch M10 tại chính SHA; kiểm tra CI. Không mặc định tài liệu M9 cũ là chỉ thị hiện hành. Không đưa firmware M10 vào M9/main nếu chưa có yêu cầu.

## 16. Đánh giá chất lượng và giới hạn chứng cứ
Đã có bằng chứng Git branch và lập tài liệu; chưa có đo link, ping, UDP, build firmware mới hoặc flash. Bảo toàn kết quả M9 và hồ sơ 386 dòng; báo cáo mọi trạng thái chính xác, không đồng nhất CI với test trên board.

END OF M10 HANDOFF
