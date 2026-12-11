# M8-S15 — Một đồng hồ thời gian, hai góc TARGET đánh lái độc lập

**Ngày 2026-10-31. Firmware branch:** `feature/m8-s15-dual-target-common-time`.

## Yêu cầu bất biến của milestone

LEFT và RIGHT có thể tới hai góc khác nhau (ví dụ LEFT=+35°, RIGHT=+30°), bắt đầu ở hai góc riêng, nhưng **đều phải bám một quỹ đạo thời gian chung và hoàn thành trong T**. Về sau bộ động học Ackermann sẽ tạo hai góc mục tiêu riêng theo thời gian; không ép hai góc bằng nhau, PWM bằng nhau, hoặc tốc độ góc bằng nhau. Nếu T không khả thi theo điều kiện motor/an toàn, cần báo chứ không vượt cap. Mốc thuật toán chưa chứng minh sẽ đạt T bằng vật lý.

## Nhánh và rollback

- Nhánh S15 được tạo từ chính HEAD S14.10 `0bdb4412a1b37c6397391eb5dd9802d921df32ff`; giữ đủ lịch sử PI/S149/S1410 và docs.
- Nhánh cũ `feature/m7-s15-ps2-controls-restoration-staged` theo yêu cầu người dùng phải quay về `bcf6c2a4e122de91ee8fdb864f5fe7cfd10cca5d`, parent của commit đầu tiên S14.7 `21e3f353d724a5d3f8544a942a8789c0c6775b09`.
- Việc di chuyển ref cũ cần force-with-lease sau khi S15 đã được bảo toàn, không xóa commits cũ khỏi nhánh S15.

## Những gì source mới thực sự triển khai

- `Core/Inc/steer_s15_common_time.h`: C thuần `M8S15_Init`, `M8S15_Step`; nhận `startL, goalL, startR, goalR, T` cdeg. (s(u)=3u^2-2u^3), (u\in[0,1]), **chung u(t)**, nhưng `thetaL = startL+(goalL-startL)*s`, `thetaR = startR+(goalR-startR)*s`. Mỗi trục có vận tốc mục tiêu và PWM feedback riêng.
- Auto T dựa trên biên vận tốc mô hình 6500 cdeg/s và 150ms dự phòng; T trong [1200,4200]ms. T yêu cầu ngắn hơn thời gian tối thiểu mô hình bị từ chối. Mô hình này CHƯA được hiệu chuẩn để đảm bảo cả hai motor thật đến đúng T. Đặt `steer_s15_common_time_ms=0` để auto T (khuyến nghị cho pilot).
- Bên motor nhanh có thể được giảm PWM để đồng bộ đồng hồ; bên chậm được tăng trong dư trần đã có: cap L450/R200 Level2, +12 CCR tăng mỗi vòng, **không có tăng thêm dưới 180RAW**, giữ nguyên giảm tốc owner trong 100RAW cuối và không hồi sinh PWM0. Bộ điều khiển S15 trực tiếp quyết định candidate; **KHÔNG SUM** S147 PI + S148 Hybrid + S149 early lead + S1410 shadow.
- `steer_s15_common_time_enable=0` lúc boot, latch chỉ cho **lệnh D-pad LEFT** Level2 vừa bấm sau neutral, khi tay lái đã được arm an toàn bằng quy trình cũ. Cơ chế per-axis `Steering_ManualAxisUpdate` vẫn có riêng sensor/direction/NC/SOFT/stall; S15 lấy các góc từ `Steering_AngleFromRaw`, tốc độ lọc theo timestamp riêng đã có; chạy **trước lớp atomic late-IRQ/CCR** không thay đổi. Bộ thống kê `M8S00_S15` ghi ref/err/candidate/applied và T thực.
- **Giới hạn triển khai hiện tại:** Bộ lập quỹ đạo C hỗ trợ các góc khác nhau và dấu khác nhau, nhưng **đường chủ động phần cứng mới chỉ dùng hai SOFT TARGET hiện có của D-pad LEFT**. Chưa đấu đầu vào góc bất kỳ do động học vào owner để dừng ở các góc trung gian; không được tuyên bố tính năng đó đã hardware-ready. R1/R2/Voice/RX, các mode còn lại KHÔNG thay đổi.
- Safety: steering motion permit/manual arm boot0, PS2 neutral, NC/EXTI, STOP, SOFT, stall, driver independent supply cutoff and test fixture all still required. Không cần PI OFF test: S15 mode chỉ test controller ON. Không được thay đổi giới hạn điện/cơ theo suy đoán.
- Telemetry: `M8S00_S15` chỉ dump sau disarm, dùng `M8S05/M8S06/M8S11` để so sánh từng trục đến SOFT, matched angle phase, timing and faults. HOST unit test `tests/host/test_m8_s15_common_time.c` validates 35°/30° with same clock, opposite signs, reject unrealistic T, no positive terminal boost, cap, dead owner; `tools/verify/verify_m8_s15_common_time.py` and CI workflow enforce integration. CI PASS ≠ CubeIDE clean target build, flash, motor gate/current/coast/NC clearance or physical common-arrival PASS.

