# M9 — Giữ góc đánh lái chủ động

M9 đóng băng ở nhánh `feature/m9-steering-active-position-hold` tại [7fd8ab82](https://github.com/Spring-Mustache/control_motor/commit/7fd8ab82552efb59de12d12e6960eaeda8149d16). Firmware Profile 4 nằm ở [b1c1e9c4](https://github.com/Spring-Mustache/control_motor/commit/b1c1e9c4d8f7d191b21123a328ee1dea550595da). Commit sau đó ghi kết quả người vận hành báo ngày 11/11/2026. [Hồ sơ bàn giao 17 mục](https://github.com/Spring-Mustache/control_motor/blob/7fd8ab82552efb59de12d12e6960eaeda8149d16/docs/M9_SESSION_HANDOFF_2026_11_11.md)

## Đã chốt gì và làm tới đâu

Người dùng yêu cầu giữ góc liên tục cả hai trục sau khi lệnh vị trí hoàn tất. Khi bị ghì, cơ cấu cần chống ngoại lực. Khi thả, bánh cần ổn định gần góc đặt. Profile 3 dùng hồi vị có nghỉ. Sau khi đối chiếu lại mục tiêu và quan sát dao động, hai bên chốt Profile 4 dùng PI vị trí và phản hồi D vận tốc, giữ phần tích phân bù tải tại đích. Hai bản sửa Voice Rotate được xác nhận riêng rồi tích hợp lại vào nền M9. [Lịch sử quyết định](https://github.com/Spring-Mustache/control_motor/blob/7fd8ab82552efb59de12d12e6960eaeda8149d16/docs/M9_SESSION_HANDOFF_2026_11_11.md#L115-L139) · [Hồ sơ thuật toán](https://github.com/Spring-Mustache/control_motor/blob/7fd8ab82552efb59de12d12e6960eaeda8149d16/docs/M9_CONTINUOUS_HOLD_CORRECTION_2026_11_10.md)

| Giai đoạn | Kết quả có trong hồ sơ |
|---|---|
| H0, H1 | Ghi độ trôi góc và đánh giá thuật toán PD ở chế độ shadow. |
| H2-A, H2-B0 | Thêm điều kiện bảo vệ và thử cửa sổ CENTER tĩnh. Đầu ra giữ góc bằng 0 trong phép thử được ghi nhận. |
| H2-B1, Profile 4 | Hai trục có bộ điều khiển riêng. Hồ sơ ghi 41 lệnh hồi quy, 36 mô hình tải và 216 tình huống quá độ đạt trên host. |
| Rotate và vận hành tổng thể | Hai bản sửa Rotate đã tích hợp. Động học phối hợp toàn xe và nghiệm thu dưới tải còn mở. SELECT tạm hoãn. |

CI xác nhận biên dịch và liên kết ARM tại [SHA firmware](https://github.com/Spring-Mustache/control_motor/actions/runs/42759998485) và [SHA bàn giao](https://github.com/Spring-Mustache/control_motor/actions/runs/42980764616). Ngày 11/11, người vận hành báo bánh chống lại tác động và hết dò qua lại nhiều lần trong lần thử đó. Hồ sơ ghi đây là **USER-REPORTED**. Chưa có log SHA trên MCU, số đo lực, sai số, thời gian ổn định, dòng, nhiệt hoặc kết quả riêng cho từng trục và tải. [Bảng bằng chứng](https://github.com/Spring-Mustache/control_motor/blob/7fd8ab82552efb59de12d12e6960eaeda8149d16/docs/M9_SESSION_HANDOFF_2026_11_11.md#L68-L87)

## Lỗi và cách khắc phục

| Hiện tượng | Đã thử và quyết định | Bằng chứng |
|---|---|---|
| Lệch 33 RAW làm mất mục tiêu HOLD | Bỏ ngưỡng hủy 32 RAW khi trục còn trong hành trình hợp lệ. Log sau đó cho thấy mục tiêu được giữ. Cơ cấu vẫn còn lệch ở lần thử đó. | [Bản phát hiện qua log với af6a43d](https://github.com/Spring-Mustache/control_motor/commit/af6a43d) · [Bản sửa 32520fe](https://github.com/Spring-Mustache/control_motor/commit/32520fe) |
| Có lệnh giữ nhưng bánh chưa hồi vị | Các thử nghiệm PWM nền và xung trợ lực chưa đủ kéo cơ cấu về. Có quan sát đèn và tiếng rít, chưa xác định được nguyên nhân điện/cơ duy nhất. Profile 4 chuyển sang giữ lực theo phản hồi liên tục. | [Bản thử b89b4d5](https://github.com/Spring-Mustache/control_motor/commit/b89b4d5c45c6173f5d726b9b1d9f7f755af05fe1) · [Ghi nhận thử](https://github.com/Spring-Mustache/control_motor/blob/7fd8ab82552efb59de12d12e6960eaeda8149d16/docs/M9_SESSION_HANDOFF_2026_11_11.md#L134-L136) |
| Thả ngoại lực thì bánh tìm góc lâu | Profile 3 có phản lực nhưng còn hunting theo báo cáo. Profile 4 sửa ước lượng vận tốc và giảm tích phân dư khi hồi vị. Cùng bộ mô hình, ca vượt tiêu chí quá độ giảm từ 166/216 xuống 0/216. | [Profile 3](https://github.com/Spring-Mustache/control_motor/commit/c9fd47fd414ffae3812d3a77e1480ae649448bcc) · [Bản sửa và thử quá độ](https://github.com/Spring-Mustache/control_motor/blob/7fd8ab82552efb59de12d12e6960eaeda8149d16/docs/M9_RELEASE_SETTLING_2026_11_10.md#L13-L37) |
| Voice Rotate dừng trước thời lượng | Sửa thời điểm bắt đầu tính thời gian spin và điều kiện R2 khi bánh quay thụ động. Người vận hành báo hai lượt RIGHT 5 giây và LEFT 10 giây thành công trong phạm vi thử. | [Sửa spin](https://github.com/Spring-Mustache/control_motor/commit/d489402938f3eded60f54a928f390ef58430bf72) · [Sửa R2](https://github.com/Spring-Mustache/control_motor/commit/b382354ec1592589843f4b579643e5b1abbbecf0) · [Phạm vi log](https://github.com/Spring-Mustache/control_motor/blob/7fd8ab82552efb59de12d12e6960eaeda8149d16/docs/M9_SESSION_HANDOFF_2026_11_11.md#L138) |

## Khi quay lại M9

Bắt đầu từ đúng vấn đề người dùng muốn làm. Dùng Profile 4 và các bản ghi trên để nhận ra phương án đã thử. Khi cần đối chiếu phần cứng, đọc [hồ sơ phần cứng chung](../../HARDWARE_CURRENT.md) và [IOC của phiên bản M9](https://github.com/Spring-Mustache/control_motor/blob/b1c1e9c4d8f7d191b21123a328ee1dea550595da/control_motor.ioc). Nếu nhiệm vụ là nghiệm thu bổ sung, điểm dừng là các số đo còn thiếu nêu trên. Trạng thái toàn dự án và nhánh đang phát triển nằm ở [PROJECT_CURRENT.md](../../PROJECT_CURRENT.md).
