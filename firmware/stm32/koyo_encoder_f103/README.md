# koyo_encoder_f103 — STM32F103 sensor node

M12 project con, độc lập với root STM32F767ZI và firmware ESP32. [Hồ sơ M12](../../../docs/milestones/m12/README.md), [audit](../../../docs/milestones/m12/reports/M12_S00_IMPORT_AUDIT_2026_12_29.md), [pin map toàn cục trên main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md).

`koyo_encoder_f103.ioc` là snapshot nguyên bản từ ZIP 28/12/2026, SHA256 ec6b8533b94e7e6c2a0af3f5988396133fc2bb90e0a79fd29450eab0b321ed56. **Không phải project đã build hoặc sẵn sàng nạp.** Chưa nhập generated Core/Drivers/EWARM; các thư viện và project IAR sinh mã không cần commit ở R01. Bước kế tiếp sửa IOC trong chính thư mục này, sinh project STM32CubeIDE khi người vận hành yêu cầu, kiểm tra git diff, bổ sung source/CI target riêng trong R02. Không Generate Code trên IOC gốc F767ZI. Local build/Debug/Release của project con cần được ignore khi bổ sung project; không commit binary/log/backup.

Giữ nguyên R01 để truy xuất; không dùng code dịch bit RIGHT cũ. Không cấp nguồn encoder hoặc flash dựa trên cấu hình chưa nghiệm thu. 
