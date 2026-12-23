# Kiến trúc tổng thể

Máy dùng deep sleep gần như cả ngày. Trên ESP32-S3, mỗi lần wake là một lần boot lại từ đầu, nên firmware chạy theo
**wake session**: boot → restore state → dùng → save → deep sleep.

## Các component hiện có

Bảng dưới được sinh tự động từ `components/**/CMakeLists.txt` và `include/` bởi `python tools/sync_docs.py --apply`. Không sửa tay giữa hai thẻ `AUTO`.

<!-- BEGIN:AUTO:MODULES -->
| Component | Nhóm | Ngôn ngữ | Host test | Phụ thuộc | Design |
|---|---|---|---|---|---|
| `ink_app_flashcard` | app | C++23 | - | `ink_system`; priv: `ink_display`, `ink_fsrs`, `ink_kit`, `ink_platform`, `ink_record`, `ink_settings`, `ink_study`, `ink_ui` | [app-framework.md](design/app-framework.md) |
| `ink_app_foundations` | app | C++23 | - | `ink_system`; priv: `ink_display`, `ink_kit`, `ink_platform`, `ink_ui` | [figma-to-code.md](design/figma-to-code.md) |
| `ink_app_home` | app | C++23 | - | `ink_system`; priv: `ink_display`, `ink_kit`, `ink_platform`, `ink_settings`, `ink_study`, `ink_ui` | [app-framework.md](design/app-framework.md) |
| `ink_app_settings` | app | C++23 | - | `ink_system`; priv: `ink_display`, `ink_keymap`, `ink_kit`, `ink_platform`, `ink_settings`, `ink_study`, `ink_ui` | [app-framework.md](design/app-framework.md) |
| `ink_diag` | shell | C23 | - | `freertos`, `esp_common`; priv: `console`, `heap`, `log` | [tasks.md](design/tasks.md) |
| `ink_display` | shell | C23 | - | `ink_hal`, `ink_display_policy`, `ink_display_profile`; priv: `ink_frame_slots`, `ink_platform`, `freertos`, `esp_timer`, `heap` | [display.md](design/display/display.md) |
| `ink_input` | shell | C23 | - | `ink_gesture`, `ink_hal`; priv: `ink_platform` | [input.md](design/input/input.md) |
| `ink_platform` | shell | C23 | - | priv: `esp_timer`, `esp_hw_support`, `esp_rom`, `esp_driver_gpio`, `freertos`, `log` | [tasks.md](design/tasks.md) |
| `ink_storage` | shell | C++23 | - | `ink_record`, `ink_settings`, `ink_study`; priv: `joltwallet__littlefs`, `esp_partition` | [data-and-sync.md](design/data-and-sync.md) |
| `ink_system` | shell | C++23 | - | `ink_hal`, `ink_display`, `ink_keymap`, `ink_kit`, `ink_scene`, `ink_ui`; priv: `freertos`, `ink_bar`, `ink_diag`, `ink_input`, `ink_platform`, `ink_session`, `ink_settings` | [tasks.md](design/tasks.md), [app-framework.md](design/app-framework.md) |
| `ink_bar` | core | C++23 | Có | `ink_gesture`, `ink_kit` | [app-framework.md](design/app-framework.md) |
| `ink_display_policy` | core | C++23 | Có | - | [display.md](design/display/display.md) |
| `ink_display_profile` | core | C++23 | Có | `ink_display_policy` | [display.md](design/display/display.md) |
| `ink_frame_slots` | core | C++23 | Có | - | [display.md](design/display/display.md) |
| `ink_fsrs` | core | C++23 | Có | - | [data-and-sync.md](design/data-and-sync.md) |
| `ink_gesture` | core | C++23 | Có | - | [input.md](design/input/input.md) |
| `ink_keymap` | core | C++23 | Có | `ink_gesture` | [input.md](design/input/input.md) |
| `ink_kit` | core | C++23 | Có | `ink_gesture`, `ink_ui` | [figma-to-code.md](design/figma-to-code.md) |
| `ink_record` | core | C++23 | Có | `ink_fsrs` | [data-and-sync.md](design/data-and-sync.md) |
| `ink_scene` | core | C++23 | Có | `ink_keymap` | [app-framework.md](design/app-framework.md) |
| `ink_session` | core | C++23 | Có | - | [wake-session.md](design/wake-session.md) |
| `ink_settings` | core | C++23 | Có | `ink_keymap`, `ink_record` | [app-framework.md](design/app-framework.md) |
| `ink_study` | core | C++23 | Có | `ink_fsrs`, `ink_record` | [data-and-sync.md](design/data-and-sync.md) |
| `ink_ui` | core | C++23 | Có | `ink_display_policy`, `ink_u8g2` | [ui.md](design/ui.md) |
| `ink_u8g2` | wrapper | C23 | - | - | [ui.md](design/ui.md) |
| `ink_hal` | hal | C23 (header) | - | `esp_common`, `ink_display_policy` | [hardware-variants.md](design/hardware-variants.md), [input.md](design/input/input.md), [display.md](design/display/display.md) |
| `ink_drv_gpio_button` | driver | C23 | - | `ink_hal`, `esp_driver_gpio` | [input.md](design/input/input.md) |
| `ink_drv_uc8253` | driver | C23 | - | `ink_hal`, `esp_driver_gpio`, `esp_driver_spi`, `freertos`; priv: `esp_timer` | [display.md](design/display/display.md) |
| `ink_bsp` | bsp | C23 | - | `ink_hal`; priv: `ink_drv_gpio_button`, `ink_drv_uc8253`, `esp_driver_gpio`, `esp_driver_spi`, `esp_adc` | [hardware-variants.md](design/hardware-variants.md) |
<!-- END:AUTO:MODULES -->

