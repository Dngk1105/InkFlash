# Antigravity Orchestrator Runbook — InkFlash MVP (BB0 → BB1)

Tài liệu này dùng để chạy trực tiếp trong **Antigravity (Orchestrator mode)** trên nhánh hiện tại (không rẽ nhánh), với 2 file nằm tại Desktop:

* `C:\Users\PC\Desktop\InkFlash-docs-freeze.zip`
* `C:\Users\PC\Desktop\antigravity-orchestrator-mvp.md`

---

## 1. Master Prompt (Dán thẳng vào Antigravity Orchestrator)

```text
Đọc trực tiếp 2 file trên Desktop và thực hiện ngay trên nhánh hiện tại (KHÔNG tạo nhánh mới, KHÔNG tự commit nếu chưa được tôi cho phép):
1. "C:\Users\PC\Desktop\antigravity-orchestrator-mvp.md"
2. "C:\Users\PC\Desktop\InkFlash-docs-freeze.zip"

TRÌNH TỰ THỰC HIỆN (Orchestrator mode):

Bước 0 — Áp dụng bản freeze trực tiếp lên nhánh hiện tại:
- Giải nén "C:\Users\PC\Desktop\InkFlash-docs-freeze.zip" ra "$env:TEMP\InkFlash-freeze".
- Dùng `robocopy "$env:TEMP\InkFlash-freeze\InkFlash" . /E /XD .git .claude build build-host build-render` để chép đè an toàn (tuyệt đối không xóa .git, .claude, hardware/, build/).
- Chép "C:\Users\PC\Desktop\antigravity-orchestrator-mvp.md" vào "docs\ANTIGRAVITY-ORCHESTRATOR-MVP.md", sau đó xóa thư mục tạm "$env:TEMP\InkFlash-freeze".
- Nạp ESP-IDF v6.1: `. C:\Espressif\tools\Microsoft.v6.1.PowerShell_profile.ps1`
- Chạy `python tools/sync_docs.py --check`, `python tools/check.py --diff`, `python tools/build_all.py`. Nếu `clang-format` báo lệch ở `components/ink_system/ink_system.cpp` thì chạy `clang-format -i components/ink_system/ink_system.cpp` rồi kiểm tra lại.

Bước 1 — Thực thi lần lượt Wave 0 → Wave 4 theo đúng bảng File Ownership, luật C23/C++23 không heap và Exit Criteria trong file này:
- Làm thẳng trên nhánh hiện tại, không tạo nhánh mới.
- Các file `*_sim.html` đã đọc hằng số động từ `docs/generated/ink-constants.js` (tự sinh khi chạy `python tools/sync_docs.py --apply`). Không sửa tay file `.html` trong Wave 0–4; chỉ để `sync_docs.py` tự đánh dấu `MARKED` vào `docs/generated/visuals-status.md` chờ lệnh cập nhật đồng loạt.
- Dừng báo cáo sau mỗi Wave kèm kết quả `python tools/check.py --diff` và `ctest` để tôi duyệt trước khi chạy Wave tiếp theo.
```

---

## 2. Sơ đồ phụ thuộc (Wave DAG) & Phân vùng sở hữu file

```mermaid
flowchart TD
    W0["Wave 0: W0-FIX (Baseline + 3 Runtime Fixes)"] --> W1A["Wave 1A: W1-CORE-LEARN (fsrs + record + study)"]
    W0 --> W1B["Wave 1B: W1-HAL-POWER (ink_hal_power + BB0/BB1 bsp)"]
    W0 --> W1C["Wave 1C: W1-DOCS-TIER1 (Refactor docs/design/*.md)"]
    W1A --> W2A["Wave 2A: W2-STORAGE (LittleFS + Seed Deck)"]
    W1B --> W2B["Wave 2B: W2-SYSTEM-WIRE (Bar + Sleep + Power HAL)"]
    W2A --> W3["Wave 3: W3-APP-FLASHCARD (App + Home + Main)"]
    W2B --> W3
    W1C --> W4["Wave 4: W4-QA-REVIEW (Full Build + Fresh-Context Audit)"]
    W3 --> W4
```

