# Cấu trúc code

## Vấn đề

Code do cả người làm và AI viết. Không có cấu trúc chung thì mỗi lần viết một kiểu: tên lộn xộn, module gọi chéo nhau,
logic dính FreeRTOS nên không test được trên PC, và code dần lệch khỏi thiết kế mà không ai biết.

## Cách xử lý

### Repo

```text
CMakeLists.txt         project firmware
cmake/ink.cmake        hàm CMake chung: ink_core_component, cờ build
main/                  app_main: chỉ lắp các khối với nhau, không có logic; C++23
components/
  core/                thuần logic C++23 (không exception/RTTI/heap), không include gì của ESP-IDF; module có C gọi giữ thêm header API C
    ink_session/ ink_gesture/ ink_keymap/ ink_scene/ ink_bar/ ink_study/ ink_fsrs/ ink_record/ ink_ui/ ink_display_policy/ ink_display_profile/ ink_frame_slots/
  ink_system/          C++23 (đích)
  ink_display/ ink_input/ ink_storage/ ink_platform/   C23 (trừ storage có thể dùng C++23)
  ink_u8g2/            component bọc thư viện U8g2 (C23)
  ink_hal/             interface phần cứng (C23)
  ink_bsp/             pin map theo board (C23)
  drivers/ink_drv_<chip>/   C23
  apps/ink_app_<tên>/  C++23 (đích)
    views/             view C sinh từ Figma (*.gen.c, *.gen.h có extern "C" guard, *.sample.json); không sửa tay
third_party/           mã nguồn ngoài, mỗi thư viện một git submodule; tools/check.py không quét
  u8g2/
templates/             project ESP-IDF riêng chứa khối mẫu (C23 và C++23), build được
test/
  host/                project CMake build core module bằng gcc và g++ trên PC
  vectors/             test vector dùng chung mọi nền tảng
tools/                 new.py, check.py, build_all.py, profile_gen.py (sinh danh sách profile waveform),
                       u8g2_font.py (chép một font của U8g2 ra file .c), u8g2_font_ttf.py (sinh font từ TTF pixel), figma2ink.py (sinh view từ Figma),
                       render_view.py (host renderer vẽ view ra ảnh)
```

Tên thư mục của component chính là tên component (luật của ESP-IDF), nên thư mục cũng mang tiền tố `ink_`.

### Đặt tên

| Loại | Quy tắc C23 | Quy tắc C++23 (`core/`, `ink_system/`, `apps/`) | Ví dụ |
|---|---|---|---|
| Component | Tiền tố `ink_` | Tiền tố `ink_` | `ink_display`, `ink_hal` |
| File và namespace | `.c`, `.h` | `.cpp`, `.hpp`, namespace `ink` (hoặc `ink::<khối>`) | `ink_cpp_example.hpp`, `ink::Example` |
| Kiểu dữ liệu / class | `ink_<khối>_<tên>_t` | PascalCase trong namespace `ink`; symbol C dùng `ink_<khối>_<tên>_t` | `ink_gesture_event_t`, `FrameLease` |
| Hàm public / method | `ink_<khối>_<động từ>` | Method trong class hoặc hàm trong `ink`; symbol xuất sang C dùng `extern "C"` và tiền tố `ink_` | `ink_study_next_card`, `ink::app_home()` |
| Hàm, biến nội bộ | `static`, không tiền tố; biến bắt đầu `s_` | `private` của class hoặc anonymous namespace trong `.cpp` | `choose_mode`, `s_state` |
| Hàm nội bộ dùng chung trong component | `<khối>_<động từ>`, khai báo trong `<component>_internal.h` đặt cạnh `.c` (ngoài `include/`) | `<component>_internal.hpp` hoặc `.h` đặt cạnh `.cpp` (ngoài `include/`) | `input_log_gestures` trong `ink_input_internal.h` |
| Header chỉ có kiểu dùng chung nhiều tầng | `<tiền tố>_types.h` trong core module thấp nhất; có `#ifdef __cplusplus extern "C"` guard, không có hàm, không include ESP-IDF | Include được từ cả C23 và C++23 | `ink_display_types.h`, `ink_gesture_types.h` |
| Mọi tên | Viết đủ từ, không viết tắt. Được giữ: đơn vị (`ms`, `mv`), chỉ số vòng lặp `i`, tên quen (`argc`, `argv`, `TAG`, `ISR`, `GPIO`, `u32`), tên chân theo datasheet (`sda`, `scl`, `mosi`, `cs`, `bclk`) | Giống C23 | `button`, `config`, `message`, không `btn`, `cfg`, `msg` |

