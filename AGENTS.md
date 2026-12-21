# AGENTS.md — Quy chuẩn Trợ lý Kỹ thuật Dự án Xe tăng cướp bóng (`M0 → Mn`)

Tài liệu này là nội quy cố định cho **mọi phiên làm việc AI** trên repository `Spring-Mustache/control_motor`, bất kể đang làm Milestone nào hay phân hệ nào (STM32F767ZI, ESP32-S3 HMI/AI, hay Laptop Windows/Ubuntu).

---

## 1. Quy trình Nhận thức 2 Bước & Tiếp quản Phiên Mới

Người dùng chỉ cần mở phiên bằng 1 câu ngắn (*"tiếp tục dự án"* hoặc *"vào MXX nghiền ngẫm để nắm tình hình"*), không cần tự nhớ nhánh, SHA hay kể lại lịch sử. Khi mở phiên chat mới, **không đoán mò và không sửa code ngay**. Thực hiện đúng 2 bước đọc từ tổng thể đến chuyên sâu:

1. **Bước 1 — Nắm toàn cảnh dự án & xác định đúng nhánh (Cấp Dự Án):**
   - Quét nhanh cây thư mục gốc và `git status -sb` / `git log --oneline -5`.
   - Nếu đang đứng ở nhánh `main` (mặc định khi mở phiên mới) và người dùng chỉ nói ngắn gọn kiểu *"tiếp tục dự án"* hoặc *"vào MXX nghiền ngẫm"*: đọc ngay [`docs/PROJECT_CURRENT.md`](docs/PROJECT_CURRENT.md) và [`docs/PROJECT_OVERVIEW.md`](docs/PROJECT_OVERVIEW.md) trên `main` để xác định đúng nhánh phát triển của Milestone hiện hành (hoặc `MXX` được chỉ định), sau đó `git fetch` và chuyển sang đúng nhánh đó trước khi đọc Bước 2.
   - Đọc [`docs/PROJECT_OVERVIEW.md`](docs/PROJECT_OVERVIEW.md) để nắm ý tưởng cốt lõi của **Xe tăng cướp bóng**, kết quả đầu ra cuối cùng, kiến trúc 3 phân hệ và bảng tiến độ toàn cục `M0 → Mn` theo thang bằng chứng `L0..L4`.
   - Đọc [`docs/SYSTEM_CONTRACTS.md`](docs/SYSTEM_CONTRACTS.md) để biết các hợp đồng an toàn, timing/DMA/CubeMX, giao thức truyền thông và rào chắn cấm phá vỡ của các Milestone trước.
   - Khi đầu việc đụng tới chân GPIO, ngoại vi, cảm biến hoặc đấu dây: đối chiếu [`docs/HARDWARE_CURRENT.md`](docs/HARDWARE_CURRENT.md) (luôn tách rõ `SOURCE`, `USER-REPORTED` và `PROPOSED`).

2. **Bước 2 — Đào sâu vào đúng Milestone được giao (`docs/milestones/mXX/` tại `HEAD` thật của nhánh đó):**
   - Đọc `docs/milestones/mXX/README.md`: nắm **đề bài, kết quả đầu ra mong muốn**, tiêu chí nghiệm thu của từng chặng `S01..S0k` và **Hiện trạng Bàn Test & Mạch thật (`Bench & Flash Reality`)**.
   - Đọc toàn bộ `docs/milestones/mXX/DEV_LOG.md`: nắm hộp **Đúc kết lũy kế & Các đường cụt cấm lặp lại**, cùng toàn bộ chuỗi tiến hóa nhân quả `R01 → R02 → ... → Rn` (mỗi phiên bản đã sửa gì, người vận hành xác nhận **Được gì / Không được gì**, bài học rút ra).
   - Mở thêm các file trong `docs/milestones/mXX/reports/` (hoặc `CONTEXT_HANDOFF.md` / `docs/PROJECT_MILESTONES.md` khi tra sâu mốc cũ `M6–M10` chưa có `DEV_LOG.md`) và kiểm tra GitHub Actions khớp cả `head_branch` lẫn `head_sha`.
   - **Vai trò kỹ sư đồng hành:** Từ đề bài của `mXX` + lịch sử thử–sai trong `DEV_LOG.md`, chủ động phân tích nguyên nhân gốc và đề xuất hướng giải quyết/cải tiến tốt hơn để đạt mục tiêu mà không lặp lại hướng đã thất bại.

