# App framework

## Vấn đề

Máy chạy nhiều app (`Home`, `Settings` và các app khác), mỗi app có nhiều màn. Deep sleep làm mất RAM, nên sau wake máy
phải quay về đúng app, đúng màn và đúng trạng thái đang xem.

## Cách xử lý

### Home

Máy boot vào `Home`, app đầu tiên trong danh sách app (`main/main.cpp`). `Home` là menu của các app còn lại và mục Ngủ. Phía trên
menu là home slot: app đang được chọn tự điền nội dung của nó qua `fill_home_slot()`, ví dụ số thẻ đến hạn. `Home` không biết app
nào có gì để hiện, nên thêm app mới không phải sửa `Home`.

| Tình huống | Kết quả |
|---|---|
| `HOLD_AB_SHORT` ở app khác `Home` | `system` đóng app đang mở, mở `Home` |
| `HOLD_AB_SHORT` ở `Home` | Bỏ qua |
| `BACK` ở scene gốc của app khác `Home` | `system` đóng app, mở `Home` |
| `BACK` ở scene gốc của `Home` | Bỏ qua |

### Settings (`ink_settings.hpp`)

Mọi lựa chọn của người dùng nằm trong một struct `ink::Settings`: hướng màn, bar, giờ tự ngủ, cỡ chữ thẻ, tốc độ giữ, gesture của
shared command. `SettingsStore` giữ bản hiện hành và ghi ra storage kèm version và CRC; file hỏng hoặc thiếu thì dùng mặc định.

1. App `Settings` sửa một bản sao, gọi `SettingsStore::save()`.
2. App gọi `ink::system::apply_settings()`. `system` đọc lại struct và chuyển cho từng phần: canvas, bar, idle timer, `input`, keymap.
3. App vẽ lại màn của mình.

App không đọc cấu hình rồi tự áp dụng: hướng màn, chỗ của bar và gesture đều đi qua `system`, nên mọi app đổi cùng lúc.

### Bar

Bar nằm ở cạnh dưới khi màn dọc, cạnh phải khi màn ngang. `system` giữ bar; app không vẽ gì vào vùng đó.

| Việc | Ai làm |
|---|---|
| Chọn glyph theo gesture đang giữ và gesture vừa phát | `bar` (core module, `ink_bar.hpp`) |
| Vẽ bar vào frame của app | `ink::draw_screen()`, sau khi app vẽ nội dung |
| Vẽ riêng bar khi app không vẽ gì (giữ qua mốc, về glyph nghỉ, thông báo) | `system`, intent `UI` |
| Hint ở đầu trái của bar | Scene trả chữ qua `hint()`; glyph là gesture đang gán cho `SELECT` |
| Thông báo ngắn thay chỗ hint | App gọi `ink::system::notice()`; tự xoá ở gesture kế tiếp |
| Pin, đang sạc | `system` đọc qua HAL |

- Glyph hiện ngay khi nút xuống. Người dùng tắt được phần này; giữ, bấm đúp và modifier vẫn hiện.
- Trong một lần giữ, mỗi mốc thêm glyph của nó và không bỏ gì, vì xoá mực trên e-ink chậm và để lại ghosting. Glyph của lần bấm
  sau thay glyph còn lại của lần trước.
- Sau khi nhả, glyph đứng yên `kBarRevertMs` rồi về glyph nghỉ bằng một frame `UI` riêng. Bấm lặp cùng một nút không vẽ lại gì.
- Chữ của `hint()` không được đổi trong lúc giữ nút, để bar không phải vẽ lại.
- Khi còn frame pending, `system` chưa submit frame riêng của bar để tránh làm drop frame của app; report kế tiếp của display gọi
  lại việc cập nhật bar.
- Bar ẩn thì không hiện gì, và `content_rect()` rộng ra cả màn.

### Trợ giúp

Gesture của `HELP` mở bảng trợ giúp ở mọi màn. `system` dựng bảng từ chính keymap table đang dùng, nên bảng không thể khác điều nút
đang làm. Scene cho chữ của từng command qua `label()`; trả `""` thì command không được liệt kê.

Bảng là một lớp phủ, không phải scene: scene stack không đổi, đóng bảng thì scene vẽ lại chính nó. Mở và đóng dùng flag
`REDRAW_WINDOW`, vì lớp mở ra và nội dung lộ lại đều phải sạch ghosting. Trong lúc bảng mở, chỉ `HELP`, `BACK` và hai gesture A+B của
`system` có tác dụng.