| Wave | Sub-agent ID | Chạy song song? | File Allowlist (được phép sửa) | Cấm chạm |
| --- | --- | --- | --- | --- |
| **Wave 0** | `W0-FIX` | Tuần tự (1) | `components/ink_system/ink_system_apps.cpp`, `components/ink_system/ink_system_sleep.cpp`, `components/ink_display/ink_display_task.c` | `docs/design/`, `*.html` |
| **Wave 1** | `W1-CORE-LEARN` | Song song với 1B, 1C | `components/core/ink_fsrs/**`, `components/core/ink_record/**`, `components/core/ink_study/**` | `ink_system/`, `ink_bsp/`, `docs/design/` |
| **Wave 1** | `W1-HAL-POWER` | Song song với 1A, 1C | `components/ink_hal/include/ink_hal_power.h`, `components/ink_hal/include/ink_hal.h`, `components/ink_bsp/**` | `components/core/`, `docs/design/` |
| **Wave 1** | `W1-DOCS-TIER1` | Song song với 1A, 1B | `docs/design/**/*.md`, Doxygen comment trong `include/*.h*` (không đổi code logic) | `*.c`, `*.cpp`, `*.html`, `docs/generated/` |
| **Wave 2** | `W2-STORAGE` | Song song với 2B | `components/ink_storage/**`, `partitions.csv` (chỉ kiểm tra phân vùng LittleFS) | `ink_system/`, `ink_bsp/` |
| **Wave 2** | `W2-SYSTEM-WIRE` | Song song với 2A | `components/ink_system/ink_system_bar.cpp`, `components/ink_system/ink_system_sleep.cpp`, `components/ink_system/ink_system.cpp`, `components/ink_system/CMakeLists.txt` | `components/core/`, `components/apps/` |
| **Wave 3** | `W3-APP-FLASHCARD` | Tuần tự (1) | `components/apps/ink_app_flashcard/**`, `components/apps/ink_app_home/**`, `main/main.cpp`, `main/CMakeLists.txt` | `ink_bsp/`, `ink_display/`, `*.html` |
| **Wave 4** | `W4-QA-REVIEW` | Tuần tự (1) | Chỉ chạy kiểm thử, đồng bộ `sync_docs.py --apply` và báo cáo review | Không tự ý sửa tính năng mới hay `*.html` |

---

## 3. Đặc tả chi tiết cho từng Sub-agent

### Wave 0 — `W0-FIX`: Chốt baseline & vá 3 lỗi runtime tồn đọng

* **Nhiệm vụ:**
  1. Chạy `python tools/build_all.py` xác nhận toàn bộ repo hiện tại build sạch trên máy Windows ESP-IDF v6.1.
  2. Tại `components/ink_system/ink_system_apps.cpp:271`: gọi `save()` của app hiện tại vào RTC slot trước khi đóng app.
  3. Tại `components/ink_system/ink_system_sleep.cpp:224`: bổ sung timeout hợp lý khi chờ report `POWER_OFF` từ `display task` (hết timeout thì log lỗi và vẫn cho máy ngủ an toàn, tránh treo thức vô hạn).
  4. Tại `components/ink_display/ink_display_task.c:202`: chỉ đặt `power_on = false` khi `power_off` của driver thành công (hoặc đồng bộ lại trạng thái driver khi lỗi).
* **Exit Criteria:** `python tools/check.py --diff` và `python tools/build_all.py` qua 0 lỗi.

### Wave 1A — `W1-CORE-LEARN`: Lõi học thẻ FSRS (C++23, 0 heap, Host-test)

* **Nhiệm vụ:** Dùng `python tools/new.py core <tên> --design docs/design/data-and-sync.md` tạo 3 core module độc lập ESP-IDF:
  1. `components/core/ink_fsrs`: công thức FSRS thuần C++23 (`constexpr`, 0 heap, không exception); input trạng thái thẻ + `Rating` (`Again`/`Hard`/`Good`/`Easy`), output trạng thái mới + `next_interval_days`.
  2. `components/core/ink_record`: định dạng nhị phân cố định (versioned, có CRC32) cho card record và review log theo `docs/design/data-and-sync.md`, `encode`/`decode` trên `std::span`, có `static_assert` kích thước struct.
  3. `components/core/ink_study`: hàng thẻ đến hạn (static pool cố định, 0 heap), nhận port storage và đồng hồ qua C++23 interface + constructor injection; API `due_count()`, `current_card()`, `reveal()`, `rate(Rating)`, `export_snapshot()` / `restore_snapshot()` cho RTC slot.
* **Exit Criteria:** Host test Unity của 3 khối qua `ctest --test-dir build-host --output-on-failure` với `-Wall -Wextra -Werror -pedantic`, `tools/check.py` 0 lỗi.

### Wave 1B — `W1-HAL-POWER`: Giao diện nguồn & cấu hình BB0 / BB1 trong `ink_bsp`

