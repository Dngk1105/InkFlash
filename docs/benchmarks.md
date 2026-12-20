# Mục tiêu chất lượng và số đo thực tế (Benchmarks)

Tổng hợp mục tiêu chất lượng (Quality Goals) và kết quả đo thực tế trên phần cứng **InkFlash** phục vụ tối ưu firmware và trình bày báo cáo.

> Quy ước ghi số liệu (theo `AGENTS.md`): mỗi con số phải ghi rõ trạng thái (`Đọc từ datasheet, chưa đo` / `Đã đo trên <board>, <ngày>`). Không điền số ước đoán.

## 1. Hiệu năng hiển thị và phản hồi

| Chỉ tiêu | Mục tiêu | Cách đo / Công cụ | Kết quả đo thực tế | Trạng thái |
|---|---|---|---|---|
| Thời gian wake từ deep sleep → vẽ xong màn trước đó | Phản hồi gần tức thì, không chớp full refresh | Log timestamp `esp_timer` trong `ink_system` + `ink_display` | - | Chưa đo trên BB0 |
| Thời gian partial refresh (lật thẻ) | Mượt cho thao tác ôn tập liên tục | `ink_display_report_t` (`drf_ms`) + `tools/vision_test/live_tracker.py` | - | Chưa đo trên BB0 |
| Thời gian full cleanup (`cleanup strong`) | Sạch hoàn toàn bóng mờ trước khi ngủ | `ink_display_report_t` | - | Chưa đo trên BB0 |
| Chất lượng hiển thị (độ tương phản, độ nét, ghosting debt) | Không đọng viền xám sau chu trình idle cleanup | `python tools/vision_test/analyze.py -i <img.jpg> --json` | - | Chưa đo trên BB0 |

## 2. Năng lượng và bộ nhớ (ESP32-S3)

| Chỉ tiêu | Mục tiêu | Cách đo / Công cụ | Kết quả đo thực tế | Trạng thái |
|---|---|---|---|---|
| Dòng tiêu thụ deep sleep | Chạy pin nhiều ngày | Đo dòng trên mạch BB0/BB1 (PPK2 / đồng hồ dòng) | - | Chưa đo trên BB0 |
| Kích thước firmware (Flash) | Nằm gọn trong phân vùng `partitions.csv` | `idf.py size` | BB0: `0x700b0` B (`458 798` B image, còn `85%` phân vùng app `0x300000` B); BB1: `0x73460` B (`472 042` B image, còn `85%`); Bootloader: `0x5890` B (`31%` free) | Đã đo từ build ESP-IDF v6.1, 2026-12-21 |
| Sử dụng Internal RAM (tĩnh, DIRAM / RTC SLOW) | Không tràn stack, 0 heap allocation sau boot trong `core/` và `apps/` | `idf.py size` (stack runtime: `uxTaskGetStackHighWaterMark` chưa đo trên board) | BB0 DIRAM: `112 878` / `341 760` B (`33.03%`), BB1 DIRAM: `113 166` / `341 760` B (`33.11%`); RTC SLOW: `324` / `8 192` B (`3.96%`, gồm `288` B `.data` cho RTC slot) | Tĩnh: đã đo từ build ESP-IDF v6.1, 2026-12-21; high-water mark: chưa đo trên BB0 |
| Sử dụng PSRAM (`pixel_state`) | Đủ cho panel 416×240 và mở rộng sau này | `heap_caps_get_free_size(MALLOC_CAP_SPIRAM)` | - | Chưa đo trên BB0 |

## 3. Chất lượng mã nguồn và kiểm thử tự động

| Chỉ tiêu | Công cụ kiểm tra | Trạng thái hiện tại |
|---|---|---|
| Quy ước kiến trúc, cấm API cũ, cấm heap, `Design:` header | `python tools/check.py --diff` | Đạt (`0` lỗi trên `142` file C/C++, kiểm 2026-12-21) |
| Thuật ngữ và comment Doxygen | `python tools/terms.py check` | Đạt (`0` lỗi) |
| Đồng bộ bảng docs tự sinh | `python tools/sync_docs.py --check` | Đạt (`5` file tự sinh khớp code; `1/7` file HTML đang `MARKED`) |
| Host unit test cho toàn bộ `components/core/*` | `ctest --test-dir build-host --output-on-failure` | Đạt (`19/19` test passed, `-Wall -Wextra -Werror -pedantic`) |