### Vòng đời app (`ink_system_app.hpp`)

Mỗi app là một class kế thừa `ink::App`:

| Phần | Việc |
|---|---|
| `start(snapshot)` | Mở app, khởi tạo tài nguyên dùng chung giữa các scene; `snapshot` rỗng nếu mở mới, có dữ liệu thì khôi phục state cấp app |
| `save(snapshot)` | Ghi state cấp app trước khi ngủ hoặc đóng app (có bản mặc định rỗng) |
| `stop()` | Đóng app, giải phóng tài nguyên đã mở ở `start()` (có bản mặc định rỗng) |
| `app_table()` | App table; phần lớn app dùng `kSharedAppTable` |
| `scenes()` | Danh sách scene đánh số theo `scene_id`; phần tử 0 là scene gốc |
| `name()`, `icon()`, `fill_home_slot()` | Tên, icon và nội dung home slot ở `Home` |

App không có hàm nhận command hay hàm vẽ. Mọi command và yêu cầu vẽ lại đi tới scene trên đỉnh scene stack. App chạy
trên main task và chỉ gọi `system`, `display`, `ui` và service; không gọi thẳng `storage` hay HAL.

### Service dùng chung (`ink_system_services.hpp`)

App không gọi app khác. Dữ liệu mà từ hai app trở lên cần thì đặt trong một service, ví dụ `StudySession`: app Flashcard
học thẻ, `Home` hiện số thẻ cần ôn.

1. `main.cpp` dựng mỗi service một lần, gom vào `ink::Services` rồi đưa cho `ink::system::start()`.
2. App lấy service bằng `ink::system::services()`.

- Service sống suốt từ boot tới lúc ngủ. Đóng app không làm mất dữ liệu, nên app không giữ bản sao.
- `ink_system_services.hpp` chỉ khai báo tên class của service. `system` không phụ thuộc module của service; app nào dùng
  thì tự thêm module đó vào `PRIV_REQUIRES`.
- Màn ngủ do `system` vẽ, nên nội dung của nó đi qua callback `sleep_cover` trong `ink::system::Config`.
- Việc cần module mà app không được gọi (thông tin máy, xoá dữ liệu) là con trỏ hàm trong `ink::Services`; `main.cpp` viết hàm đó.
- Dữ liệu chỉ một app cần thì để trong app đó.

### Scene contract (`ink_scene.hpp`)

Mỗi màn là một class kế thừa `ink::SceneOf<State>`. Mỗi tầng trong scene stack lưu `scene_id` và vùng byte scene state
cỡ cố định (`kSceneStateBytes` tại `ink_scene.hpp`); `SceneOf` chuyển đổi tự động giữa vùng byte và struct `State`
trước/sau `enter()` và `command()`.

| Hàm | Khi nào được gọi |
|---|---|
| `enter(State &state, bool restored)` | Scene vừa được push/replace (`restored = false`) hoặc dựng lại từ snapshot sau wake (`restored = true`) |
| `command(State &state, command)` | Có command cho scene trên đỉnh; trả `true` nếu đã xử lý |
| `draw(const State &state) const` | Cần vẽ lại cả màn: sau `enter`, sau wake, sau khi scene trên bị pop |
| `after_report(const State &state) const` | Report của frame thứ nhất tới (vẽ hai nhịp); scene không vẽ hai nhịp thì bỏ qua |
| `label(const State &state, command) const` | Bảng trợ giúp cần chữ của một command |
| `hint(const State &state) const` | Bar cần chữ của hint |
| `captured(State &state, gesture)` | Gesture đã xin bằng `ink::system::capture_gesture()` tới (màn gán gesture) |

- `State` chỉ chứa số, không chứa pointer, phải `trivially copyable`, `trivially default constructible` và không vượt
  `kSceneStateBytes` (`static_assert` trong `SceneOf`) để giữ nguyên layout snapshot trong RTC slot.
- Thay đổi state trong `command()` trước khi gọi `push_scene`/`replace_scene` vẫn được giữ ở tầng hiện tại, trừ khi
  chính tầng đó bị pop hoặc replace.