* **Nhiệm vụ:**
  1. Tạo `components/ink_hal/include/ink_hal_power.h` (C23, theo mẫu `ink_hal_button.h` với `operations` + `device`): `read_battery_percent`, `is_vbus_present`, `set_periph_power`.
  2. Trong `components/ink_bsp/` (cô lập `#if BOARD` trong `ink_bsp`):
     * Giữ **BB0** mặc định: nút B = `GPIO46`, `ink_hal_power` trả stub `kBatteryUnknown` / `vbus=true` / `periph_power=no-op`.
     * Bổ sung nhánh **BB1** khớp 100% `docs/hardware/boards/bb1.md`: nút A = `GPIO8`, nút B = `GPIO13` (cả 2 nằm trong `ink_bsp_wake_pin_mask()`), ADC1 `GPIO1` (cầu chia 1 MΩ / 1 MΩ = BAT/2, dùng `esp_adc/adc_oneshot.h`), `GPIO2` dò VBUS (RTC wake), `GPIO14` load switch mức thấp bật `3V3_PERIPH` (**chuyển chân I2C `GPIO17/18` và I2S `GPIO9-12` về hi-Z/mức thấp trước khi kéo `GPIO14` lên cao** theo `bb1.md:92`), và kéo thấp `GPIO48` (`WS2812B`) khi `VBUS == 0`.
* **Exit Criteria:** Build firmware thành công cho cả BB0 và BB1; `python tools/check.py` qua 0 lỗi.

### Wave 1C — `W1-DOCS-TIER1`: Chuẩn hóa `docs/design/*.md` sang Tầng 1

* **Nhiệm vụ:** Thực hiện Pha 1 trong `docs/AGENT-DOCS-MIGRATION.md` theo mẫu `docs/design/wake-session.md` cho `display.md`, `figma-to-code.md`, `input.md`, `code-structure.md`, `app-framework.md`, `app-ui-guide.md`, `ui.md`, `tasks.md`. Không chạm file `.html`.
* **Exit Criteria:** `python tools/terms.py check` và `python tools/check.py --diff` qua 0 lỗi.

### Wave 2A — `W2-STORAGE`: Lưu trữ LittleFS & Seed Deck demo

* **Nhiệm vụ:** Tạo `components/ink_storage` trên LittleFS (ghi atomic tạm → fsync → rename theo `docs/design/data-and-sync.md`), implement port cho `ink_study`, nhúng sẵn 1 deck mẫu (10–15 thẻ có dấu tiếng Việt) tự seed khi phân vùng trống.
* **Exit Criteria:** Build firmware qua, test ghi/đọc lại deck sau reboot trên BB0 không mất dữ liệu.

### Wave 2B — `W2-SYSTEM-WIRE`: Nối `ink_hal_power` vào `ink_system`

* **Nhiệm vụ:** Truyền `ink_hal_power` vào `ink::system::Config`; cập nhật `ink_system_bar.cpp` hiện % pin/VBUS và `ink_system_sleep.cpp` ghi % pin thật vào RTC metadata + gọi `set_periph_power(false)` trước deep sleep.
* **Exit Criteria:** `python tools/build_all.py` qua 0 lỗi.

### Wave 3 — `W3-APP-FLASHCARD`: Ứng dụng Flashcard MVP & nối Home

* **Nhiệm vụ:** Tạo `components/apps/ink_app_flashcard` (`tools/new.py app flashcard --design docs/design/app-framework.md`, C++23, 0 heap, 3 scene `DeckList`/`CardFront`/`CardBack`, lưu RTC slot khi ngủ), đăng ký vào `main/main.cpp`, nối `due_count()` vào `ink_app_home` và `ink_system_sleep`.
* **Exit Criteria:** Chạy trọn luồng Boot → Home → Flashcard → chấm thẻ → deep sleep → wake không chớp về đúng thẻ trên BB0; `sync_docs.py --apply`, `terms.py check`, `check.py --diff`, `build_all.py` qua 0 lỗi.

### Wave 4 — `W4-QA-REVIEW`: Fresh-Context Audit & Chốt báo cáo tiền-BB1

* **Nhiệm vụ:** Review độc lập kiểm tra 0 heap, `IRAM_ATTR`/ISR, RTC `static_assert`, trình tự hạ I2C/I2S trước khi cắt `3V3_PERIPH` trên BB1; đo số liệu thực tế trên BB0 điền vào `docs/benchmarks.md`; báo cáo danh sách file `.html` đang `MARKED` trong `docs/generated/visuals-status.md`.

---

## 4. Cơ chế HTML động & Cập nhật đồng loạt khi có lệnh (Wave 5)

* Toàn bộ **6 file simulator cốt lõi (`components/core/*/test/*_sim.html`)** đã được nối trực tiếp vào `docs/generated/ink-constants.js` (`window.INK_CONSTANTS`, có fallback an toàn khi mở lẻ bằng `file://`). Mọi thay đổi hằng số/enum trong header C/C++ sẽ tự đồng bộ sang HTML ngay khi chạy `python tools/sync_docs.py --apply` mà không cần sửa tay file `.html`.
* Khi logic hoặc sơ đồ kiến trúc thay đổi cần cập nhật cấu trúc HTML, chỉ cần ra lệnh cập nhật đồng loạt các file `MARKED` trong `docs/generated/visuals-status.md`, sau đó chốt baseline:

  ```powershell
  python tools/sync_docs.py --mark-visuals-reviewed
  python tools/check.py --diff
  ```