## Kết quả pilot ON 19:34–19:35 ngày 2026-10-31

- **Phiên bản nguồn:** HEAD GitHub nhánh S15 khi nhận log là `cee4d8bce562d6c77c36dbe0991caab28b4d8d2b`; Actions run `41200962485` PASS cùng SHA, gồm contract 386 dòng và S15 GCC/static tests. Chưa có CubeIDE Clean Build log hoặc ELF/Flash SHA; UART cho thấy firmware có tính năng S15 đã chạy trên MCU nhưng không chứng minh chính commit này đã nạp.
- **File riêng tư, không đưa raw lên GitHub:** `logs/M8S11_six_motor_20261031_193425.csv` và `.meta.txt`, `logs/M8_S00_20261031_193556.txt` trên máy người dùng. CSV 1071×60, board ms 192384–250923 (58,539 s); metadata `complete=True`, captured_rows/rows=1071, missed/busy/tx_errors/invalid_lines/sequence_missing=0. M8-S00: `M8S00_S15 enable=1,last=0,started=7,frames=844,skip=7,rejectedT=0,T=1200`. `last=0` do lệnh khác xảy ra sau lệnh S15; counters chứng minh S15 đã thực thi. T=1200 chỉ là session cuối được lưu, không phải T từng stroke.
- **Kết quả D-pad LEFT:** 7 stroke trong CSV, 6 đạt `manual_result_l=manual_result_r=11` tại SOFT, 1 nhả sớm. D-pad LEFT đưa **LEFT từ gần L_MIN tới SOFT L_MAX=1454 RAW**, **RIGHT từ gần R_MAX tới SOFT R_MIN=216 RAW**; L_MIN không phải điểm dừng của lượt này. Hai stroke đủ hành trình từ L~2232–2237/R~1006–1007 có thời gian từ mẫu đầu lệnh đến SOFT theo CSV như sau:

  | Board ms bắt đầu | LEFT tới SOFT | RIGHT tới SOFT | RIGHT trễ LEFT |
  |---:|---:|---:|---:|
  | 220532 | 1995 ms | 2443 ms | 448 ms |
  | 227216 | 1938 ms | 2607 ms | 669 ms |

  M8-S06 `id=11` cho lượt thứ hai ghi LEFT1960/RIGHT2588ms, skew628ms theo timer firmware; CSV lấy mẫu ~50–57ms nên chênh hàng chục ms. Lượt `id=15` CENTER→MIN ghi LEFT1117/RIGHT1766ms, skew649ms; không trộn với hai lượt D-pad LEFT đủ hành trình để tính trung bình đối chứng.
