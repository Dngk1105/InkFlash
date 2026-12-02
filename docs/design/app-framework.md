# App framework

## Vấn đề

Máy chạy nhiều app: Home, Settings và các app sau này. Mỗi app có nhiều màn. Deep sleep làm mất RAM, nên wake xong
máy phải về đúng app, đúng màn, đúng thẻ đang xem.

Ví dụ: đang ở màn Đáp án của thẻ #42 thì máy ngủ. Bấm nút, máy phải về lại màn Đáp án của thẻ #42. Bấm `BACK`, máy về
màn Mặt trước của thẻ #42.

## Cách xử lý

### Home

Máy boot vào Home. Home là app như mọi app. Màn Home là một room:
mỗi mascot là một app, mascot ngủ là mục Ngủ. App không có mascot đứng sau các mascot trong thứ tự chọn. Mascot có app
chưa biên dịch vào firmware thì chọn chỉ hiện thông báo. `PRESS` A+B trong Home mở bảng trợ giúp dựng từ app table.

| Tình huống | Kết quả |
|---|---|
| `HOLD_AB_SHORT` ở app khác Home | `system` đóng app đang mở, mở Home |
| `HOLD_AB_SHORT` ở Home | Bỏ qua |
| `BACK` ở scene gốc của app khác Home | `system` đóng app, mở Home |
| `BACK` ở scene gốc của Home | Bỏ qua |

Settings là một app. Settings đọc và ghi cấu hình thiết bị qua API của `system`, không đụng thẳng NVS.

### Bar

Bar là vùng 240 × 32 ở đáy màn, dùng chung cho mọi app có `shows_bar()`. `system` giữ bar; app không tự vẽ hình nút.

| Việc | Ai làm |
|---|---|
| Chọn hình của A, B theo gesture vừa phát và gesture đang giữ | `bar` (core module) |
| Vẽ bar vào frame của app | App gọi `ink::system::draw_bar()` trong mỗi lần vẽ cả màn, trước khi submit |
| Vẽ riêng bar khi app không vẽ gì (giữ nút qua mốc, về hình nghỉ, thông báo) | `system`, intent `UI` |
| Nhãn của A, B và nhãn lúc giữ (`Thả: ...`) | `system` tra keymap table, app cho chữ qua `command_label()` |
| Thông báo ngắn | App gọi `ink::system::notice()`; hết ở gesture kế tiếp |

- Hình của gesture hiện trước khi command chạy, nên frame do command vẽ mang luôn hình đó: một lần vẽ cho cả hai.
- Hình của gesture vừa phát về hình nghỉ sau 1 s không có gesture mới. Bấm liên tục cùng một nút thì hình giữ nguyên.
- Khi giữ nút, hình đổi ở từng mốc `hold_short_ms`, `hold_ms`, `hold_long_ms`, `ab_short_ms`.
- Ô giữa ưu tiên: tay vươn và ôm nhau, rồi nhãn lúc giữ, thông báo, nhãn của A và B.
- Còn frame pending thì `system` chưa submit frame của bar: submit lúc đó làm drop frame của app cùng intent của nó.
  Report kế tiếp của display gọi lại việc này.

### App gồm hàm vòng đời, app table và scene

Mỗi app là một class kế thừa `ink::App` (`ink_system_app.hpp`).

| Phần | Việc |
|---|---|
| `start(snapshot)` | Mở app, cấp tài nguyên dùng chung cho các scene; `snapshot` rỗng nếu mở mới, có thì khôi phục state cấp app |
| `save(snapshot)` | Ghi state cấp app trước khi ngủ hoặc đóng app; app không có state cấp app thì để trống |
| `stop()` | Đóng app, giải phóng mọi thứ đã cấp ở `start` |
| App table | Danh sách command của app kèm gesture mặc định; Settings đọc bảng này để người dùng gán lại gesture |
| `scenes()` | Mọi scene của app, mỗi scene một `scene_id` (vị trí trong danh sách); scene đầu tiên là scene gốc |
| `name()`, `shows_bar()`, `command_label()` | Tên Home hiện, app có vẽ bar không, nhãn của command trên bar |

`save` và `stop` có sẵn bản mặc định không làm gì; app không có state cấp app thì không viết hai hàm này.

App không có hàm nhận command hay hàm vẽ. Mọi command và mọi yêu cầu vẽ lại đi tới scene trên đỉnh scene stack.

App chạy trên main task. App chỉ gọi `system`, `study`, `display`, `ui`; không gọi thẳng `storage` hay phần cứng.

### Scene có 3 hàm

Mỗi màn của app là một scene: class kế thừa `ink::SceneOf<State>` (`ink_scene.hpp`), với `State` là struct state của
scene. Mỗi tầng của scene stack gồm `scene_id` và 8 byte scene state; `SceneOf` đọc 8 byte đó thành `State` trước mỗi
lần gọi và ghi lại sau `enter`, `command`.

| Hàm | Khi nào được gọi |
|---|---|
| `enter(State &state, bool restored)` | Scene vừa được push hoặc replace (`restored` = false), hoặc được dựng lại từ snapshot sau wake (`restored` = true) |
| `command(State &state, command)` | Có command cho scene trên đỉnh; trả về đã xử lý hay không |
| `draw(const State &state) const` | Cần vẽ lại cả màn: sau `enter`, sau wake, sau khi scene trên bị pop |
| `after_report(const State &state) const` | Report của frame thứ nhất tới (vẽ hai nhịp, xem "Scene vẽ thế nào"); scene không vẽ hai nhịp thì không viết |

