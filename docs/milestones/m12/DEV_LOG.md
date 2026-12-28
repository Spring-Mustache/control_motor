# Sổ Tiến hóa Phiên bản & Phản hồi Thực nghiệm M12 (DEV_LOG.md)

## 0. Đúc kết Lũy kế & Các Hướng Đã Loại Bỏ (Cấm Lặp Lại)

- Không sử dụng TIM Encoder Mode A/B cho Koyo absolute parallel; xác minh đúng mã và Gray/logic thật trước khi giải mã. Không coi dự đoán Excess-152, active-low hoặc màu dây là đã đo.
- CAN đã chọn PB8 RX / PB9 TX (remap) vì PA11/PA12 có lịch sử sự cố USB USER-REPORTED; không dùng trực tiếp CANH/L vào chân logic. Giữ USART1 debug.
- Không dùng mapping RIGHT cũ liên tục PB5..PB14: R_G3 đã chuyển PA8, R_G4 PB15. Không dùng phép dịch đơn giản cũ.
- CubeMX kiểm tra timing tức thời; khi đổi lại, đặt prescaler tạm 16 rồi BS1=15, BS2=2, cuối cùng prescaler=2. Không nhầm clock APB1 timer 72 MHz với CAN APB1 36 MHz.
- Không để PB1/PB6 là EXTI trong cấu hình đọc polling; không coi pin màu xanh là đã kiểm mode. Không thay đổi cấu hình source F767ZI/AS5600/STOP/H1 trong S00.
- Không flash firmware chưa CI exact-SHA/kiểm SHA-256; không nối tải động cơ ở test node; dữ liệu gửi lại do auto retransmission có thể cũ.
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
  - Trạng thái: `PENDING_USER_TEST` | Cấp bằng chứng: L0 một phần (audit tĩnh IOC và generated source ngoài Git, chưa có target build; **không phải bản sẵn sàng flash**).
  - ✅ **Được gì (Đạt):** người vận hành hoàn tất GUI GPIO/clock/CAN/NVIC, gửi ZIP chứa source sinh mã và IOC; đối chiếu thực tế file xác nhận timing, pin remap, USART1, ngắt. Chưa phải thử mạch.
  - ❌ **Không được gì (Hạn chế còn lại):** PB1/PB6 EXTI; EWARM thay STM32CubeIDE; chưa pin package option; chưa có ứng dụng đọc encoder/CAN Start/filter/notification/frame, chưa target build/CI, flash, cấp nguồn, góc thật hay CAN link.
  - 📊 **Bằng chứng:** ZIP SHA256 `ad80f1dc41715415f7a2cd37d9bfbc2b8962a9c3b055a89f6eada86338c4af3a`; IOC SHA256 `ec6b8533b94e7e6c2a0af3f5988396133fc2bb90e0a79fd29450eab0b321ed56`; Git blob `ea7e8f0dbc8afd26cb997aa28058f4b457dc626f`.
  - 💡 **Nhận định & Hướng xử lý tiếp:** hoàn thành S00 trước, mở IOC đúng branch/path trong control_motor, sửa 2 GPIO và toolchain, chốt generated settings, kiểm diff. Khi tạo R02 phải đóng R01 là SUPERSEDED_BEFORE_FLASH nếu chưa nạp, điền exact SHA của R01. Không gán USER_TESTED/L2 chỉ vì có screenshot.