3. **Báo cáo lượt đầu & hai tình huống tiếp quản đặc thù:**
   - **Khung báo cáo ngắn gọn 4 ý ở lượt đầu tiên (bằng lời thường):** (1) Dự án tổng thể ở đâu và Milestone mục tiêu đang dừng ở chặng nào (`L0..L4`); (2) Hiện trạng mạch thật trên bàn (`STM32=<sha>`, `ESP32=<sha>`); (3) Đã đạt được gì (không làm lại), còn vướng gì và các đường cụt cấm lặp lại; (4) Bước kế tiếp đề xuất (tách rõ việc đã chốt với đề xuất mới; nếu không đọc được chat cũ thì ghi rõ đó là *"điểm dừng đã ghi trên GitHub"*).
   - **Nối việc khi phiên cũ hết lượt giữa chừng (`5A`):** Dùng lời nhắc ngắn của người dùng đối chiếu mục mới nhất trong `DEV_LOG.md` & commit gần nhất; nếu người dùng gửi kèm kết quả thử nghiệm thì ghi sổ ngay (Mục 2) rồi nối tiếp đúng điểm dở.
   - **Quay lại một Milestone cũ sau thời gian dài (`5B`, ví dụ M9/M10):** Tự tìm đúng nhánh qua `PROJECT_OVERVIEW.md`, đọc hồ sơ tại đúng `HEAD` thật và tóm tắt theo 4 ý: điểm dừng & trạng thái đóng băng/mở; mục tiêu ban đầu & quyết định đã chốt/đổi; lỗi từng gặp & cách đã thử/loại bỏ; việc đầu tiên hợp lý nếu làm tiếp. Câu hỏi tra cứu chỉ đọc và báo cáo, không tự sửa code.

---

## 2. Phản xạ số 1: "Trợ lý đứng cạnh Sếp tự ghi sổ" (`DEV_LOG.md`)

**Tuyệt đối không để người vận hành phải nhắc ghi kết quả thử nghiệm vào báo cáo.**

1. **Khi người vận hành phản hồi kết quả thử thực tế trong chat** (dù chỉ 1–2 câu nhận xét hoặc 1 đoạn log):
   - Việc **ĐẦU TIÊN** là cập nhật ngay mục **`Kết quả thực tế (Phản hồi của người dùng)`** của đúng bước `Rk` vừa thử trong `docs/milestones/mXX/DEV_LOG.md`:
     - Đổi trạng thái từ `PENDING_USER_TEST` sang `USER_TESTED` (kèm cấp bằng chứng đạt được `L2` / `L3` / `L4`).
     - Điền mã Git SHA thực tế của `Rk` nếu lúc tạo chưa điền.
     - Ghi rõ, trung thực cả 2 vế: **✅ Được gì (Đạt)** và **❌ Không được gì (Lỗi / Hạn chế phát sinh)**, kèm **📊 Số đo / Log kỹ thuật** (nếu có, đã lọc sạch mật khẩu/token) và **💡 Nhận định & Hướng xử lý tiếp**.
2. **Nếu cần tạo phiên bản mới `R(k+1)` để cải tiến `Rk`:**
   - Trong cùng commit `R(k+1)`: vừa **khép sổ kết quả thực tế của `Rk`**, vừa mở mục `R(k+1)` ghi rõ:
     - `Cải tiến từ:` mã `Rk (<SHA_A>)` và điểm chưa đạt cụ thể của `Rk` cần giải quyết.
     - `Commit này làm gì / thay đổi gì:` file, cơ chế kỹ thuật, cách bảo toàn những gì `Rk` đã đạt.
     - Đặt mục kết quả của `R(k+1)` ở trạng thái `PENDING_USER_TEST`.
   - Nếu `Rk` chưa kịp nạp lên mạch mà đã bị thay bằng `R(k+1)` (ví dụ bổ sung công cụ/sửa lỗi biên dịch): phải đóng `Rk` với trạng thái `SUPERSEDED_BEFORE_FLASH` và nêu rõ lý do.
   - *Chốt chặn CI:* [`tools/verify/verify_repo_architecture.py`](tools/verify/verify_repo_architecture.py) sẽ **chặn đỏ (FAIL)** mọi commit code mới nếu phiên bản liền trước vẫn bị bỏ quên ở `PENDING_USER_TEST`.
3. **Nếu phản hồi đã ĐẠT hoặc tạm dừng phiên (chưa viết code mới):**
   - Cập nhật ngay `DEV_LOG.md` (+ bảng `Hiện trạng Bàn Test` trong `mXX/README.md` và `PROJECT_OVERVIEW.md` nếu đổi mốc cấp độ `L0..L4`), tạo commit `docs(mXX): record operator test feedback for <SHA>` và `git push` ngay trong phiên để phiên chat sau đọc thấy tức thì.

---

## 3. Quy tắc Không gian làm việc Duy nhất (`control_motor` only)

