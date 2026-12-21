# Mẫu Hồ sơ Chuẩn cho Milestone Mới (`MILESTONE_TEMPLATE.md`)

Khi khởi tạo một Milestone mới `docs/milestones/mXX/` (hoặc chuẩn hóa lại một Milestone cũ khi quay lại làm việc), tạo đủ 2 file `README.md` và `DEV_LOG.md` cùng thư mục `reports/` theo đúng khuôn mẫu dưới đây.

---

## 1. Khuôn mẫu `docs/milestones/mXX/README.md`

```markdown
# Milestone MXX — <Tên Milestone>

## 1. Mục tiêu & Kết quả Đầu ra Mong muốn
- Bài toán cần giải quyết và kết quả thực tế phải đạt được trên xe / mạch thật.
- Ranh giới an toàn & các phân hệ đóng băng không được phép làm ảnh hưởng (đối chiếu `docs/SYSTEM_CONTRACTS.md`).

## 2. Hiện trạng Bàn Test & Mạch Thật (`Bench & Flash Reality`)
| Hạng mục | Giá trị thực tế hiện tại |
|---|---|
| **Nhánh làm việc** | `feature/mXX-<slug>` |
| **STM32F767ZI đang nạp** | `<40-char SHA>` |
| **ESP32-S3 đang nạp** | `<40-char SHA hoặc N/A>` |
| **Mốc lùi an toàn (Rollback)** | `<tag hoặc SHA đã kiểm chứng>` |
| **Phần cứng đang cắm trên bàn** | `<Mô tả rõ cơ cấu/cảm biến/dây nào đang nối thật, cái nào chưa nối>` |

## 3. Tiến độ Từng Chặng (`S01..S0k`) theo Thang `L0 → L4`
| Chặng | Nội dung | Cấp đạt (`L0..L4`) | Trạng thái & Phần còn mở |
|---|---|---|---|
| **MXX-S01** | ... | `L0` | ... |
```

---

## 2. Khuôn mẫu `docs/milestones/mXX/DEV_LOG.md`

```markdown
# Sổ Tiến hóa Phiên bản & Phản hồi Thực nghiệm MXX (`DEV_LOG.md`)

## 0. Đúc kết Lũy kế & Các Hướng Đã Loại Bỏ (Cấm Lặp Lại)
- Ghi ngắn gọn các bẫy phần cứng/phần mềm hoặc phương án đã thử nhưng thất bại để các phiên sau không lặp lại.

---

## [MXX-R01] Commit `<sha12_hoac_HEAD>` — <Tóm tắt ngắn gọn>
- **Cải tiến từ:** `Baseline <sha12>` *(hoặc `MXX-R0(k-1) (<sha12>)` cho các bước từ R02 trở đi)*
- **Vì sao phải cải tiến:** <Điểm chưa đạt hoặc nhu cầu mới từ kết quả bước trước>
- **Commit này làm gì / thay đổi gì:**
  - <File / cơ chế kỹ thuật thay đổi & cách bảo toàn phần đã đạt>
- **Kết quả thực tế (Phản hồi của người dùng):**
  - Trạng thái: `PENDING_USER_TEST` *(chuyển sang `USER_TESTED` hoặc `SUPERSEDED_BEFORE_FLASH` trước khi mở bước R kế tiếp)* | Cấp bằng chứng: `L1`
  - ✅ **Được gì (Đạt):** ...
  - ❌ **Không được gì (Lỗi / Hạn chế còn lại):** ...
  - 💡 **Nhận định & Hướng xử lý tiếp:** ...
```