Tiền tố `ink_` tránh trùng tên với component của ESP-IDF (IDF đã có `hal`, `esp_system`...).

Component dài thì tách file theo nơi code chạy, không theo kích thước. Ví dụ `ink_input`: `ink_input.c` giữ state
và chạy trên main task, `ink_input_log.c` là hàm thuần không giữ trạng thái. Biến trạng thái vẫn `static` trong một file, file khác muốn đọc hay đổi thì gọi hàm.

### Viết code dễ đọc

Ví dụ: `refresh` trong `ink_drv_uc8253.c` đọc như danh sách bước: vào window, chọn nhiệt độ, bật nguồn, quét,
đổi vai hai vùng RAM. Mỗi bước là một lời gọi hàm có tên; muốn xem chi tiết thì mở hàm đó.

| Luật | Áp dụng |
|---|---|
| Hàm cấp trên đọc như danh sách bước; mỗi hàm khoảng 30 dòng trở xuống, không cứng | Code mới và `ink_display`; code cũ sửa khi đụng tới |
| State và quyết định nằm trong core module có host test; shell module chỉ giữ lock, task, queue | Mọi module |
| Điều kiện dài thì đặt tên bằng biến `bool` (ví dụ `other_fresh`, `held` trong `ink_gesture.cpp`) | Mọi khối |
| Driver không viết byte lệnh trần trong luồng chính: mỗi chuỗi lệnh gửi controller là một hàm hoặc hằng có tên theo datasheet, comment ghi mã lệnh | Driver |
| `if (...) { return ...; }` một dòng dùng cho điều kiện thoát sớm ở đầu hàm; giữa hàm viết khối nhiều dòng | Hướng dẫn, không kiểm |

`.clang-format` căn thẳng dấu `=` của các dòng liền nhau, nên có hai chỗ cần viết khác để khỏi bị thụt lề sâu:

- Khối khởi tạo nhiều dòng (`x = {` hay `x = (type){`) đặt sau một dòng trống, để `=` của nó không căn theo dòng trên.
- Struct lồng nhau: khởi tạo struct con thành biến riêng trước, rồi gán vào struct ngoài
  (ví dụ `capabilities` trong `ink_drv_uc8253_init`).

### Luật phụ thuộc và cách ép

| Luật | Cách ép |
|---|---|
| Khối trong `core/` không dùng ESP-IDF | Host test biên dịch chúng bằng `gcc` (C23) và `g++` (C++23) trên PC; include header IDF là lỗi build |
| Mã nguồn ngoài chỉ vào firmware qua một component bọc | Component bọc gọi `ink_third_party_component(...)`: liệt kê từng file được biên dịch, không áp `-pedantic` cho mã ngoài; khối khác include header `ink_<tên>.h` của component bọc |
| App không gọi `storage` hay `hal` | CMake của app không khai báo hai khối này; include là lỗi build |
| Chỉ `bsp` biết chân GPIO | Pin map nằm trong component `bsp`, không công khai |
| Caller giữ struct state của core module nhưng không đụng field bên trong | Ở C23, field nội bộ gom trong struct con `priv` (`tools/check.py` báo lỗi khi `.priv` hoặc `->priv` xuất hiện ngoài thư mục core module); ở C++23, dùng `private` của class |
| Không cấp phát heap sau boot trong `core/` và `apps/` | Cấm `malloc`/`free`/`new`/`delete` và STL cấp phát heap (`<vector>`, `<string>`, `<map>`, `<unordered_map>`, `<memory>` heap); dùng RAII, static pool và `<expected>` (`std::expected`), `std::to_underlying`, `std::array`/`std::span`/`std::optional`/`std::string_view` |
| Định dạng code | `.clang-format` |

Mỗi luật viết một lần trong hàm CMake chung (ví dụ `ink_core_component(...)` tự chặn IDF, ép cờ C23/C++23 và tự đưa khối vào host test). CMake của từng khối chỉ gọi hàm đó, không chép lại luật.

