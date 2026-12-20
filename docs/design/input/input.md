# Nút và gesture

## Vấn đề

Máy chỉ có 2 nút (và IMU dự kiến sau này), nên mỗi nút phải mang nhiều nghĩa: bấm, giữ, tổ hợp A+B. App không được phụ
thuộc vào nút vật lý; app chỉ nhận command. Người dùng có thể tự gán lại gesture → command. Quét nút liên tục khiến CPU
không ngủ được và tốn pin.

## Cách xử lý

| Tầng | Đầu vào → đầu ra | Module |
|---|---|---|
| Gesture | Edge của nút lúc t, tín hiệu IMU → gesture (`modifier`, `trigger`) | `gesture` |
| Keymap | Gesture → command theo scene table và app table | `keymap` |
| App | Command → hành động | app |

### `gesture` là core module và ranh giới C23/C++23

`gesture` nhận chuỗi edge "nút X bấm/nhả lúc t" và phát ra gesture. Module không phụ thuộc FreeRTOS hay phần cứng nên
test được hoàn toàn trên PC.

- Kiểu dữ liệu dùng chung (`ink_gesture_t`, `ink_gesture_type_t`, `ink_gesture_config_t`, `INK_GESTURE_OUTPUT_MAX`)
  nằm trong header C `ink_gesture_types.h` để cả C23 và C++23 cùng include.
- State machine là class C++23 `ink::GestureMachine` (`ink_gesture.hpp`).
- `input` viết bằng C23 nên gọi qua facade C `ink_gesture.h`. `feed()` và `tick()` trả tối đa `INK_GESTURE_OUTPUT_MAX`
  gesture mỗi lần gọi.
- Mỗi edge mang level thật của chân sau edge (bấm hoặc nhả). Debounce nằm trong `gesture`: nhận edge đầu ngay, khoá
  edge mới trong `debounce_ms`, hết khoảng này thì so level cuối với level đã nhận.

### Gesture gồm modifier và trigger

Gesture là cặp `(modifier, trigger)`; `trigger` gồm `(source, button, type)`.

| Field | Nghĩa | Giá trị |
|---|---|---|
| `trigger.source` | Nguồn phát gesture | `BUTTON` (IMU và nguồn khác nối thêm sau) |
| `trigger.button` | Nút nào | `A`, `B`, `AB` (bitmask) |
| `trigger.type` | Kiểu thao tác | `PRESS`, `DOUBLE_PRESS`, `HOLD`, `HOLD_AB_SHORT`, `HOLD_AB_LONG`, `HOLD_SHORT`, `HOLD_LONG` |
| `modifier` | Nút đang giữ khi trigger bắt đầu | `NONE`, `A`, `B` (bitmask) |

**Bất biến mã số:** enum `source`, `button`, `type` chỉ nối thêm vào cuối (append-only), không đổi thứ tự vì keymap
table lưu gesture dạng số. `button` và `modifier` mã hoá bằng bitmask (một bit mỗi nút, tổ hợp là OR) để mở rộng nút
mà không hỏng table cũ. Host test khoá cứng giá trị số của các mã.

### State machine: edge nào phát ra gesture nào

| Gesture | Thời điểm phát |
|---|---|
| `PRESS` (không bật `WAIT_DOUBLE`) | Nhả, nếu giữ dưới `hold_short_ms` |
| `PRESS` (bật `WAIT_DOUBLE`) | Hết `double_ms` sau khi nhả mà không có lần bấm thứ hai |
| `DOUBLE_PRESS` | Bấm lần hai trong `double_ms`; lần nhả sau không phát gì |
| `HOLD_SHORT` | Nhả, nếu giữ từ `hold_short_ms` tới dưới `hold_ms` (phát lúc nhả để còn đi tiếp tới `HOLD`/`HOLD_LONG`) |
| `HOLD` | Nhả, nếu giữ từ `hold_ms` tới dưới `hold_long_ms` |
| `HOLD_LONG` | Giữ đủ `hold_long_ms`, phát ngay tại deadline (không chờ nhả) |
| `PRESS` của A+B | Nút thứ hai bấm trong `combo_ms` sau nút đầu thì thành A+B; phát lúc nhả nút cuối nếu giữ dưới `ab_short_ms` |
| `HOLD_AB_SHORT` | Nhả nút cuối, nếu giữ từ `ab_short_ms` tới dưới `ab_long_ms` |
| `HOLD_AB_LONG` | Giữ đủ `ab_long_ms`, phát ngay tại deadline (không chờ nhả) |
| Có modifier | Nút thứ hai bấm sau `combo_ms` khi nút đầu đang giữ và bật `WAIT_MODIFIER`; modifier chốt lúc nút thứ hai bấm |

