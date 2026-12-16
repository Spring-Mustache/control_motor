# M11 — Baseline HMI V1.5.1

ZIP được giao: HMI_V15_1_Landscape_Source.zip; SHA-256 `e61bfb49491b39e99bb41a157fa51cb9985b07618e739fb05b2d4222b1009e9b`. 19 tệp nội dung, 121205 byte trước nén; không bao gồm dữ liệu private, firmware binary hoặc font Times New Roman. Mỗi Git blob dưới đây khớp với bytes ZIP, trước khi tạo commit. Root STM32 giữ exact tree M10 cho source. Source ZIP README/TEST_STATUS giữ nguyên lịch sử trước khi nhập repo; trạng thái hiện hành nằm trong hồ sơ M11. Không coi file local Times New Roman đã chạy là exact ZIP mặc định; giữ license Liberation Serif, tái tạo từ font Windows hợp pháp tại máy user.

| File trong firmware/esp32/HMI_V15_1_Landscape | Git blob SHA-1 |
|---|---|
| TEST_STATUS.txt | `45a81e8a1d5237a19a0190d6c150284ab7f7fd58` |
| extras/stm32/hmi_tx.h | `6b12bfe0abf66e8ebda7d1eed7a5e9cf11ed98b4` |
| extras/stm32/hmi_tx.c | `90838598c5c78271b6db3ce85221890ff9496b34` |
| HmiApp.cpp | `d87f774f10abbc9568ff248d3f49ba40b8b3df44` |
| PROTOCOL.md | `eaefa8ac38e8dd88a1272d1732d84607bea10d8d` |
| HmiModel.h | `d98b561c7b68ddc8e8d069699607093a24efd9a3` |
| Telemetry.h | `b563eee618eb853c91c69af72b7a63194c4fa5c9` |
| README.md | `26046590e0c9c6960d78d8c9de62ce8ebb22413a` |
| tests/sender_test.cpp | `94451d7032d802043410ba61aacfec553a1aff38` |
| tests/test.cpp | `5b09597990026dfcb886907a299b125f523fde64` |
| FONT_LICENSE.txt | `18ec71bce5102e32d01c71f1d2dd41706081a13e` |
| LiveData.h | `d04f050b3d3981b07aa6c97455fffe8d83e02a34` |
| UiGlyphs.h | `159143b53be56b554e00567a0e7a1d1f0860b69c` |
| HmiApp.h | `4bb369d3c389770c06858870eca896838a37e22e` |
| HMI_V15_1_Landscape.ino | `27393b963248856aafaa8993076c2db70eb9529f` |
| UiText.h | `08d885f07e241327c2f2a2d1fc5b8806d8bfdf9f` |
| HmiModel.cpp | `3dea70f7851eeb44a74687d0eabf9df6287a85d7` |
| tools/generate_font.py | `7d8d62d5541d3fa11e90183c381cda312822c930` |
| tools/Send-Hmi.ps1 | `f137d74712051697e4343420e9e603b34219457c` |

## Cấu hình CI
Core ESP32 3.3.12, Arduino CLI 1.6.0, ESP32S3 Dev Module, USB CDC boot, hardware CDC/JTAG, 16MB flash, OPI PSRAM. Ghim GFX 1.12.6, ILI9341 1.6.2, BusIO 1.16.2 cho CI tái lập; đây là lựa chọn CI, chưa xác minh version chính xác của thư viện local. Host dùng C11/C++17, -Wall -Wextra -Werror, hạ riêng -Wmisleading-indentation ở C++ để giữ nguyên baseline. Không tự sửa cảnh báo. Build target và artifact nếu thành công chỉ chứng minh biên dịch. Không đưa TTF hoặc glyph Windows lên GitHub. CI logs/HEAD xem trên nhánh exact SHA.
