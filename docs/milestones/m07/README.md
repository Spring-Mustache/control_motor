# M7 — Phản hồi vị trí và giới hạn đánh lái

M7 xây các bước đọc công tắc hành trình, theo dõi góc AS5600 và điều khiển tay hoặc về vị trí bằng PS2. Nhiều bản chẩn đoán được giữ trên các nhánh riêng. [Lịch sử M7 trong roadmap](../../PROJECT_MILESTONES.md) · [Phần cứng chung](../../HARDWARE_CURRENT.md)

| Hạng mục | Điều đã biết | Hồ sơ |
|---|---|---|
| S01 | Người vận hành thử tay và xác nhận cả bốn đầu vào công tắc ổn định. Phép thử cắt PWM lúc motor chạy thuộc bước sau. | [Commit xác nhận 168cd4c7](https://github.com/Spring-Mustache/control_motor/commit/168cd4c7d2129603d94d39e716d0f67282876cb1) |
| S02–S10 | Nhật ký ghi chiều motor, giới hạn, các mốc AS5600, R1/R2 và thử hiệu chuẩn SELECT. Các dòng đánh dấu SOURCE mô tả những gì đã đưa vào mã tại thời điểm đó. | [Roadmap tích lũy tại bản trước cải tổ](https://github.com/Spring-Mustache/control_motor/blob/19dbe564329e8a8badb18cf46c9ea07c3751624f/docs/PROJECT_MILESTONES.md) |
| S11–S16 | Các báo cáo tách sự cố RIGHT, chẩn đoán không cấp lực, phục hồi điều khiển và số đo sau khi lắp lại AS5600. Tình trạng xác minh ghi theo lần thử. | [Báo cáo lắp lại AS5600](https://github.com/Spring-Mustache/control_motor/blob/e2c26b623531b3b79953a04c0b4675f177116ee2/docs/M7_S16_AS5600_REASSEMBLY_2026-10-26.md) |

Khi quay lại một lỗi M7, tìm đúng nhánh hoặc commit của phép thử trong roadmap, rồi đọc cấu hình IOC và quyết định tương ứng. Dự án hiện vẫn ghi SELECT là tạm hoãn. [Trạng thái toàn dự án](../../PROJECT_CURRENT.md)