### Các khối nói chuyện bằng gì

| Giữa | Kiểu | Ví dụ |
|---|---|---|
| Shell module ↔ core module | Event vào, action ra (struct) hoặc method C++23 | `session` nhận "hết giờ chờ", trả "lưu snapshot", "ngủ" |
| `core/` ↔ dịch vụ ngoài (storage, đồng hồ) | C++23 interface + constructor injection cho port; link-time DI cho dịch vụ một thực thể | Trên PC cắm file thử, đồng hồ giả |
| `display`, `input` ↔ driver | Giữ C23 `operations` + `device` (`capabilities`, đa thực thể như `ink_hal_button`) | Driver màn điền `draw`, `power_off`, `read_temperature` |
| `apps/` (C++23) ↔ view Figma (C23) | `.gen.h` có `#ifdef __cplusplus extern "C"` guard | Scene C++23 gọi `<view>_draw()` |
| ISR, helper task → main task | Main queue | ISR của nút post edge "nút B nhả lúc t" |

### Chuẩn C23 và C++23

- **C23 (`-std=c23`):** giữ ở `ink_hal/`, `drivers/`, `ink_bsp/`, `ink_platform/`, `ink_u8g2/`, `ink_display/`, `ink_input/` và view sinh từ Figma (`*.gen.c`). Trên máy, ESP-IDF v6.1 biên dịch bằng `gnu23` (mặc định). Host test biên dịch khối C trong `core/` bằng `-std=c23 -pedantic`, nên không dùng phần mở rộng GNU.
- **C++23 (`-fno-exceptions -fno-rtti`):** dùng cho `components/core/`, `components/ink_system/`, `components/apps/` và `main/`. `core/` biên dịch bằng `-std=c++23`; `ink_system/`, `apps/` và `main/` bằng `-std=gnu++23`, vì macro của ESP-IDF cần phần mở rộng GNU. Vẫn không dùng cú pháp ngoài C++23 trong code của repo: array designator `[X] = ...` bị `tools/check.py` chặn. Trên ESP-IDF tắt exception và RTTI (`CONFIG_COMPILER_CXX_EXCEPTIONS=n`, `CONFIG_COMPILER_CXX_RTTI=n`). Trên PC, `ink_core_component()` biên dịch `.cpp` với `-std=c++23 -fno-exceptions -fno-rtti -Wall -Wextra -Werror -pedantic`.

Code trong `core/` viết C++23. Core module có code C gọi thì giữ thêm header `.h` (API C) cho phía C:

| Core module | API | Ai gọi |
|---|---|---|
| `bar`, `scene`, `session` | Class trong namespace `ink`, header `.hpp` | `ink_system` (C++23); `scene` còn có `ink::SceneOf<State>` cho app |
| `gesture` | Class `ink::GestureMachine` (`.hpp`), facade C (`.h`) | `.hpp`: `keymap`; `.h`: `ink_input.c` |
| `frame_slots`, `display_policy` | C, `.h` | `ink_display.c` (frame_slots), `ink_display_task.c`, `ink_display_options.c` (display_policy) |
| `display_profile` | C, `.h` | `ink_display_task.c` |
| `keymap` | Hàm trong namespace `ink`, header `.hpp`; kiểu trong header C `ink_keymap_types.h` | `ink_system` (C++23); kiểu: `ink_scene.hpp`, `ink_system_app.hpp` |
| `ui` | C, `.h` | View sinh từ Figma (`*.gen.c`) |

Facade C của `gesture` (`ink_gesture_c.cpp`) giữ object trong vùng byte của caller: `ink_gesture_state_t` là mảng
`INK_GESTURE_STATE_SIZE` byte, `static_assert` kiểm class chép được (trivially copyable), vừa cỡ và vừa align. Mỗi hàm C
kiểm con trỏ rồi gọi method. Object được chép vào vùng byte bằng phép gán, không dựng bằng placement new, vì
`tools/check.py` cấm `new` trong `core/`. Thêm field vào class thì nâng `INK_GESTURE_STATE_SIZE` theo lỗi `static_assert`.

App và scene là class có hàm `virtual` (`ink::App`, `ink::SceneOf<State>`), mỗi app một object static khai báo
`constinit`. Constructor là `constexpr`, nên object được dựng lúc biên dịch: không cần static constructor lúc boot,
vtable nằm trong flash.

