# Quy trình Tiếp quản Phiên Chat Mới (`CHAT_B_START_PROMPT.md`)

Tài liệu này định nghĩa mẫu mở phiên và trình tự tiếp quản trực tiếp từ GitHub tại đúng nhánh và `HEAD` SHA hiện hành (**không** phụ thuộc vào GitHub Release; chỉ đóng gói Release ZIP khi người vận hành chủ động yêu cầu `publish_release=true` theo [`CONTEXT_RELEASE_POLICY.md`](CONTEXT_RELEASE_POLICY.md)).

---

## 1. Mẫu 4 Dòng Mở Phiên Chat Mới (Dùng cho mọi Milestone `M0 → Mn`)

```text
Tiếp tục dự án Spring-Mustache/control_motor trên nhánh <branch> (ví dụ: feature/m11-esp32-hmi-ai).
Thực hiện quy trình nhận thức 2 bước trong AGENTS.md, tập trung Milestone <MXX>.
Hiện trạng mạch trên bàn: STM32=<sha>, ESP32=<sha> (dòng DIAG mới nhất: <dán nếu có>).
Mục tiêu phiên này: <1 câu mục tiêu cụ thể>.
```

---

## 2. Trình tự Tiếp quản Bắt buộc của AI ở Lượt Đầu Tiên

1. **Xác minh nhánh & `HEAD` SHA thực tế trên Git:**
   - Đối chiếu `git log --oneline -5` và kết quả GitHub Actions tại đúng `HEAD` SHA của nhánh được chỉ định (tách bạch rõ cấp độ bằng chứng `L0` Source, `L1` CI Build, `L2` Bench, `L3` Giá treo, `L4` Trên xe có tải).
2. **Bước 1 — Đọc Cấp Toàn Dự Án:**
   - Đọc [`AGENTS.md`](../AGENTS.md), [`docs/PROJECT_OVERVIEW.md`](PROJECT_OVERVIEW.md) và [`docs/SYSTEM_CONTRACTS.md`](SYSTEM_CONTRACTS.md) (cùng [`docs/HARDWARE_CURRENT.md`](HARDWARE_CURRENT.md) hoặc [`docs/PROJECT_CURRENT.md` trên `main`](https://github.com/Spring-Mustache/control_motor/blob/main/docs/PROJECT_CURRENT.md) khi cần đối chiếu liên nhánh).
3. **Bước 2 — Đào sâu vào Milestone được giao (`docs/milestones/mXX/`):**
   - Đọc `docs/milestones/mXX/README.md` (đề bài, kết quả đầu ra mong muốn, bảng `Hiện trạng Bàn Test`) và toàn bộ `docs/milestones/mXX/DEV_LOG.md` (các hướng đã loại bỏ + chuỗi tiến hóa `Commit A → Commit B` kèm phản hồi **Được gì / Không được gì** của người vận hành) cùng các báo cáo trong `reports/`.
   - Tra cứu thêm [`CONTEXT_HANDOFF.md`](../CONTEXT_HANDOFF.md) (hồ sơ 17 mục bảo toàn đặc tả gốc 386 dòng [`CONTEXT_HANDOFF_REQUIREMENTS_ORIGINAL.md`](CONTEXT_HANDOFF_REQUIREMENTS_ORIGINAL.md)) và [`docs/PROJECT_MILESTONES.md`](PROJECT_MILESTONES.md) khi cần đối chiếu lịch sử sâu của các mốc trước (`M6–M10`).
4. **Báo cáo ngắn gọn & Đề xuất Kỹ thuật ngay ở lượt đầu:**
   - Tóm tắt đúng điểm dừng thực tế, những gì đã ĐẠT (không làm lại), những gì CHƯA ĐẠT cần giải quyết, và đề xuất bước hành động tiếp theo gói gọn 100% bên trong thư mục `control_motor`.

*(Lưu trữ lịch sử các lời nhắn bàn giao cũ giai đoạn M8–M10: [`docs/archive/CHAT_B_START_PROMPT_HISTORY_M08_M10.md`](archive/CHAT_B_START_PROMPT_HISTORY_M08_M10.md)).*