- **Phân rã vùng cuối từ chính hai stroke D-pad LEFT đủ hành trình:** tại mốc mỗi trục còn 180 RAW, RIGHT mới trễ LEFT **114/57ms**. Đoạn 180→SOFT mất LEFT **570/513ms**, RIGHT **904/1125ms**; tại SOFT lệch thành **448/669ms**. RIGHT CCR ở 100–180 RAW đều bằng 100 trong các mẫu này, còn 0–40 RAW trung bình **58/56,6CCR**. Đây là phép lấy mẫu UART trên các mốc RAW, không phải phép đo dòng, lực hoặc quãng trôi sau CCR0. Source S15 cấm tăng PWM trong 180 RAW cuối, vì vậy độ lệch chủ yếu phát sinh ở vùng S15 không thể boost; số đo R_MIN→NC 3 mm được bổ sung sau phân tích, còn tác động của việc đổi taper lên dòng/quãng trôi chưa được xác định.
- **Diễn giải:** planner cùng đồng hồ đã chạy nhưng các đích SOFT **không đạt đồng thời** ở các lượt có dữ liệu. M8-S00 không lưu T/ref/error riêng mỗi stroke và M8-S11 không có cột S15 per-row, nên chưa tách được sai số lập lịch, thiếu headroom, taper terminal và động học cơ khí. S14.10 ON trước đó báo skew khoảng255ms trong ba lượt D-pad LEFT đủ hành trình; hai lượt S15 trên gợi ý kết quả kém hơn, nhưng khác phiên và thiếu đo điện/cơ nên chưa kết luận quan hệ nhân quả. Không có thử điều khiển hai góc target bất kỳ trên phần cứng; 35°/30° chỉ là HOST test.
- **Bảo vệ quan sát được và giới hạn:** M8-S00 `FAULT` rỗng; trong CSV `trip=0`, `stop=0`. `nc=4/6` chỉ xuất hiện trong R2, không thuộc D-pad LEFT; không gọi đó là S15 fault. Bốn bánh có target khác 0 ở 31/1071 hàng nhưng không trong bảy stroke LEFT. **[USER-REPORTED, bổ sung sau phân tích]** khoảng hở còn lại từ R_MIN tới NC là **3 mm**. Trong các lượt D-pad LEFT này không có bằng chứng chạm NC hay va giới hạn; nhận định cũ "chưa biết khoảng hở NC" không còn đúng cho R_MIN của bài thử được báo cáo. Đầu tương ứng của LEFT là **L_MAX**, không phải L_MIN; không có yêu cầu đo khoảng hở L_MIN để đánh giá thời gian hoàn thành S15. Mã cắt CCR khi tới SOFT và khi NC tác động; số đo 3 mm không tự xác nhận mọi điều kiện chuyển động khác. Chưa có dòng điện, nhiệt, quãng trôi sau CCR0 hoặc xác minh nguồn ngắt độc lập. Chưa đóng Gate A/B và chưa chỉnh firmware/PWM/T từ kết quả này.

## Phương án tiếp theo đề xuất (2026-11-01; DOCS ONLY, chưa sửa firmware)

Hai trục dùng cùng mốc giảm tốc 180/100 RAW, nhưng owner Level2 ở vùng <=180 RAW giới hạn LEFT/RIGHT 300/100 CCR và sàn cuối 175/50 CCR. Trong hai lượt D-pad LEFT đủ hành trình, 334/612 ms (khoảng 75%/91%) độ lệch SOFT phát sinh **sau mốc 180 RAW**. S15 hiện đã phản hồi tốc độ tính từ AS5600; hai encoder motor lái TIM4/LPTIM1 đang đếm xung nhưng observer >=50 ms chỉ ghi chẩn đoán, `cpr=0` nên RPM chưa hiệu chuẩn. `M8S11` không có chuỗi encoder lái từng hàng; các cột `denc_*` là của bốn bánh.