App điện thoại và Kindle tự viết lại logic và chạy chung bộ test vector, không biên dịch lại code của máy, nên
không cần giữ chuẩn cũ hơn.

- **Nên dùng ở C23:** `nullptr` thay `NULL`; `bool`, `true`, `false` không cần `<stdbool.h>`; `[[nodiscard]]` cho hàm trả mã lỗi; enum có kiểu nền (`enum : uint8_t`) cho dữ liệu lưu xuống flash hay RTC memory.
- **Nên dùng ở C++23:** RAII trên stack (`FrameLease`), static pool, STL không cấp phát heap (`<expected>` với `std::expected`, `std::to_underlying`, `std::array`, `std::span`, `std::optional`, `std::string_view`), `[[nodiscard]]`, `enum class : uint8_t`. `third_party/etl` chỉ nạp khi `study/` hoặc `storage/` cần.

### Mã lỗi

Core module không include `esp_err.h` và không dùng C++ exception. Mỗi core module có enum lỗi riêng (`enum` hoặc `enum class`), chỉ gồm lỗi nó thật sự trả về (hoặc `std::expected` / `std::optional` / `bool` khi hợp ngữ cảnh).
Shell module đổi sang `esp_err_t` khi trả lên trên.

### Template

`templates/` chứa khối mẫu nhỏ nhất mà vẫn build và chạy được, build cùng repo nên không bị cũ.

| Template | Dùng khi tạo | Nằm ở |
|---|---|---|
| `core` | Core module C23: header, `.c`, CMake, host test | `templates/components/ink_example/` |
| `core_cpp` | Core module C++23: `.hpp`, `.cpp`, CMake, host test | `templates/components/ink_cpp_example/` |
| `shell` | Shell module có task và queue | `templates/components/ink_example_shell/` |
| `driver` | Driver chip: operations, capabilities, init nhận chân qua tham số | `templates/components/ink_drv_example/` (làm theo interface mẫu `ink_hal_example`) |
| `host_test` | Test trên PC bằng Unity (lấy mã nguồn Unity có sẵn trong ESP-IDF) | `templates/components/ink_example/test/` (C23) và `templates/components/ink_cpp_example/test/` (C++23) |
| `app` | App C++23: class kế thừa `ink::App`, một scene gốc `ink::SceneOf<State>`, app table, view mẫu | `templates/components/ink_app_example/` (dùng interface app của `ink_system`) |

`templates/components/ink_periph_examples/` chứa mẫu dùng đúng API ESP-IDF v6.1 cho từng ngoại vi: mỗi ngoại vi một file.

`templates/` là một project ESP-IDF riêng, không nằm trong firmware. `tools/build_all.py` build cả firmware,
`templates/` và host test, nên template hỏng là biết ngay.

- Tạo khối mới: `tools/new.py <loại> <tên>` (loại: `core`, `core_cpp`, `shell`, `driver`, `app`; `app` tạo `components/apps/ink_app_<tên>/`). Script chép template và đổi tên theo quy tắc ở trên. AI luôn bắt đầu
  từ lệnh này, không tự viết từ đầu.
- Docs chỉ ghi tên template, không chép code template vào docs.

### Mỗi file code trỏ về thiết kế

Dòng đầu mỗi file: `/* Design: docs/design/<file>.md */`. Đổi một file thiết kế thì grep ra những file code cần xem lại.

### Script kiểm tra

`tools/check.py` chạy trước mỗi commit. Lệch thì báo lỗi kèm template đúng, và code phải viết lại cho khớp.

| Kiểm tra | |
|---|---|
| Tên hàm, tên file | Đúng quy tắc đặt tên |
| File bắt buộc | Module có đủ file như template của nó (ví dụ core module phải có host test) |
| `#if BOARD` | Chỉ nằm trong `bsp/` |
| Định dạng | Đúng `.clang-format` |
| Dòng `Design:` | Có, và file docs đó tồn tại |
| API và bộ nhớ cấm | Không dùng API ESP-IDF cũ hay API Arduino; `core/` và `apps/` không dùng `malloc`/`free`/`new`/`delete` hay STL cấp phát heap |
| `priv` | Truy cập `priv` chỉ nằm trong thư mục của core module |
