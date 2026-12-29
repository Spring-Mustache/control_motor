# Sổ Tiến hóa Phiên bản & Phản hồi Thực nghiệm M12 (DEV_LOG.md)

## 0. Đúc kết Lũy kế & Các Hướng Đã Loại Bỏ (Cấm Lặp Lại)

- Không sử dụng TIM Encoder Mode A/B cho Koyo absolute parallel; xác minh đúng mã và Gray/logic thật trước khi giải mã. Không coi dự đoán Excess-152, active-low hoặc màu dây là đã đo.
- CAN R01 đã bỏ theo quyết định người vận hành để giảm linh kiện PCB; không nối trực tiếp CAN logic thành CANH/L. USART1 PA9 TX là đường telemetry một chiều duy nhất; không trộn log debug vào luồng dữ liệu. PB8/PB9 giải phóng, PA10 còn gán RX trong IOC nhưng UART receiver tắt; không nối PA10. PA11/PA12 có lịch sử sự cố USB USER-REPORTED, không dùng.
- Không dùng mapping RIGHT cũ liên tục PB5..PB14: R_G3 đã chuyển PA8, R_G4 PB15. Không dùng phép dịch đơn giản cũ.
- UART DMA Normal cần cả DMA1_Channel4_IRQHandler và USART1_IRQHandler để hoàn tất HAL TX; không ghi đè buffer đang truyền, không chờ trong vòng đọc encoder. F103 không RX và không nhận lệnh. F767 cần nhận không blocking, CRC/sequence/timeout và kiểm lỗi; không dùng log chung UART.
- Không để PB1/PB6 là EXTI trong cấu hình đọc polling; không coi pin màu xanh là đã kiểm mode. Không thay đổi cấu hình source F767ZI/AS5600/STOP/H1 trong S00.
- Không flash firmware chưa CI exact-SHA/kiểm SHA-256; không nối tải động cơ ở test node; không coi gói UART có CRC đúng là đủ mới nếu thiếu sequence/age.
- Thư mục dự án duy nhất là control_motor, F103 là project con. Không nạp bản generated EWARM chưa build; không commit ZIP, binary, backup hay thư viện không cần thiết.

---

## [M12-R01] Commit `17cfabf064cb0358cd69fb565efa0848e6d005e1` — Khởi tạo hồ sơ M12 và lưu nguyên bản IOC F103 đã audit

- **Cải tiến từ:** nền hệ thống M11 `f9cde4985d0a7eec10eed8f5225eca9c75605f57` và project CubeMX do người vận hành gửi ngày 28/12/2026 (chưa có Git SHA F103).
- **Vì sao phải cải tiến:** cần node phụ để đọc 20 GPIO từ 2 Koyo và CAN đến MCU chính, nhưng không thay đổi nền điều khiển đã nghiệm thu.
- **Commit này làm gì / thay đổi gì:**
  - Tạo hồ sơ chuẩn M12 (README, DEV_LOG, reports); nhập nguyên bản IOC theo SHA256 trong audit. Chỉ snapshot IOC, không nhập 899 file thư viện generated / EWARM hoặc ZIP.
  - Ghi cấu hình đã xác minh: SYSCLK 72 MHz/APB1 36 MHz; CAN PB8/PB9 1 Mbps (2/15/2/SJW1), ABOM & retransmission ENABLE trong generated source, NVIC TX 2/RX0 1/SCE 1, USART1 PA9/PA10 115200 8N1.
  - Phát hiện PB1 (L_G9), PB6 (R_G1) đang GPIO_EXTI rising, các chân còn lại input No Pull; toolchain EWARM V8.32 và code generator chưa đúng phương án. Giữ nguyên snapshot để truy xuất, không âm thầm sửa IOC.
  - Cập nhật bản đồ milestone, handoff và tiến độ; bảo toàn firmware F767ZI/ESP32, các DEV_LOG cũ và mọi hợp đồng.
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `SUPERSEDED_BEFORE_FLASH` | Cấp bằng chứng: L0 một phần. Không có flash/bench được báo cáo; R01 bị thay bởi R02 UART trước khi thử mạch, do yêu cầu đơn giản PCB và bỏ transceiver. Bản sửa ZIP trung gian sửa PB1/PB6 và EWARM không tách revision theo yêu cầu người vận hành.
  - ✅ **Được gì (Đạt):** người vận hành hoàn tất GUI GPIO/clock/CAN/NVIC, gửi ZIP chứa source sinh mã và IOC; đối chiếu thực tế file xác nhận timing, pin remap, USART1, ngắt. Chưa phải thử mạch.
  - ❌ **Không được gì (Hạn chế còn lại):** PB1/PB6 EXTI; EWARM thay STM32CubeIDE; chưa pin package option; chưa có ứng dụng đọc encoder/CAN Start/filter/notification/frame, chưa target build/CI, flash, cấp nguồn, góc thật hay CAN link.
  - 📊 **Bằng chứng:** ZIP SHA256 `ad80f1dc41715415f7a2cd37d9bfbc2b8962a9c3b055a89f6eada86338c4af3a`; IOC SHA256 `ec6b8533b94e7e6c2a0af3f5988396133fc2bb90e0a79fd29450eab0b321ed56`; Git blob `ea7e8f0dbc8afd26cb997aa28058f4b457dc626f`.
  - 💡 **Nhận định & Hướng xử lý tiếp:** R01 là lịch sử, không dùng IOC CAN để vẽ PCB hiện hành. Không gán USER_TESTED/L2 chỉ vì có screenshot.

