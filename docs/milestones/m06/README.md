# M6 — Điều khiển tốc độ bánh và ghi dữ liệu

Mốc này xây nền điều khiển tốc độ cho bốn bánh. Tra phiên bản theo hạng mục, vì S01, S02 và S03 có nhánh riêng. [Phần cứng chung](../../HARDWARE_CURRENT.md) · [Roadmap và ghi nhận gốc](../../PROJECT_MILESTONES.md)

| Hạng mục | Kết quả đã ghi | Phiên bản tham chiếu |
|---|---|---|
| S01 | Baseline điều khiển tốc độ để đối chiếu các bước sau. | [Baseline 8721bde3](https://github.com/Spring-Mustache/control_motor/commit/8721bde3b8456572a096f7efa7b2fb7943460dd4) |
| S02 | S-curve 1 giây, PI + feedforward. Bài thử trên giá treo đạt tiêu chí sai số trung bình ±0,5 RPM ở 16/16 đoạn plateau. | [Hồ sơ nhánh S02](https://github.com/Spring-Mustache/control_motor/blob/fbaa452e37c30d4b2174b0091a50ef0eb1c72631/docs/PROJECT_MILESTONES.md) |
| S03 | Đã xác nhận đọc lại RAM log sau reset trong điều kiện SRAM còn nguồn. Bài thử CSV và chuỗi tiến, lùi trên giá treo được ghi trong roadmap. | [Hồ sơ nhánh S03](https://github.com/Spring-Mustache/control_motor/blob/6fdaf3631e7b755602c611e5a1998652e6c305b8/docs/PROJECT_MILESTONES.md) |

Điểm còn mở là tốc độ bánh khi xe chạy trên mặt đất có tải. Khi cần tái hiện phép đo, lấy firmware, cấu hình board và hồ sơ từ cùng mốc đã thử.