Nút thứ hai bấm sau `combo_ms` mà nút đầu không bật `WAIT_MODIFIER`: `gesture` bỏ qua cả hai nút cho tới khi nhả hết.

### Gesture config đổi được lúc chạy

Các ngưỡng thời gian nằm trong `ink_gesture_config_t` (`ink_gesture_types.h`), đổi được lúc chạy qua
`ink_input_set_gesture_config()` (`ink_input.h`) mà không cần build lại. Giá trị mặc định nằm tại
`s_default_gesture_config` trong `ink_input.c`. `gesture` kiểm thứ tự hợp lệ trước khi nhận config (chi tiết điều kiện
ràng buộc tại `ink_gesture_types.h`).

`system` đặt wait mask cho từng nút qua `ink_input_set_wait_mask()` (`ink_input.h`) mỗi khi mở app hoặc đổi scene.

### Chạy theo event, không quét

- Chân nút đổi level → GPIO interrupt → ISR của `input` lấy timestamp bằng `ink_platform_now_ms()` → post message vào
  main queue. Driver nút không tự lấy timestamp để giữ duy nhất một nguồn giờ.
- Timer one-shot của `platform` chỉ chạy khi có deadline đang chờ (`ink_gesture_next_deadline()` /
  `GestureMachine::next_deadline()`). `gesture` không tự đọc đồng hồ; thời gian luôn truyền vào qua tham số.
- Timer callback chạy trên task `esp_timer` (helper task) nên chỉ post message vào main queue, không gọi thẳng
  `gesture`.
- **Bất biến resync:** main queue đầy thì message bị drop. Nếu drop đúng edge cuối của bounce, `gesture` có thể kẹt ở
  level sai tới lần bấm sau. Vì vậy sau khi timer chạy hoặc khi có message bị drop, `system` gọi
  `ink_input_on_queue_empty()` lúc main queue rỗng; `input` đọc lại level thật của chân và feed resync edge nếu lệch
  với level của edge cuối. Timestamp các thao tác bình thường vẫn đến từ interrupt nên giữ nguyên độ chính xác.
- Log progress chỉ chạy khi timer kích hoạt, không chạy ở từng edge, để tránh một bounce in hàng chục dòng log.

| Module | Việc |
|---|---|
| `bsp` | Pin map nút (chân, pull-up, level bấm) và cài GPIO ISR service một lần |
| `drv_gpio_button` | Interrupt GPIO, đọc level chân, gọi callback qua interface `hal_button` |
| `platform` | Đồng hồ ms và timer one-shot |
| `input` | Lấy timestamp, gọi `gesture`, đặt timer theo deadline, resync, nhận config/wait mask; chạy trên main task |
| `system` | Main queue và main task; chuyển message cho `input` và nhận gesture ra |
| `gesture` | Debounce, state machine từng nút và A+B, phát gesture |

### Ai nhận gesture

| Gesture | Ai xử lý |
|---|---|
| `HOLD_AB_SHORT` | `system`: về Home (đang ở Home thì bỏ qua). App không thấy và không gán lại được |
| `HOLD_AB_LONG` | `system`: tắt nguồn (ship mode). App không thấy và không gán lại được |
| Mọi gesture khác | Tra keymap table ra command rồi đưa cho app đang mở; chưa gán thì bỏ qua |

### Keymap table (`keymap`)

- Shared command (`NEXT`, `PREV`, `SELECT`, `BACK`) và mốc bắt đầu command riêng của app (`INK_KEYMAP_COMMAND_APP_BASE`)
  cùng giới hạn `INK_KEYMAP_ENTRY_MAX` khai báo tại `ink_keymap_types.h`. Khoảng mã giữa `BACK` và `APP_BASE` để dành
  cho shared command mới để tránh trùng mã đã lưu.