---

## [M12-R02] Commit `HEAD` — Thay CAN bằng UART TX Only 460800 và chốt cấu hình F103

- **Cải tiến từ:** M12-R01 (`17cfabf064cb0358cd69fb565efa0848e6d005e1`); bản ZIP sửa GPIO/toolchain trung gian không tách R theo yêu cầu người vận hành.
- **Vì sao phải cải tiến:** Người vận hành chốt bỏ CAN transceiver/termination, chỉ cần F103 tự đọc 2 encoder rồi phát một chiều, PCB gọn hơn. Không cần nhận dữ liệu hay lệnh.
- **Commit này làm gì / thay đổi gì:**
  - Thay IOC F103 nguyên bản bằng ZIP UART mới nhất, đối chiếu Git blob từng byte. 20 GPIO Input/No Pull, PB1/PB6 đã sửa; STM32CubeIDE, SYSCLK 72 MHz; CAN bỏ hoàn toàn, PB8/PB9 giải phóng; USART1 PA9 TX, 460800 8N1, MODE_TX. PA10 vẫn gán RX trong IOC nhưng receiver tắt, không nối PCB.
  - DMA1 Channel 4 TX Normal High, Memory Increment, byte/byte; DMA và USART1 global IRQ priority 2/0; generated main.c khởi tạo GPIO → DMA → USART1. Cả HAL_DMA_IRQHandler và HAL_UART_IRQHandler có trong generated source. Chỉ nhập IOC vào Git; audit Core/Drivers ngoài Git, chưa có ứng dụng đọc/gửi hoặc build F103.
  - Đổi lộ trình M12-S03/S04 sang UART, giữ quyền điều khiển/safety F767 và AS5600/M11 H1. UART7 PE7 RX chỉ đề xuất, chưa triển khai; đồng bộ pin map toàn cục trên main. Không sửa F767/ESP32 source.
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `PENDING_USER_TEST` | Cấp bằng chứng: L0 một phần / audit tĩnh; **chưa có L1 hoặc L2 F103**.
  - ✅ **Được gì (Đạt):** người vận hành chọn TX Only, Generate Code và gửi ZIP mới; CRC archive sạch; IOC, main.c, MSP, IRQ, pin labels xác nhận cấu hình nêu trên.
  - ❌ **Không được gì (Hạn chế):** chưa có build F103/flash, encoder thật, góc, UART link, parser/CRC/seq/timeout. F767 chưa cấu hình UART7; chưa kiểm schematic, nguồn, mức logic/cáp và connector. FW package vẫn LastFirmware=true, CoupleFile=false (init trong main.c), DeletePrevious=true; không tự chỉnh các lựa chọn này. Chưa import generated project/Drivers đầy đủ.
  - 📊 **Bằng chứng:** ZIP SHA256 `43ef03a43ce08928f461e7ffd9bd6e048d66ae269d50c1c1d089a4215042d736`; IOC SHA256 `3953774eb8b2ddaff9d7fdd50e0ff5f6a193a604b6c9fc0335eca92736dd8613`; blob `4b7cf2a505e3e6629513a92738320b0a982c5627`; [audit](reports/M12_S00_UART_AUDIT_2026_12_29.md).
  - 💡 **Nhận định & Hướng xử lý tiếp:** F103 pin map đủ để vẽ schematic; xác minh điện và UART RX F767 trước khóa PCB. Tiếp theo cấu hình F767 UART7 nếu được duyệt, bảo toàn I2C timing và H1; thiết lập target build F103 độc lập, đọc/giải mã Koyo và test bo rời. Khi R03 mở, điền SHA R02 và khép R02 theo bằng chứng thực tế; không flash khi chưa đủ điều kiện.
