# Tiếp quản dự án Xe tăng cướp bóng

Khi người dùng nói “tiếp tục dự án”, tự đọc trạng thái và hồ sơ phần cứng từ HEAD thực tế của `main` trong lượt đó. Tra lần lượt [docs/PROJECT_CURRENT.md](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_CURRENT.md) và [docs/HARDWARE_CURRENT.md](https://github.com/Spring-Mustache/control_motor/blob/main/docs/HARDWARE_CURRENT.md).

1. Đối chiếu yêu cầu mới nhất, [roadmap](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_MILESTONES.md), nhánh và lịch sử. Xác minh HEAD thực của nhánh cần đọc. Nếu chỉ định một milestone hoặc SHA, dùng mốc đó để trả lời.
2. Tại SHA mục tiêu, đọc `CONTEXT_HANDOFF.md` đủ 17 mục (0–16) và các cập nhật, `docs/PROJECT_MILESTONES.md`, hồ sơ của milestone, source và `.ioc` liên quan. Đọc lịch sử và so sánh commit khi cần tìm nguyên nhân hoặc bản sửa. Đối chiếu cấu hình phần cứng theo phiên bản với hồ sơ chung trên main.
3. Kiểm tra GitHub Actions theo cả nhánh và SHA. Nêu riêng kết quả host, build ARM/CubeIDE, flash, báo cáo của người vận hành và nghiệm thu thực tế.
4. Báo điểm dừng và việc kế tiếp ngay ở lượt đầu. Tách mốc của toàn dự án khỏi đầu việc còn dở của lần làm gần nhất. Nếu GitHub hoặc chat trước không truy cập được, ghi nguồn còn dùng được và điều chưa xác minh.

Khi chat cũ bị ngắt, đối chiếu lời người dùng bổ sung với phần bàn giao mới nhất rồi nối từ bước còn dở trong phạm vi được phép. Khi người dùng hỏi lại một milestone, tra các yêu cầu đã chốt, phương án đã thử, lỗi và bản sửa, bằng chứng của từng hạng mục, cùng phần còn mở.

Cập nhật hồ sơ của milestone khi chốt quyết định, hoàn tất thay đổi hoặc nhận kết quả quan trọng. Ghi đúng phiên bản, phạm vi thử và bước tiếp theo. Giữ nguyên [đặc tả bàn giao 386 dòng](CONTEXT_HANDOFF_REQUIREMENTS_ORIGINAL.md) và hồ sơ 17 mục. Hoạt động trên thiết bị và dữ liệu UART/CSV riêng tư theo quyền người dùng đã cấp.

Có thể tiếp quản trực tiếp từ GitHub ở đúng SHA. Phát hành ZIP theo yêu cầu thủ công có `publish_release=true`. [Chính sách bàn giao và Release](CONTEXT_RELEASE_POLICY.md)