Ví dụ app Flashcard: scene stack là `[{FRONT, card=42}, {ANSWER, card=42}]`. Bấm `BACK` thì `ANSWER` bị pop, `system`
gọi `draw` của `FRONT` với state `card=42`.

- `State` chỉ gồm số, không có pointer, và vừa 8 byte: `static_assert` trong `SceneOf` chặn lúc biên dịch kiểu không
  chép từng byte được (trivially copyable), kiểu không bắt đầu bằng 0 được, hoặc kiểu lớn hơn 8 byte. Nhờ vậy layout
  snapshot trong RTC slot giữ nguyên dù app đổi kiểu state.
- Scene đổi state trong `command` rồi gọi `push_scene` hay `replace_scene` thì state đổi vẫn được giữ ở tầng của nó,
  trừ khi chính tầng đó bị pop hay replace trong lúc gọi.
- App và scene là object static, không cấp phát heap. App giữ scene và tài nguyên dùng chung (canvas...) làm field;
  scene giữ tham chiếu tới app của nó (nhận ở constructor). Object app khai báo `constinit` nên không bao giờ di chuyển:
  canvas không đổi chỗ sau `start`.
- Thay đổi nhỏ trong `command` (đổi mục chọn, lật thẻ) thì scene tự vẽ ngay, không chờ `draw`.

### Scene vẽ thế nào

Scene là người vẽ. `system` không đưa canvas cho scene.

1. Scene acquire frame và bind canvas (field của app) vào frame đó (ở tầng C++23 gọi `ink::draw_frame()` với một lambda vẽ; bên trong là RAII `FrameLease`: ra khỏi scope mà chưa submit thì tự unbind canvas và cancel frame).
2. Scene vẽ bằng `ui` hoặc gọi hàm C `<view>_draw()` từ `.gen.h` (có `extern "C"` guard).
3. Scene submit với intent và flag nó chọn. Một thay đổi có thể submit hai frame: `UI` rồi `TEXT`.
4. Scene gọi `ink::system::wait_report()` sau khi submit frame thứ nhất; `system` gọi `after_report` của scene trên
   đỉnh khi report của frame đó tới (report đi qua main queue). Scene vẽ frame thứ hai ở đó.

### Scene stack

Scene stack tối đa 4 tầng. Module `scene` là core module, test trên PC.

| Thao tác | Dùng khi | Ví dụ |
|---|---|---|
| `push` | Mở màn con, `BACK` sẽ quay lại màn hiện tại | Danh sách thẻ → Mặt trước |
| `pop` | Đóng màn hiện tại | `BACK` |
| `replace` | Đổi màn hiện tại, độ sâu giữ nguyên | Mặt trước → Đáp án của cùng thẻ |
| `reset` | Về scene gốc, bỏ mọi tầng trên | Xong phiên ôn, về danh sách |

Scene gọi qua hàm tự do trong `ink::system` (`push_scene`, `pop_scene`, `replace_scene`, `reset_scenes`). `system` chỉ
có một instance, nên scene không nhận `system` qua constructor (link-time DI, `principles.md` mục 7).
`push_scene(id, state)` nhận thẳng struct state của scene mới.

`push` khi đã đủ 4 tầng thì trả lỗi; scene stack giữ nguyên, scene gọi `push` tự xử lý lỗi.

### Đường đi của command

1. `input` gọi `gesture`, ra gesture.
2. `HOLD_AB_SHORT` và `HOLD_AB_LONG`: `system` xử lý luôn, app không thấy.
3. Gesture khác: `system` tra `ink::keymap_lookup()` với scene table của scene trên đỉnh và app table của app đang mở.
   Không tra ra command thì gesture bị drop.
4. `system` gọi `command` của scene trên đỉnh.
5. Scene báo không xử lý `BACK`: `system` pop scene stack rồi gọi `draw` của scene mới trên đỉnh. Scene vừa pop là
   scene gốc thì `system` về Home.

Mỗi lần mở app hoặc đổi scene, `system` tính lại wait mask của từng nút bằng `ink::keymap_wait_mask()`.

### Snapshot của app

Snapshot của app gồm scene stack (mỗi tầng `scene_id` và 8 byte scene state) và state cấp app do `save` ghi. Snapshot
nằm trong RTC slot của app. Một cơ chế lo cả `BACK` lẫn wake: wake xong, `system` dựng lại scene stack, gọi `enter` với
`restored` = true cho từng tầng từ dưới lên, rồi gọi `draw` của scene trên đỉnh.

### Việc của system và của app

| Việc | Ai lo |
|---|---|
| Background frame khi ngủ (số thẻ cần ôn, pin) | `system`, lấy số thẻ từ `study` |
| `HOLD_AB_SHORT` (về Home), `HOLD_AB_LONG` (tắt nguồn) | `system` nhận trước, app không thấy |
| Pop scene stack khi scene không xử lý `BACK`; về Home khi pop scene gốc | `system` |
| Giữ máy thức (ví dụ đang phát âm thanh) | App xin `system`, tối đa 30 s mỗi lần xin |

### Danh sách app

Danh sách app cố định, biên dịch sẵn vào firmware: mảng `s_apps` trong `main/main.cpp`, mỗi app lấy qua hàm
`ink::app_<tên>()`. App chỉ gọi qua API của các module, không dùng biến của module khác,
để sau này nạp được app lúc chạy (như file `.fap` của Flipper Zero).

### Rò rỉ bộ nhớ

`core/` và `apps/` cấm cấp phát heap sau boot (`malloc`, `free`, `new`, `delete` và STL cấp phát heap). Ở bản build debug, `system` đo heap trước và sau mỗi lần chạy app để phát hiện rò rỉ từ thư viện ngoài hoặc tầng dưới; lệch thì ghi log.