1. **Quan sát đúng đoạn lệch:** cho từng stroke S15 ghi session/T/elapsed, góc tham chiếu và góc AS5600, tốc độ AS5600 đang dùng, encoder lái có dấu + timestamp mỗi bên, owner/cap/CCR áp dụng và mốc 180 RAW/SOFT. Giữ log thô riêng tư. Dữ liệu hiện có đủ xác nhận skew, chưa đủ chọn gain/PWM mới.
2. **Hiệu chuẩn phản hồi tốc độ:** đối chiếu encoder counts/s có dấu với biến thiên góc AS5600 theo từng bên và chiều, kiểm tra độ mới, wrap và độ trễ đảo chiều. Không cần CPR để dùng counts/s, nhưng cần tỷ số counts/góc đáng tin cậy để ghép với quỹ đạo; `M8S06` hiện chỉ cho tỷ số trung bình cả stroke. AS5600 tiếp tục quyết định góc đích, SOFT và bảo vệ.
3. **Ưu tiên RIGHT, giữ đáp ứng LEFT:** dùng tốc độ encoder đã kiểm chứng cho thành phần vận tốc của S15, trước tiên thử RIGHT bắt kịp **trước 180 RAW trong trần hiện có**; LEFT giữ hành vi hiện tại. T phải dựa trên khả năng thực tế hai trục, nhưng **chỉ kéo dài T không làm RIGHT nhanh hơn** và sẽ buộc LEFT chờ/chậm nếu giữ profile RIGHT. Nếu RIGHT không thể kịp trong envelope hiện tại, báo không khả thi với các ràng buộc đó; thay profile terminal RIGHT là một quyết định riêng, không ngầm copy CCR LEFT hoặc tự nới trần.
4. **Xác minh theo mức:** HOST/CI kiểm toán chuyển đổi encoder, dữ liệu cũ/stale, wrap, SOFT/NC/STOP và output cap; sau đó mới đối chiếu CubeIDE Build, SHA flashed và thử controller ON theo cùng điều kiện khi có phiên bản được phép thử. Tiêu chí vật lý là góc đúng, skew tới SOFT giảm về dung sai T đã chốt, không có NC/trip ở lệnh manual và khoảng hở R_MIN sau dừng được ghi nhận. Không yêu cầu lặp controller OFF hay thêm motor từ riêng bản đề xuất này.

## Sau khi CI

1. Kiểm tra lại HEAD chính xác của **cả hai nhánh** và CI S15 đúng SHA; bảo toàn các thay đổi CubeIDE và log cục bộ khi đồng bộ Windows.
2. Đối chiếu CubeIDE Clean Build, ELF và SHA đã flash nếu có bằng chứng; log UART chỉ xác nhận tính năng S15 đang chạy, không định danh commit đã nạp.
3. Phân tích RAW/CCR/timing của log hiện có. R_MIN→NC đã được người vận hành báo còn 3 mm; không yêu cầu đo lại chỉ để lặp thông tin này. Để quyết định sửa planner hay duty, cần T/ref/error theo từng stroke hoặc phép đo tương đương; các điều kiện nguồn ngắt độc lập, dòng và quãng trôi sau CCR0 chỉ cần đối chiếu khi đề xuất thao tác phần cứng phụ thuộc vào chúng. Không tự lặp test powered từ phân tích này.
4. Khi đủ gate, chỉ thử controller ON trên giá với lệnh và vị trí đầu được ghi rõ; PASS cần cả hai tới đúng góc và cùng T trong dung sai được xác lập, không chỉ mỗi bên chạm SOFT. Nếu không đủ thời gian do PWM cap/nguồn/cơ khí phải giữ kết quả chưa đạt, không tự nâng trần.

## M8-S15.1 — Telemetry-only; RIGHT Level2 ceiling proposal (2026-11-01)