## Ngôn ngữ, bộ nhớ và DI

| Khía cạnh | Quy ước | Phạm vi |
|---|---|---|
| C23 (`-std=c23`) | Giữ C23 ở tầng gần phần cứng và mã sinh | `hal/`, `drivers/`, `bsp/`, `platform/`, `u8g2/`, `display/`, `input/`, view Figma (`*.gen.c`, `*.gen.h` có `extern "C"`) |
| C++23 (`-fno-exceptions -fno-rtti`; `-std=c++23` cho `core/`, `-std=gnu++23` cho phần còn lại) | Chuyển logic, hệ thống và app sang C++23 không exception, không RTTI | `components/core/`, `components/ink_system/`, `components/apps/` |
| Bộ nhớ | Không cấp phát heap sau boot; cấm `malloc`/`free`/`new`/`delete` và STL cấp phát heap (`<vector>`, `<string>`, `<map>`, `<unordered_map>`, `<memory>` heap). Dùng RAII (`FrameLease`), static pool và `<expected>` (`std::expected`), `std::to_underlying`, `std::array`/`std::span`/`std::optional`/`std::string_view`. `third_party/etl` chỉ nạp khi `study/` hoặc `storage/` cần | `core/`, `apps/` |
| DI | C++23 interface + constructor injection cho port; link-time DI cho dịch vụ một thực thể (`storage`, đồng hồ); `ink::Services` cho dữ liệu nhiều app dùng chung; giữ C `operations` + `device` cho HAL đa thực thể (`ink_hal_button`) | Từng tầng tương ứng |

## Task

| Task | Việc |
|---|---|
| Main task | Giữ toàn bộ state |
| Display task | Owner duy nhất của panel; chỉ vẽ frame mới nhất |
| Helper task | Chỉ tạo cho việc chặn lâu |

## Hai luồng chính

**Lật thẻ:** interrupt nút → main queue → `input` gọi `gesture` ra gesture → `keymap` ra command → app đổi
scene, vẽ canvas → submit frame cho display task → `display` chọn preset theo intent của frame → driver vẽ. Khi idle,
`display` chạy cleanup edge, cleanup light, rồi tắt analog power.

**Ngủ và wake:** hết giờ chờ hoặc chọn Ngủ trong Home → `session` ra lệnh save → mỗi module ghi snapshot vào RTC slot
của mình → vẽ background frame (còn debt thì cleanup strong luôn), tắt analog power → deep sleep. Bấm nút → boot → đọc
snapshot → `display` coi background frame là shown frame → vẽ cả panel ra đúng màn trước bằng preset của intent, không
chớp.

