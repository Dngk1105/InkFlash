# App framework

## Vấn đề

Máy chạy nhiều app (`Home`, `Settings` và các app khác), mỗi app có nhiều màn. Deep sleep làm mất RAM, nên sau wake máy
phải quay về đúng app, đúng màn và đúng trạng thái đang xem.

## Cách xử lý

### Home

Máy boot vào `Home`. `Home` là app đầu tiên trong danh sách app (`ink_app_home.hpp`, `main/main.cpp`). Màn `Home` là
một room: mỗi mascot là một app, mascot ngủ là mục Ngủ; app không có mascot xếp sau các mascot. Chọn mascot trỏ tới app
chưa có trong bản build chỉ hiện thông báo. `PRESS` A+B trong `Home` mở bảng trợ giúp dựng từ app table.

| Tình huống | Kết quả |
|---|---|
| `HOLD_AB_SHORT` ở app khác `Home` | `system` đóng app đang mở, mở `Home` |
| `HOLD_AB_SHORT` ở `Home` | Bỏ qua |
| `BACK` ở scene gốc của app khác `Home` | `system` đóng app, mở `Home` |
| `BACK` ở scene gốc của `Home` | Bỏ qua |

`Settings` là một app; đọc và ghi cấu hình thiết bị qua API của `system`, không gọi thẳng NVS.

### Bar

Bar là vùng đáy màn dùng chung cho mọi app bật `shows_bar()` (`ink_system_app.hpp`; layout nằm tại view
`system_bar_portrait_view.gen.h`). `system` giữ bar; app không tự vẽ hình nút.

| Việc | Ai làm |
|---|---|
| Chọn hình của A, B theo gesture vừa phát và gesture đang giữ | `bar` (core module, `ink_bar.hpp`) |
| Vẽ bar vào frame của app | App gọi `ink::system::draw_bar()` trong mỗi lần vẽ cả màn, trước khi submit |
| Vẽ riêng bar khi app không vẽ gì (giữ qua mốc, về hình nghỉ, thông báo) | `system`, intent `UI` |
| Nhãn của A, B và nhãn lúc giữ | `system` tra keymap table, app cung cấp chữ qua `command_label()` |
| Thông báo ngắn | App gọi `ink::system::notice()`; tự xoá ở gesture kế tiếp |

- Hình của gesture hiện trước khi command chạy, nên frame do command vẽ mang luôn hình đó trong một lần vẽ.
- Hình của gesture vừa phát tự về hình nghỉ sau `kBarRevertMs` (`ink_bar.hpp`) không có gesture mới; bấm lặp cùng một
  nút giữ nguyên hình.
- Khi giữ nút, hình đổi ở từng ngưỡng `hold_short_ms`, `hold_ms`, `hold_long_ms`, `ab_short_ms`.
- Thứ tự ưu tiên ô giữa: tay vươn/ôm nhau → nhãn lúc giữ → thông báo → nhãn A/B.
- Khi còn frame pending, `system` chưa submit frame riêng của bar để tránh làm drop frame của app cùng intent của nó;
  report kế tiếp của display gọi lại việc cập nhật bar.

### Vòng đời app (`ink_system_app.hpp`)

Mỗi app là một class kế thừa `ink::App`:

| Phần | Việc |
|---|---|
| `start(snapshot)` | Mở app, khởi tạo tài nguyên dùng chung giữa các scene; `snapshot` rỗng nếu mở mới, có dữ liệu thì khôi phục state cấp app |
| `save(snapshot)` | Ghi state cấp app trước khi ngủ hoặc đóng app (có bản mặc định rỗng) |
| `stop()` | Đóng app, giải phóng tài nguyên đã mở ở `start()` (có bản mặc định rỗng) |
| `app_table()` | App table mặc định; `Settings` đọc bảng này để người dùng gán lại gesture |
| `scenes()` | Danh sách scene đánh số theo `scene_id`; phần tử 0 là scene gốc |
| `name()`, `shows_bar()`, `command_label()` | Tên hiện ở `Home`, có hiện bar không, nhãn command trên bar |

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
- Màn ngủ do `system` vẽ, nên số thẻ cần ôn đi qua callback `due_count` trong `ink::system::Config`.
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

- `State` chỉ chứa số, không chứa pointer, phải `trivially copyable`, `trivially default constructible` và không vượt
  `kSceneStateBytes` (`static_assert` trong `SceneOf`) để giữ nguyên layout snapshot trong RTC slot.
- Thay đổi state trong `command()` trước khi gọi `push_scene`/`replace_scene` vẫn được giữ ở tầng hiện tại, trừ khi
  chính tầng đó bị pop hoặc replace.
- App và scene là object static khai báo `constinit`, không cấp phát heap. App sở hữu scene và canvas làm field nên
  địa chỉ canvas không bao giờ đổi sau `start()`.
- Thay đổi nhỏ trong `command()` (dời mục chọn, lật thẻ) thì scene tự vẽ ngay, không chờ `draw()`.

### Scene vẽ thế nào

Scene tự vẽ; `system` không cấp canvas cho scene.

1. Scene acquire frame và bind canvas qua helper RAII `FrameLease` (hoặc `ink::draw_frame()`): rời scope mà chưa submit
   thì tự unbind canvas và cancel frame.
2. Scene vẽ qua `ui` (`ink_ui.h` / `ink_ui.hpp`) hoặc gọi hàm C `<view>_draw()` sinh từ Figma (`.gen.h` có
   `extern "C"` guard).
3. Scene submit với intent và flag tự chọn.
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
2. `HOLD_AB_SHORT` và `HOLD_AB_LONG`: `system` xử lý trực tiếp, app không thấy.
3. Gesture khác: `system` tra `ink::keymap_lookup()` theo scene table trên đỉnh rồi tới app table; không khớp thì drop.
4. `system` gọi `command()` của scene trên đỉnh.
5. Scene trả không xử lý `BACK`: `system` pop scene stack rồi gọi `draw()` của scene mới trên đỉnh; nếu đang ở scene gốc
   thì về `Home`.

Mỗi lần mở app hoặc đổi scene, `system` tính lại wait mask của từng nút qua `ink::keymap_wait_mask()`.

### Snapshot, trách nhiệm system và danh sách app

- **Snapshot của app:** scene stack và state cấp app từ `save()` nằm trong RTC slot của app (cỡ khai báo tại
  `ink_platform.h`). Khi wake, `system` dựng lại scene stack, gọi `enter(..., restored = true)` từ dưới lên rồi gọi
  `draw()` của scene trên đỉnh.
- **Trách nhiệm `system`:** dựng background frame trước khi ngủ, chặn `HOLD_AB_SHORT`/`HOLD_AB_LONG`, pop scene khi
  scene không xử lý `BACK`, giới hạn mỗi lần gọi `ink::system::keep_awake()` tối đa `kKeepAwakeMaxMs`
  (`ink_system_app.hpp`).
- **Danh sách app:** cố định lúc build trong `main/main.cpp`, lấy qua `ink::app_<tên>()`. App không truy cập biến nội
  bộ của module khác để mở đường cho nạp app động về sau.
- **Rò rỉ bộ nhớ:** `core/` và `apps/` cấm cấp phát heap sau boot; ở bản debug, `system` đo heap trước và sau khi chạy
  app để phát hiện rò rỉ từ thư viện ngoài hoặc tầng dưới.