- [USER] LEFT đã tốt, không giảm LEFT để chờ RIGHT. Yêu cầu tăng RIGHT ceiling 100 CCR **chưa tăng PWM thực tế**.
- [SOURCE] RIGHT Level2 200 CCR ACTIVE không thay, 300 CCR PROPOSED khai báo riêng chỉ để ghi báo cáo; không nối vào các hàm owner, envelope hay TIM14.
- [SOURCE] Trace RAM 96 mẫu của stroke D-pad LEFT S15 mới nhất, 50ms hoặc state đổi; lưu T/elapsed, AS5600 RAW/góc/timestamp/speed, encoder signed delta và dt/valid, owner/cap/candidate/actual post-atomic CCR, hai state và NC. M8S00 xuất `M8S151_META` và cặp `M8S151_A`/`M8S151_B` sau disarm. Không đổi M8S11 CSV. Nếu vượt dung lượng báo dropped, dòng cuối STOP được giữ. Không có UART blocking lúc motor chạy.
- [VALIDATION] GCC/helper và static checks tích hợp CI, chỉ gọi HOST PASS sau khi xác nhận đúng SHA. CubeIDE Build, flashed SHA, current/coast/hardware vẫn chưa có bằng chứng. Không tự chạy motor hoặc công bố log riêng tư.

[M8-S15.1 CORRECTION] Chỉnh chỉ escape CRLF của 4 dòng UART M8S151 (không đổi cấu trúc/motor), bổ sung static regression; cần CI đúng SHA. Không cập nhật trần PWM đang kích hoạt.

## Cập nhật phạm vi milestone (2026-11-01; DOCUMENTATION ONLY)

**Không xóa bất biến cũ của KERNEL S15:** khi **đã có 2 góc target** và chọn common-T hợp lệ, hai trục cần bám một lịch trình T với góc đích riêng. Tuy nhiên, **không áp dụng mặc định T chung cho D-pad/joystick RX**: lệnh manual nhả bất kỳ lúc nào, cung hai trục khác nhau, ưu tiên bám **quan hệ góc** có dự đoán sai lệch; LEFT không bị hãm làm đẹp skew. D-pad LEFT là route pilot lịch sử, chưa phải mode routing chính thức về sau.

Giữ Level2 boot=2 và Fast Start boot-ON theo source, đề xuất RIGHT 300 CCR ở S15.1 vẫn **chưa thực thi** (active 200 CCR). R1 về CENTER có thể common-T khi cả hai cần dịch chuyển và khả thi. R2 chỉ xét common-T khi cả hai được xác nhận CENTER; còn lại MIN/NC độc lập, không đòi NC tới đồng thời. Các lệnh góc Ackermann biết trước sẽ dùng common-T khi feasible.

**Định hướng mới và tiêu chí cho từng mốc:** [M8-S15 milestone plan](../M8_S15_MILESTONE_PLAN_2026_11_01.md). M8-S15.2–S15.6 chưa được triển khai.

## Cập nhật phạm vi sau roadmap (2026-11-01, DOCS ONLY)

[USER] Đợt phát triển S15 hiện hành **chỉ đến S15.4** (manual relation + RIGHT-only + position R1/R2 routing). S15.5 arbitrary target/Ackermann **tạm hoãn** cho tới khi hoàn thiện động học, không dùng làm điều kiện chờ để phát triển tiếp xe. S15.6 cũ tạm hoãn dưới nhãn S15; bài kiểm tra tích hợp sáu motor/Gate A/B vẫn được thực hiện theo giai đoạn VC-02 tiếp theo, không bỏ nghiệm thu. Sau S15.4 quay về **kết nối VC-02 command executor với điều khiển xe** theo các chế độ đã được xác minh; parser/builder hiện có TURN/ANGLE/ROTATE nhưng M4' mới hỗ trợ thực thi forward/backward không lái. Không sửa S15 kernel hay source PWM ở commit này. Chi tiết ở [S15 milestone plan](../M8_S15_MILESTONE_PLAN_2026_11_01.md).

## M8-S15.2 SOURCE note (2026-11-01)

A **read-only** manual D-pad/RX relation proxy observer has been added; independent AS5600 cached timestamps, signed progress prediction and hypothetical RIGHT boost in RAM (M8S152), discharged after disarm through M8S00. Existing common-T pilot remains unchanged, 300CCR is still proposed-only; no manual actuation from shadow, no Ackermann geometry assumed. Detailed design and verification limits in [milestone plan](../M8_S15_MILESTONE_PLAN_2026_11_01.md).
