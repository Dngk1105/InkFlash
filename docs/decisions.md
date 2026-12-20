# Quyết định kiến trúc (ADR)

Tập hợp các quyết định kiến trúc cốt lõi của **InkFlash** theo khung *Bối cảnh → Quyết định → Đánh đổi* để phục vụ tra cứu nhanh, bảo vệ thiết kế và làm báo cáo kỹ thuật.

| Mã | Quyết định | Trạng thái | Tài liệu chi tiết |
|---|---|---|---|
| ADR-01 | Phân ranh giới C23 (phần cứng) và C++23 không heap (logic/app) | Đã chốt | [design/code-structure.md](design/code-structure.md) |
| ADR-02 | Kiến trúc Core/Shell tách logic thuần khỏi ESP-IDF để host-test bằng Unity | Đã chốt | [design/principles.md](design/principles.md) |
| ADR-03 | Một `main queue` duy nhất sở hữu state + `display task` sở hữu panel | Đã chốt | [design/tasks.md](design/tasks.md) |
| ADR-04 | Mô hình wake session và dựng lại background frame từ RTC metadata | Đã chốt | [design/wake-session.md](design/wake-session.md) |
| ADR-05 | Tách `display_policy` quản lý `debt` từng pixel và cleanup theo stage | Đã chốt | [design/display/display.md](design/display/display.md) |
| ADR-06 | Sinh view UI từ Figma (`*.gen.c`) khóa bằng hash chống sửa tay | Đã chốt | [design/figma-to-code.md](design/figma-to-code.md) |
| ADR-07 | Tài liệu 3 tầng nguồn sự thật + Drift Gate + đánh dấu trì hoãn HTML | Đã chốt | [writing-docs.md](writing-docs.md) |

## ADR-01 — Phân ranh giới C23 và C++23 không heap

- **Bối cảnh:** Firmware nhúng ESP32-S3 cần vừa tương tác trực tiếp với ESP-IDF/FreeRTOS/DMA ở tầng thấp, vừa có type safety và RAII ở tầng logic/app mà không gây phân mảnh heap hay phình binary.
- **Quyết định:** Giữ C23 (`-std=c23`) cho `hal/`, `drivers/`, `bsp/`, `platform/`, `u8g2/`, `display/`, `input/` và view sinh từ Figma; dùng C++23 (`-fno-exceptions -fno-rtti`) không cấp phát heap sau boot cho `core/`, `ink_system/`, `apps/`, `main/`. Khóa cứng bằng `tools/check.py`.
- **Đánh đổi:** Không dùng được STL cấp phát động (`<vector>`, `<string>`, `<memory>`); đổi lại đảm bảo deterministic memory, không OOM bất ngờ và kiểm soát rõ ranh giới `extern "C"`.

## ADR-02 — Kiến trúc Core/Shell và host test trên PC

- **Bối cảnh:** Nạp flash lên ESP32-S3 cho mỗi vòng lặp sửa thuật toán (gesture, keymap, display policy, wake session, scene stack) tốn thời gian và khó kiểm thử edge case.
- **Quyết định:** Mọi khối lõi (`components/core/*`, khai báo `ink_core_component()`) chỉ phụ thuộc thư viện chuẩn không heap và các khối `ink_*` khác, biên dịch chạy trực tiếp trên PC bằng GCC + Unity (`test/host/`) với `-Wall -Wextra -Werror -pedantic`.
- **Đánh đổi:** Phải duy trì lớp vỏ shell (`ink_display`, `ink_input`, `ink_system`) để bọc FreeRTOS/ESP-IDF; đổi lại vòng lặp phát triển và regression test chạy trong vài giây.

## ADR-03 — Single-owner state (`main task`) và single-owner panel (`display task`)

