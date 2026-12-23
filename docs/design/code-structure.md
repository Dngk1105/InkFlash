# Cấu trúc code

## Vấn đề

Code do cả người làm và AI viết. Không có cấu trúc chung thì mỗi lần viết một kiểu: tên lộn xộn, module gọi chéo nhau,
logic dính FreeRTOS khó test trên PC, và code dần lệch khỏi thiết kế.

## Cách xử lý

### Bố cục repo

Danh sách component thực tế, ngôn ngữ, host test và phụ thuộc được sinh tự động trong bảng ở `docs/architecture.md`
(không chép lặp tại đây).

```text
CMakeLists.txt             project firmware
cmake/ink.cmake            hàm CMake chung: ink_core_component, cờ build
main/                      app_main: chỉ lắp các khối với nhau, không có logic (C++23)
components/
  core/                    core module C++23 thuần logic, không include ESP-IDF; có API C khi phía C gọi
  ink_system/              shell module điều phối chính (C++23)
  ink_display/ ink_input/ ink_storage/ ink_platform/   shell module (C23; storage có thể dùng C++23)
  ink_u8g2/                component bọc thư viện U8g2 (C23)
  ink_hal/                 interface phần cứng (C23)
  ink_bsp/                 pin map theo board (C23)
  drivers/ink_drv_<chip>/  driver linh kiện (C23)
  apps/ink_app_<tên>/      app C++23; views/ chứa view C23 sinh từ Figma (*.gen.c, *.gen.h)
design/figma/              thiết kế kéo từ Figma, trạng thái mẫu và ảnh chuẩn của mọi màn
third_party/               mã nguồn ngoài dạng git submodule; tools/check.py không quét
templates/                 project ESP-IDF riêng chứa khối mẫu (C23 và C++23), build độc lập
test/
  host/                    project CMake build core module bằng gcc và g++ trên PC
  sim/                     firmware thật chạy trên PC với nút, panel, đồng hồ giả; test theo luồng người dùng
  vectors/                 test vector dùng chung mọi nền tảng
tools/                     script tự động hoá (danh sách đầy đủ tại tools/README.md)
```

Tên thư mục của component chính là tên component (luật của ESP-IDF), nên luôn mang tiền tố `ink_`.

### Đặt tên

| Loại | Quy tắc C23 | Quy tắc C++23 (`core/`, `ink_system/`, `apps/`) | Ví dụ |
|---|---|---|---|
| Component | Tiền tố `ink_` | Tiền tố `ink_` | `ink_display`, `ink_hal` |
| File và namespace | `.c`, `.h` | `.cpp`, `.hpp`, namespace `ink` (hoặc `ink::<khối>`) | `ink_cpp_example.hpp`, `ink::Example` |
| Kiểu dữ liệu / class | `ink_<khối>_<tên>_t` | PascalCase trong `ink`; symbol C dùng `ink_<khối>_<tên>_t` | `ink_gesture_event_t`, `FrameLease` |
| Hàm public / method | `ink_<khối>_<động từ>` | Method hoặc hàm trong `ink`; xuất sang C dùng `extern "C"` và `ink_` | `ink::app_home()` |
| Hàm, biến nội bộ | `static`, không tiền tố; biến bắt đầu `s_` | `private` hoặc anonymous namespace trong `.cpp` | `choose_mode`, `s_state` |
| Hàm nội bộ dùng chung trong component | `<khối>_<động từ>` trong `<component>_internal.h` (ngoài `include/`) | `<component>_internal.hpp` hoặc `.h` cạnh `.cpp` (ngoài `include/`) | `ink_input_internal.h` |
| Header chỉ có kiểu dùng chung nhiều tầng | `<tiền tố>_types.h` trong core module thấp nhất, có `extern "C"` guard, không include IDF | Include từ cả C23 và C++23 | `ink_display_types.h`, `ink_gesture_types.h` |
| Mọi tên | Đủ từ, không viết tắt (trừ đơn vị, chỉ số `i`, tên quen như `TAG`, `ISR`, `GPIO`, `u32`, tên chân datasheet) | Giống C23 | `button`, `config`, `message` |

Component dài tách file theo nơi code chạy, không theo kích thước (ví dụ `ink_input.c` giữ state trên main task,
`ink_input_log.c` thuần log không state).

### Viết code dễ đọc