- App và scene là object static khai báo `constinit`, không cấp phát heap. App sở hữu scene làm field.
- Thay đổi nhỏ trong `command()` (dời mục chọn, lật thẻ) thì scene tự vẽ ngay, không chờ `draw()`.

### Scene vẽ thế nào

`system` giữ một canvas dùng chung, đã xoay theo hướng người dùng chọn. App không khởi tạo canvas và không biết hướng.

1. Scene điền struct dữ liệu của view. Chữ dựng lúc chạy để trong `ink::TextPool` (`ink_system_text.hpp`), vì view nhận con trỏ.
2. Scene gọi `ink::draw_screen(tag, intent, draw)`: acquire frame, gọi `draw(canvas, rect)` với `rect` là vùng nội dung, vẽ bar, submit.
   Rời giữa chừng thì frame tự được cancel.
3. Scene chọn intent: `PAGE` khi sang màn khác, `TEXT` khi đổi nội dung trên cùng màn, `UI` khi dời focus hoặc sửa một giá trị.
4. Vẽ hai nhịp (ví dụ `UI` trước, `TEXT` sau): scene gọi `ink::system::wait_report()` sau khi submit frame đầu; khi
   report tới qua main queue, `system` gọi `after_report()` của scene trên đỉnh để vẽ frame thứ hai.

### Scene stack (`ink_scene.hpp`)

Scene stack nằm trong core module `scene` (có host test), độ sâu tối đa `kSceneStackMax` (`ink_scene.hpp`).

| Thao tác | Dùng khi |
|---|---|
| `push` | Mở màn con; `BACK` quay lại màn trước |
| `pop` | Đóng màn hiện tại |
| `replace` | Đổi màn tại cùng độ sâu (ví dụ Mặt trước → Đáp án) |
| `reset` | Về scene gốc, bỏ các tầng trên |

Scene gọi qua các hàm tự do trong `ink::system` (`push_scene`, `pop_scene`, `replace_scene`, `reset_scenes` tại
`ink_system_app.hpp`). `system` là singleton nên dùng link-time DI (`docs/design/principles.md`). `push` khi đầy trả
lỗi `ESP_ERR_NO_MEM` và giữ nguyên stack.

### Đường đi của command

1. `input` gọi `gesture`, phát ra gesture.
2. `HOLD_AB_SHORT` và `HOLD_AB_LONG`: `system` xử lý trực tiếp, app không thấy. Bảng trợ giúp đang mở thì nhận mọi gesture khác.
3. Gesture khác: `system` tra `ink::keymap_lookup()` theo scene table trên đỉnh rồi tới app table; không khớp thì drop. `HELP` mở
   bảng trợ giúp.
4. `system` gọi `command()` của scene trên đỉnh.
5. Scene trả không xử lý `BACK`: `system` pop scene stack rồi gọi `draw()` của scene mới trên đỉnh; nếu đang ở scene gốc
   thì về `Home`.

Mỗi lần mở app hoặc đổi scene, `system` tính lại wait mask của từng nút qua `ink::keymap_wait_mask()`.

### Snapshot, trách nhiệm system và danh sách app

- **Snapshot của app:** scene stack và state cấp app từ `save()` nằm trong RTC slot của app (cỡ khai báo tại
  `ink_platform.h`). Đổi struct state của một scene thì tăng `kAppSlotVersion` (`ink_system_sleep.cpp`). Khi wake, `system` dựng lại scene stack, gọi `enter(..., restored = true)` từ dưới lên rồi gọi
  `draw()` của scene trên đỉnh.
- **Trách nhiệm `system`:** dựng background frame trước khi ngủ, chặn `HOLD_AB_SHORT`/`HOLD_AB_LONG`, pop scene khi
  scene không xử lý `BACK`, giới hạn mỗi lần gọi `ink::system::keep_awake()` tối đa `kKeepAwakeMaxMs`
  (`ink_system_app.hpp`).
- **Danh sách app:** cố định lúc build trong `main/main.cpp`, lấy qua `ink::app_<tên>()`. App không truy cập biến nội
  bộ của module khác để mở đường cho nạp app động về sau.
- **Rò rỉ bộ nhớ:** `core/` và `apps/` cấm cấp phát heap sau boot; ở bản debug, `system` đo heap trước và sau khi chạy
  app để phát hiện rò rỉ từ thư viện ngoài hoặc tầng dưới.