- Một gesture chỉ trỏ tới một command; một command gán được nhiều gesture.
- App khai báo app table; scene cần nghĩa riêng khai báo thêm scene table (chỉ gồm entry khác app table). Tra scene
  table trước, không có thì tra app table.
- **Ranh giới C23/C++23:** kiểu dữ liệu nằm trong header C `ink_keymap_types.h`; hàm tra và kiểm là core module C++23
  không giữ state (`ink_keymap.hpp`). `ink::keymap_lookup()` trả `std::optional` (rỗng thì gesture bị drop);
  `ink::keymap_validate()` trả `std::expected` kèm `ink::KeymapError` (`Count`, `Reserved`, `Duplicate`, `NoBack` — luôn
  bắt buộc còn ít nhất một đường về `BACK` ở effective table để người dùng không kẹt trong scene).
- `system` giữ app table, scene table đang mở và bản table người dùng chỉnh sửa; Settings có chức năng khôi phục mặc định.

### Lần bấm đánh thức

Lần bấm dùng để wake máy không tính là thao tác: lần nhả đầu tiên không có lần bấm tương ứng được bỏ qua.

### Wait mask bật riêng từng nút

Nút dùng `DOUBLE_PRESS` khiến mọi `PRESS` phải chờ hết `double_ms`; nút làm modifier phải chờ tới lúc nhả. Vì vậy
`wait mask` (`WAIT_DOUBLE`, `WAIT_MODIFIER` tại `ink_gesture_types.h`) mặc định tắt hết.

Mỗi khi mở app hoặc đổi scene, `system` tính wait mask bằng `ink::keymap_wait_mask()` từ scene table và app table (tính
cả entry app table bị scene đè nên chỉ có thể bật dư, không bao giờ thiếu). Khi wait mask của một nút đổi lúc nút đang
có gesture chưa phát, `gesture` huỷ gesture đó và yêu cầu nhả hẳn trước khi nhận thao tác mới để ngăn thao tác của scene
cũ trở thành command trong scene mới.

### Báo progress khi đang giữ

`ink_gesture_progress()` / `GestureMachine::progress()` chỉ đọc state, không phát gesture: báo `on_release`, `has_next`,
`next`, `next_ms` (`ink_gesture_types.h`). Khi có progress, `input` đặt timer định kỳ (`PROGRESS_LOG_INTERVAL_MS` trong
`ink_input.c`) và tại ngưỡng kế tiếp (`next_ms`) để `system` đọc qua `ink_input_progress()` và cập nhật bar.

| Thao tác | Hiển thị trên bar |
|---|---|
| Giữ nút đơn qua `hold_short_ms`, `hold_ms`, `hold_long_ms` | Đổi hình nút theo mốc và hiện command nếu thả |
| Giữ A+B đủ `ab_short_ms` | Báo thả để về Home (`HOLD_AB_SHORT`) |
| Giữ A+B tới `ab_long_ms` | Đếm ngược tắt nguồn (`HOLD_AB_LONG`) |
| Giữ nút đơn dưới `hold_short_ms` | Không hiện (tránh vẽ thừa khi thời gian giữ xấp xỉ thời gian quét panel) |

### IMU

IMU chỉ dùng khi máy đang thức (gõ, úp mặt, xoay màn), không dùng để wake. Driver IMU khai báo khả năng tự nhận sự
kiện qua `capabilities`; nếu có thì đi đường interrupt giống nút, không có thì `gesture` tự tính từ dữ liệu cảm biến.

## Tham khảo

- OneButton (Arduino): tách đọc chân khỏi logic (`tick(bool level)`), không chép cách gọi `tick()` liên tục và tự đọc
  `millis()`.
- `espressif/button` (ESP-IDF): học cách tổ chức driver theo `operations`, đổi ngưỡng lúc chạy và chặn giữ nút khi khởi
  động; không dùng trực tiếp vì thiếu A+B/modifier cho nút GPIO, logic dính `esp_timer` và quét chu kỳ khi bấm.