## Gặp vấn đề thì đọc file nào

Mỗi file tự đứng được; chỉ mở file khớp với vấn đề.

| Gặp vấn đề | Đọc |
|---|---|
| Sản phẩm cần làm gì, tính năng có trong phạm vi không | [requirements.md](requirements.md) |
| Mục tiêu chất lượng và số đo phần cứng thực tế trên BB0 | [benchmarks.md](benchmarks.md) |
| Tra nhanh public header, danh sách `TODO`/`REVIEW`/`WARN`, trạng thái đánh dấu sơ đồ HTML | [generated/api-index.md](generated/api-index.md), [generated/status.md](generated/status.md), [generated/visuals-status.md](generated/visuals-status.md) |
| Module này có được gọi module kia không; logic dính FreeRTOS nên khó test; muốn thêm biến toàn cục; một thông tin nằm hai nơi; định làm sẵn cho tính năng chưa có | [design/principles.md](design/principles.md) |
| Main task bận lâu, muốn tạo task mới, race condition, stack để RAM nội hay PSRAM | [design/tasks.md](design/tasks.md) |
| Nút, gesture, A+B, double press, IMU, lần bấm đánh thức, gán gesture → chức năng | [design/input/input.md](design/input/input.md) |
| Đi ngủ, wake không về đúng chỗ, snapshot, RTC memory | [design/wake-session.md](design/wake-session.md) |
| Panel vẽ chậm, chớp, ghosting, viền xám, intent của app, hợp đồng giữa app và display, đổi panel hoặc controller, cleanup khi idle, đổi waveform (profile, LUT), viết hoặc sửa driver panel, đo tốc độ vẽ | [design/display/display.md](design/display/display.md) |
| App vẽ chữ, hình, bố cục lên frame; chữ không xuống dòng; đổi font; vẽ sai chiều; đổi thư viện vẽ; thêm pixel format | [design/ui.md](design/ui.md) |
| Thêm app, scene, Home, `BACK`, Settings, dữ liệu dùng chung giữa các app | [design/app-framework.md](design/app-framework.md) |
| Chuyển màn từ Figma sang code, `ink_kit`, view, tên layer, ảnh chuẩn, luật kiểm thiết kế | [design/figma-to-code.md](design/figma-to-code.md) |
| Cấu hình Figma cho pixel: font, grid, constraints, màu, icon | [design/figma-setup.md](design/figma-setup.md) |
| Thiết kế màn, bố cục, chọn intent và flag khi viết app, màn chớp hoặc còn bóng mờ vì cách app vẽ | [design/app-ui-guide.md](design/app-ui-guide.md) |
| Mất dữ liệu khi mất điện, đổi định dạng file, nâng cấp dữ liệu, đồng bộ trùng hoặc thiếu | [design/data-and-sync.md](design/data-and-sync.md) |
| Thêm board, đổi chân GPIO, đổi linh kiện, muốn viết `#if BOARD` | [design/hardware-variants.md](design/hardware-variants.md) |
| Tạo module mới, đặt tên, repo xếp thế nào, mã lỗi, template, `tools/check.py` báo lỗi | [design/code-structure.md](design/code-structure.md) |
| Viết code gọi ESP-IDF, không chắc API còn dùng được ở v6.1, build báo deprecated | [design/esp-idf-api.md](design/esp-idf-api.md) |
| Thông số, chân, lệnh của một linh kiện; board dùng linh kiện nào, đấu chân nào | [hardware/index.md](hardware/index.md), rồi chỉ mở file cần |
| Thuật ngữ, đổi tên identifier | [glossary.yaml](glossary.yaml) |
| Viết hoặc sửa docs (mô hình 3 tầng, drift gate) | [writing-docs.md](writing-docs.md) |
| Viết comment trong code, comment có cần không, comment lệch code | [writing-comments.md](writing-comments.md) |
| Làm visualize, file mô phỏng chạy trên trình duyệt, mô phỏng lệch code C | [writing-visualizations.md](writing-visualizations.md) |
