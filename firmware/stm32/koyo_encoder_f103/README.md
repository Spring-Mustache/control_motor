# koyo_encoder_f103 — STM32F103 sensor node

M12 project con độc lập với F767ZI/ESP32. [README M12](../../../docs/milestones/m12/README.md), [audit UART R02](../../../docs/milestones/m12/reports/M12_S00_UART_AUDIT_2026_12_29.md), [pin map toàn cục main](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md).

IOC hiện hành là snapshot nguyên bản ZIP UART 29/12/2026, SHA256 3953774eb8b2ddaff9d7fdd50e0ff5f6a193a604b6c9fc0335eca92736dd8613. F103 TX Only USART1 PA9, 460800 8N1, DMA1 Ch4 Normal High, IRQ DMA/USART1 priority 2/0; CAN đã bỏ, PA10 không nối. 20 GPIO encoder Input No Pull. Lịch sử CAN tại `17cfabf064cb0358cd69fb565efa0848e6d005e1`, không dùng cho PCB hiện hành.

**Chưa phải project build/flash sẵn.** Generated project CubeIDE đã kiểm tra trong ZIP, chưa import full Core/Drivers/IDE. Khi cần sinh mã dùng đúng IOC project con, FW_F1 V1.8.7 (LastFirmware hiện true), không Generate Code root F767. Cần bổ sung target build riêng/identity và ứng dụng đọc Koyo, UART DMA. Không commit binary/log/backup. F767 UART7 PE7 RX mới là đề xuất, chưa thay source. Chưa nghiệm thu phần cứng.