| Luật | Áp dụng |
|---|---|
| Hàm cấp trên đọc như danh sách bước (mỗi bước là một lời gọi có tên) | Code mới và `ink_display`; code cũ sửa khi đụng tới |
| State và quyết định nằm trong core module có host test; shell module chỉ giữ lock, task, queue | Mọi module |
| Điều kiện dài đặt tên bằng biến `bool` | Mọi khối |
| Driver không viết byte lệnh trần trong luồng chính; đặt hàm/hằng theo datasheet kèm comment mã lệnh | Driver |
| Khối khởi tạo nhiều dòng đặt sau dòng trống; struct lồng nhau khởi tạo biến con trước | Tránh `.clang-format` thụt lề sâu |

### Luật phụ thuộc và cách ép

| Luật | Cách ép |
|---|---|
| `core/` không dùng ESP-IDF | Host test biên dịch bằng `gcc` (C23) và `g++` (C++23) trên PC; include IDF là lỗi build |
| Mã nguồn ngoài chỉ đi qua component bọc | Component bọc gọi `ink_third_party_component(...)`, khối khác chỉ include header `ink_<tên>.h` |
| App không gọi app khác, `storage` hay `hal` | `tools/check.py` báo lỗi khi CMake của app khai báo các khối này |
| Chỉ `bsp` biết chân GPIO | Pin map nằm trong `ink_bsp`, không công khai |
| Caller giữ struct state nhưng không chạm field nội bộ | C23 gom field vào struct `priv` (`tools/check.py` chặn `.priv`/`->priv` ngoài owner); C++23 dùng `private` |
| Cấm cấp phát heap sau boot trong `core/` và `apps/` | Cấm `malloc`/`free`/`new`/`delete` và STL cấp phát heap; dùng RAII, static pool, `std::expected`, `std::array`/`std::span`/`std::optional`/`std::string_view` |
| Định dạng code | `.clang-format` |

Luật build đặt tập trung trong `cmake/ink.cmake` (`ink_core_component(...)` tự chặn IDF, ép chuẩn và đăng ký host test);
CMake từng module chỉ gọi hàm chung.

### Firmware giả lập (`test/sim/`)

Host test chỉ phủ core module. `test/sim/` biên dịch cả `main`, `ink_system`, `ink_input`, `ink_storage` và các app bằng gcc; phần giả chỉ là
ESP-IDF, `ink_display`, `ink_platform` và `ink_bsp`. Mỗi lần chạy là một lần boot, nhận kịch bản bấm nút, in từng frame và ghi lại panel.
Deep sleep kết thúc chương trình và giữ RTC memory trong thư mục, nên lần chạy sau là lần wake.

Sim bắt được lỗi luồng, lỗi lưu và lỗi vẽ thừa. Sim không thay được board: waveform, ghosting, stack và thời gian ghi flash vẫn phải đo
trên máy thật.

### Giao tiếp giữa các tầng

| Giữa | Cơ chế | Ví dụ |
|---|---|---|
| Shell module ↔ core module | Event vào, action ra hoặc method C++23 | `session` nhận hết giờ chờ, trả lưu snapshot và ngủ |
| `core/` ↔ dịch vụ ngoài | C++23 interface + constructor injection (port) hoặc link-time DI (dịch vụ đơn) | Host test cắm đồng hồ giả |
| `display`, `input` ↔ driver | C23 `operations` + `device` (`capabilities`, đa thực thể) | Driver màn cung cấp `draw`, `power_off`, `read_temperature` |
| `apps/` (C++23) ↔ view Figma (C23) | `.gen.h` có `#ifdef __cplusplus extern "C"` guard | Scene C++23 gọi `<view>_draw()` |
| ISR, helper task → main task | Main queue | ISR nút post edge vào main queue |

### Chuẩn C23 và C++23

- **C23 (`-std=c23`):** dùng cho `ink_hal/`, `drivers/`, `ink_bsp/`, `ink_platform/`, `ink_u8g2/`, `ink_display/`,
  `ink_input/` và view Figma (`*.gen.c`). Host test biên dịch với `-std=c23 -pedantic`.
- **C++23 (`-fno-exceptions -fno-rtti`):** dùng cho `components/core/`, `components/ink_system/`, `components/apps/` và
  `main/`. `core/` biên dịch bằng `-std=c++23 -Wall -Wextra -Werror -pedantic`; các thư mục dùng macro ESP-IDF dùng
  `-std=gnu++23` nhưng vẫn cấm cú pháp ngoài chuẩn (như array designator `[X] = ...`).

Core module có caller viết bằng C giữ thêm facade C (`.h`, hàm `extern "C"`). Khi cần lưu object C++23 trong struct của
caller C (như `ink_gesture_state_t` tại `ink_gesture.h`), facade kiểm `trivially copyable`, cỡ và align bằng
`static_assert`, sao chép bằng phép gán (không dùng placement `new`).

