# M8 — Phối hợp lái, truyền động và lệnh giọng nói

Các thử nghiệm M8 nghiên cứu phối hợp hai trục đánh lái, ưu tiên PS2/VC-02 và đường lệnh Rotate. Có nhiều nhánh cho từng lần A/B. [Hồ sơ phần cứng](../../HARDWARE_CURRENT.md) · [Roadmap chung](../../PROJECT_MILESTONES.md)

| Việc cần tra | Điểm tham chiếu |
|---|---|
| Điều kiện phối hợp và thử đồng thời lái + truyền động | [Báo cáo thử đồng thời](https://github.com/Spring-Mustache/control_motor/blob/e2c26b623531b3b79953a04c0b4675f177116ee2/docs/M8_CONCURRENT_DRIVE_STEERING_2026-10-28.md) |
| S15 và tiến độ lệnh hai trục | [Kế hoạch S15](https://github.com/Spring-Mustache/control_motor/blob/e2c26b623531b3b79953a04c0b4675f177116ee2/docs/M8_S15_MILESTONE_PLAN_2026_11_01.md) · [Báo cáo S15.6 và điều kiện sáu ca](https://github.com/Spring-Mustache/control_motor/blob/9db12228f38c1589bc6229409e3e210f598561ed/docs/M8_S156_VOICE15_LEFT_START_CAP_2026_11_05.md) |
| Rotate dừng sớm | [Bắt đầu đếm thời gian sau khi spin được chấp nhận](https://github.com/Spring-Mustache/control_motor/commit/d489402938f3eded60f54a928f390ef58430bf72) · [Giữ quyền R2 trong lúc bánh quay thụ động](https://github.com/Spring-Mustache/control_motor/commit/b382354ec1592589843f4b579643e5b1abbbecf0) |
| Quyết định đưa hai bản sửa Rotate vào M9 | [Hồ sơ tích hợp](https://github.com/Spring-Mustache/control_motor/blob/7fd8ab82552efb59de12d12e6960eaeda8149d16/docs/M9_ROTATE_BASE_INTEGRATION_2026_11_09.md) |

Bàn giao M9 ghi người vận hành xác nhận sáu ca Voice LEFT/RIGHT 15/30/40 tại `9db12228` và hai lượt Rotate. Phạm vi đó để lại các điều kiện tải, NC/STOP và toàn hành trình R2 cần đối chiếu khi mở rộng hoặc làm lại. [Phạm vi bằng chứng gốc](https://github.com/Spring-Mustache/control_motor/blob/7fd8ab82552efb59de12d12e6960eaeda8149d16/docs/M9_SESSION_HANDOFF_2026_11_11.md#L51-L66)
