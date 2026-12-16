# HMI telemetry H1 v1 (V1.5.1 giữ nguyên wire format) — đề xuất giao thức thử một chiều

115200 8N1 TTL 3.3 V. Một frame ASCII, kết thúc LF (CRLF cũng được). CRC-16/CCITT-FALSE: init FFFF, poly 1021, no reflection, xorout 0000, 4 hex uppercase/lowercase. CRC tính trên toàn bộ byte ASCII trước `*`, không gồm `*` hoặc newline. Mỗi frame <=255 byte trước LF.

```
H1,seq,valid,rpmLU,rpmLD,rpmRU,rpmRD,pwmLU,pwmLD,pwmRU,pwmRD,encLU,encLD,encRU,encRD,angleL,angleR,targetL,targetR,rawL,rawR,mVmain,mVpc*CCCC\n
```

`seq` uint32 tăng mỗi frame; khi STM32 reset có thể quay về 0. HMI bỏ frame có cùng seq với frame trước nếu còn fresh, chấp nhận seq khác (không kiểm tra thứ tự hoặc chống replay). `valid` decimal bitmask 0..255: bit0 LU, 1 LD, 2 RU, 3 RD, 4 trục L + AS5600 L, 5 trục R + AS5600 R, 6 pin chính, 7 pin PC. Chỉ set bit khi toàn bộ nhóm dữ liệu đó hợp lệ; nhóm không hợp lệ điền 0 và clear bit. RPM có dấu -100000..100000, PWM CCR 0..65535, encoder signed int32; angle/target đơn vị 0.01 độ có dấu -36000..36000, raw AS5600 0..4095, điện áp mV 0..60000 (không phải thiết kế dải đo an toàn). Giá trị giới hạn chỉ kiểm tra cú pháp/gói tin, không khẳng định giới hạn cơ khí hay cho phép vận hành. Sender cần tự lấy dữ liệu coherent, không đọc ngẫu nhiên các biến đang thay đổi từ ISR. Tần suất thử 10 Hz, không chặn vòng motor. Nếu chưa có giá trị điều khiển tương ứng thì clear bit. Không gửi lệnh điều khiển, không ACK trong V1.5.1.

HMI nhận frame qua GPIO44 UART0. GPIO43 không cần kết nối. `USB TEST` qua USB CDC dùng cùng format nhưng bộ nhận riêng. Trạng thái stale sau >1000 ms không có frame hợp lệ; các giá trị động bị thay bằng `--`. Sau gói mới hợp lệ tự phục hồi. CRC lỗi, format lỗi hoặc trùng không refresh timeout. Không báo trạng thái STOP/NC/HOLD/fault chưa có dữ liệu; sẽ mở rộng giao thức khi tích hợp firmware thật.

Test vector:

```text
H1,1,255,85,86,-84,87,320,321,322,323,12340,12341,-12342,12343,1500,1510,1500,1500,2057,3226,24200,23100*625A
```

## Mã C tham chiếu cho STM32
`extras/stm32/hmi_tx.h/.c` sinh gói H1 từ một snapshot do caller cung cấp. Không gọi HAL, không thao tác ngoại vi, không điều khiển motor. Đã test host C sender -> C++ receiver. Chưa đưa vào repo STM32 hay firmware M10. Khi tích hợp, snapshot phải lấy từ dữ liệu thật và bit hợp lệ chính xác; dùng buffer có lifetime phù hợp với DMA, giới hạn 10 Hz trong task/background và chỉ gửi khi UART rảnh. Không gọi `HAL_UART_Transmit` blocking trong vòng điều khiển motor. Chưa xác nhận USART2/DMA resource trên IOC hiện tại.

V1.5.1 mặc định LIVE, chỉ chọn USB TEST chủ động. Các bit H1 chỉ xác nhận nhóm dữ liệu hợp lệ, chưa mô tả lỗi/cảnh báo/heartbeat riêng từng module. Không suy luận trạng thái lỗi motor từ timeout; `Chưa kết nối`, `Mất kết nối`, `Không hợp lệ`, `Chưa tích hợp` được phân biệt. Uptime ESP và thời gian online UART/Wi-Fi là thời gian tương đối, không truyền ngày giờ.