App và scene là class có hàm `virtual` (`ink::App`, `ink::SceneOf<State>`), khai báo `constinit` với constructor
`constexpr` để dựng lúc biên dịch: không chạy static constructor lúc boot, vtable nằm trong flash.

- **Nên dùng ở C23:** `nullptr`, `bool`/`true`/`false`, `[[nodiscard]]`, enum có kiểu nền (`enum : uint8_t`) cho dữ
  liệu lưu flash/RTC memory.
- **Nên dùng ở C++23:** RAII trên stack (`FrameLease`), static pool, STL không heap (`std::expected`,
  `std::to_underlying`, `std::array`, `std::span`, `std::optional`, `std::string_view`), `[[nodiscard]]`,
  `enum class : uint8_t`.

### Mã lỗi

Core module không include `esp_err.h` và không dùng C++ exception; mỗi module định nghĩa enum lỗi riêng (hoặc dùng
`std::expected`/`std::optional`/`bool`). Shell module ánh xạ sang `esp_err_t` ở ranh giới trên.

### Template

Tạo khối mới luôn bắt đầu từ `python tools/new.py <loại> <tên>` (`core`, `core_cpp`, `shell`, `driver`, `app`), không
tự viết từ đầu. Các mẫu nằm tại `templates/components/`: `ink_example/` (core C23 + host test), `ink_cpp_example/`
(core C++23 + host test), `ink_example_shell/`, `ink_drv_example/` (kèm `ink_hal_example`), `ink_app_example/` và
`ink_periph_examples/` (mẫu API ESP-IDF v6.1). `tools/build_all.py` build cả `templates/` để ngăn mẫu bị cũ.

### Dòng `Design:`

Dòng đầu mỗi file code ghi `/* Design: docs/design/<file>.md */` (hoặc `# Design: ...` cho Python). Đổi file thiết kế
hoặc public header thì lần ngược chính xác các file cần xem lại.

### Công cụ đồng bộ và kiểm tra

Trước khi commit chạy một lệnh: `pre-commit run --all-files`. Lệnh này gọi `tools/check.py --diff`, `clang-tidy`, host
test hai lượt (GCC, rồi Clang với sanitizer), so mọi màn với ảnh chuẩn (`tools/figma2ink.py verify`) và chạy các luồng người dùng trên
firmware giả lập (`test/sim/test_sim.py`). `tools/build_all.py` thêm phần chậm: build firmware, stack frame, DIRAM.

Kết quả `clang-tidy` và stack frame được so với danh sách lỗi cũ `tools/gate_debt.json`. Lỗi có trong danh sách được bỏ
qua, lỗi mới bị chặn. Danh sách chỉ được ngắn đi, nên không phải sửa hết code cũ một lượt mà code mới vẫn đúng luật.

Chi tiết tham số xem `tools/README.md`. Ba công cụ phải chạy qua trước khi báo xong:

1. **`tools/sync_docs.py`:** tự sinh bảng component trong `docs/architecture.md` và các bảng `docs/generated/*.md`,
   đồng thời đánh dấu `MARKED` các file `.html` bị ảnh hưởng trong `docs/generated/visuals-status.md`. Dùng `--apply` để
   ghi, `--check` để kiểm mà không sửa, `--mark-visuals-reviewed` sau khi cập nhật đồng loạt `.html`.
2. **`tools/terms.py check`:** kiểm tra thuật ngữ trong docs và code theo `docs/glossary.yaml` (cấm từ trong `avoid`).
3. **`tools/check.py`:** chạy trước khi commit; hỗ trợ `--diff` (drift gate), `--staged`, `--strict-diff`, `--no-format`.

| Nhóm kiểm tra của `tools/check.py` | Nội dung |
|---|---|
| Tên hàm, file và view | Đúng quy tắc đặt tên; view khớp tiền tố `<app>_` và SHA-256 hash |
| File bắt buộc | Module có đủ file theo template (core module có host test) |
| `#if BOARD` | Chỉ xuất hiện trong `ink_bsp/` |
| Định dạng | Đúng `.clang-format` |
| Dòng `Design:` và link nội bộ | Dòng `Design:` tồn tại; mọi link markdown trong `docs/` trỏ tới file có thật |
| API và bộ nhớ cấm | Cấm API ESP-IDF cũ/Arduino; `core/` và `apps/` cấm heap (`malloc`/`free`/`new`/`delete`, STL heap) |
| `priv` | Truy cập `.priv` / `->priv` chỉ nằm trong thư mục của owner |
| Đồng bộ docs và drift gate | Kiểm bảng `AUTO`/`docs/generated/` khớp code; `--diff` báo đúng các file `Design:` chịu ảnh hưởng khi thay đổi public boundary |