- **Bối cảnh:** E-ink quét chậm (hàng trăm ms) trong khi nút bấm đến từ ISR cần phản hồi tức thì; chia sẻ state giữa nhiều task dễ sinh race condition.
- **Quyết định:** Toàn bộ state ứng dụng nằm trên `main task` nhận sự kiện qua `main queue`. `display task` là owner duy nhất của panel, luôn lấy frame mới nhất qua `ink_frame_slots` (drop frame cũ nếu pending) và báo ngược kết quả qua queue.
- **Đánh đổi:** Mọi giao tiếp giữa ISR/timer/display với app đều đi qua message copyable (`std::is_trivially_copyable_v`); đổi lại không cần mutex phức tạp quanh logic nghiệp vụ.

## ADR-04 — Wake session và dựng lại background frame từ RTC metadata

- **Bối cảnh:** Thiết bị dùng deep sleep gần như cả ngày nên mất toàn bộ RAM/PSRAM mỗi lần ngủ; một frame K1 (12.480 byte) vượt quá dung lượng RTC slow memory (8 KB).
- **Quyết định:** Chỉ lưu metadata tối giản + snapshot có header (magic, version, len, CRC) vào RTC slot cố định; khi wake từ deep sleep, `system` vẽ lại chính xác background frame từ metadata để coi làm `shown frame`, giúp vẽ lại màn trước đó không cần chớp full refresh.
- **Đánh đổi:** Đòi hỏi hàm vẽ background phải thuần quyết định (cùng firmware + metadata ra đúng cùng pixel); đổi lại vừa tiết kiệm RTC RAM vừa cho trải nghiệm thức dậy không chớp.

## ADR-05 — Quản lý `debt` từng pixel trong `display_policy`

- **Bối cảnh:** Partial refresh liên tục trên e-ink gây bóng mờ (ghosting) và viền xám, trong khi full refresh thường xuyên gây chớp khó chịu.
- **Quyết định:** Theo dõi `debt` và `edge flag` theo từng pixel trong PSRAM; quyết định preset theo `intent` của app và chạy cleanup nhiều nấc (`edge` → `light` → tắt analog power) khi idle.
- **Đánh đổi:** Tốn bộ nhớ PSRAM cho mảng `pixel_state` và cần tinh chỉnh ngưỡng bằng công cụ `vision_test` trên phần cứng thật; đổi lại cân bằng được tốc độ lật thẻ và độ sạch màn hình.

## ADR-06 — Pipeline Figma-to-Code khóa hash

- **Bối cảnh:** Vẽ layout 1-bit pixel bằng tay trong C dễ lệch thiết kế và khó lặp lại khi tinh chỉnh UI.
- **Quyết định:** Dùng `tools/figma2ink.py` sinh `*.gen.c`/`*.gen.h` có hash ở dòng 1; `tools/check.py` chặn mọi chỉnh sửa tay lên file sinh, và `tools/render_view.py` dựng ảnh trên PC để đối chiếu với Figma.
- **Đánh đổi:** Muốn đổi layout phải cập nhật từ Figma/snapshot rồi chạy lại generator; đổi lại UI code luôn đồng bộ tuyệt đối với bản thiết kế.

## ADR-07 — Kiến trúc Docs 3 tầng, Drift Gate và trì hoãn cập nhật HTML

- **Bối cảnh:** Tài liệu dễ lệch so với code khi nhiều agent cùng làm việc, trong khi chi phí sửa tay văn xuôi và sơ đồ HTML sau mỗi lần đổi nhỏ lớn hơn chi phí viết code.
- **Quyết định:** Tách 3 tầng nguồn sự thật (`docs/design/*.md` chỉ giữ *Why*/bất biến; header giữ *What*/hằng số; `tools/sync_docs.py` tự sinh bảng tổng hợp). `tools/check.py --diff` bắt lệch khi public boundary đổi; các file sơ đồ `.html` không sửa lẻ tẻ mà tự động đánh dấu vào `docs/generated/visuals-status.md` để cập nhật đồng loạt khi có lệnh.
- **Đánh đổi:** Cần chạy `sync_docs.py --apply` trước khi commit; đổi lại triệt tiêu drift bảng biểu, giảm mạnh chi phí sửa docs và giữ sơ đồ trực quan luôn có trạng thái rõ ràng.