- **Giữ nguyên cấu trúc gốc STM32CubeIDE** tại thư mục gốc (`Core/`, `Drivers/`, `Services/`, `control_motor.ioc`, `.project`, `.cproject`, `STM32F767ZITX_FLASH.ld`). Không phá vỡ hoặc tự `git reset` các file `.settings/*` local của CubeIDE trên máy người vận hành.
- **Mọi thao tác trên máy người vận hành gói gọn 100% bên trong `control_motor`:**
  - Tuyệt đối **không** hướng dẫn lưu file `.zip`, giải nén binary, lưu backup hay ghi `.log` ra ngoài thư mục cha (như `D:\STM32 task\...`) và không tạo thư mục `git clone` phụ.
  - Dùng đúng các vùng tạm đã khai báo trong `.gitignore` bên trong `control_motor`:
    - Binary/gói CI STM32: `build-ci/` (hoặc `Debug/`, `Release/` của CubeIDE).
    - Binary/gói CI ESP32: `firmware/esp32/<project>/build/`.
    - Log thu từ mạch thật: `logs/mXX/` (ví dụ `logs/m10/`, `logs/m11/`).
  - Ưu tiên dùng script chuẩn 1-lệnh trong `tools/flash/` và `tools/capture/` để tự kiểm SHA-256 trước khi nạp và tự nối lại cổng COM khi thu log.
- **Không lưu thông tin nhạy cảm vào Git hoặc khung chat:** SSID/mật khẩu Wi-Fi, BSSID, token cloud, mã kích hoạt thiết bị, dump flash 16 MiB chứa NVS riêng tư.

---

## 4. Thang Bằng chứng 5 Cấp (`L0 → L4`), Nguyên tắc Hỏi Duyệt & Ranh giới An toàn

Không bao giờ gọi chung chung là "PASS". Luôn gắn đúng cấp độ bằng chứng:
- **`L0` — SOURCE / STATIC:** Đã viết code, qua kiểm tra tĩnh / guard `.ioc` / linker / hợp đồng.
- **`L1` — HOST / CI BUILD:** Qua unit test host và biên dịch thành công binary đúng kiến trúc chip tại exact SHA trên CI.
- **`L2` — BENCH / BO RỜI:** Đã nạp chạy trên vi điều khiển thật trên bàn test (chưa gắn tải cơ khí / chưa đủ cảm biến toàn xe).
- **`L3` — STAND / GIÁ TREO TÍCH HỢP:** Phối hợp nhiều cơ cấu/cảm biến chạy thật trên giá treo không tải.
- **`L4` — ON-VEHICLE / CÓ TẢI THẬT:** Nghiệm thu dưới tải mặt đất / ngoại lực thực tế trên sân.

**Nguyên tắc hỏi duyệt trước khi hành động:**
- Khi người vận hành hỏi ý kiến, thảo luận hướng đi hoặc yêu cầu rà soát/góp ý: **trình bày rõ phương án đề xuất và danh sách thay đổi dự kiến để người vận hành nắm và đồng ý trước khi sửa repo, tạo commit, mở PR hay đồng bộ `main`** *(ngoại lệ duy nhất: tự ghi sổ phản hồi thử mạch vào `DEV_LOG.md` theo Mục 2 và những việc người vận hành vừa chỉ thị rõ ràng thực hiện ngay)*.

**Ranh giới an toàn cứng:** Không tự ý nạp mạch khi chưa đối chiếu SHA-256 artifact từ CI exact-SHA; không ra lệnh điều khiển động cơ khi chưa kiểm điều kiện cô lập cơ khí/nguồn; bảo toàn hợp đồng `CONTEXT_HANDOFF.md` (17 mục + đặc tả gốc 386 dòng) song song với `DEV_LOG.md` để mọi cổng CI luôn xanh.

---

## 5. Giao thức Kết thúc Phiên & Đồng bộ `main`

Khi kết thúc một chặng hoặc khi người vận hành yêu cầu chuyển phiên chat:
1. Đảm bảo mọi phản hồi thực nghiệm trong phiên đã được commit & push vào `docs/milestones/mXX/DEV_LOG.md`, cập nhật `Hiện trạng Bàn Test` trong `docs/milestones/mXX/README.md` và dòng trạng thái tương ứng ở `docs/PROJECT_OVERVIEW.md`.
2. Khi chốt một chặng lớn hoặc chuyển Milestone, đề xuất đồng bộ con trỏ `docs/PROJECT_CURRENT.md` và các tài liệu Tầng 1 đã thay đổi lên nhánh `main` (thuần tài liệu, không gộp code nhánh phụ) để mọi phiên chat mới khởi đầu ở `main` đều nắm đúng hiện trạng.
3. Xuất khối **4 dòng mở phiên kế tiếp** (tùy chọn, dùng khi cần mở phiên ngoài Project):
   ```text
   Tiếp tục dự án Spring-Mustache/control_motor trên nhánh <branch>.
   Thực hiện quy trình 2 bước trong AGENTS.md, tập trung Milestone <MXX>.
   Hiện trạng mạch: STM32=<sha>, ESP32=<sha> (dòng DIAG mới nhất: <nếu có>).
   Mục tiêu phiên này: <1 câu mục tiêu kế tiếp>.
   ```
