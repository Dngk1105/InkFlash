# Nguyên tắc thiết kế

Luật chung, áp dụng cho mọi module.

## 1. Core module thuần, shell module mỏng

**Vấn đề:** logic khó (wake session, gesture, chấm điểm, policy vẽ màn) mà dính FreeRTOS hay phần cứng thì chỉ test
được trên mạch, và lỗi khó tái hiện.

**Cách xử lý:** phần quyết định viết thành core module thuần logic (C++23 không exception, không RTTI, không heap): nhận event, trả action. Phần đụng tới task,
queue, driver là shell module mỏng bọc bên ngoài.

| Core module | Quyết định gì | Shell module |
|---|---|---|
| `session` | State machine của wake session: wake → active → save → deep sleep | `system`: main queue, gọi driver nguồn |
| `gesture` | Edge của nút, IMU → gesture | `input`: interrupt GPIO, timer |
| `keymap` | Gesture → command theo keymap table | `system`: giữ và lưu keymap table |
| `study` | Hàng thẻ đến hạn, chấm điểm | Port nối storage và đồng hồ |
| `display_policy`, `display_profile`, `frame_slots` | So frame, debt và edge flag của từng pixel, chọn decision, cleanup stage, thời điểm tắt analog power; chọn profile theo band và nhiệt độ; owner của frame | `display`: display task, gọi driver, timer cleanup |

## 2. State thuộc module nào thì chỉ module đó sửa

**Vấn đề:** chỉ có main task giữ state nên không cần lock, nhưng dễ trượt thành biến toàn cục mà hàm nào cũng sửa.

**Cách xử lý:** mỗi module giữ state của mình (biến `static` ở C23, hoặc field `private` của class trong C++23). Module khác muốn đọc hay đổi thì gọi hàm hoặc method public của module đó.

## 3. App chỉ gọi đúng thứ nó cần

App được gọi `system`, `display`, `ui` và service dùng chung (`ink::Services`). App không gọi app khác, không gọi thẳng
`storage` hay `hal`; dữ liệu học đi qua service `study`.

## 4. Một nguồn sự thật cho mỗi thông tin

| Thông tin | Nguồn chính | Nơi khác |
|---|---|---|
| Chân GPIO firmware dùng | Pin map trong `bsp/` | `docs/hardware/boards/` ghi cách đấu dây thật của board; hai bên phải khớp |
| Định dạng bản ghi chấm điểm | Bộ test vector | Docs giải thích; mọi bản code (máy, điện thoại, Kindle) phải chạy qua test vector |
| Thông số linh kiện | `docs/hardware/` | Code không chép lại |

Không gộp hai đoạn code chỉ vì trông giống nhau, nếu chúng sẽ đổi vì những lý do khác nhau.

## 5. Chỉ dựng phần bản hiện tại dùng tới

**Vấn đề:** thiết kế trước cho tính năng tương lai (nhiều app, đồng bộ, giọng nói) dễ sinh code không ai dùng mà vẫn
phải bảo trì.

**Cách xử lý:** chỉ viết interface, struct và module mà bản hiện tại dùng. Với tính năng tương lai, chỉ cần không chặn đường thêm vào
sau. Capabilities của driver chỉ khai báo khả năng đang được dùng.

## 6. Không cấp phát heap sau boot (`core/` và `apps/`)

**Vấn đề:** cấp phát heap động làm phân mảnh RAM nội, dễ rò rỉ bộ nhớ, và deep sleep xoá sạch RAM nên state dài hạn phải qua RTC slot hoặc flash.

**Cách xử lý:** cấm `malloc`, `free`, `new`, `delete` và STL cấp phát heap (`<vector>`, `<string>`, `<map>`, `<unordered_map>`, `<memory>` heap) trong `core/` và `apps/`. Dùng RAII trên stack (`FrameLease`), static pool cỡ cố định và STL không cấp phát heap (`<expected>` với `std::expected`, `std::to_underlying`, `std::array`, `std::span`, `std::optional`, `std::string_view`). `third_party/etl` chỉ nạp khi `study/` hoặc `storage/` cần.

## 7. Chọn cách nối phụ thuộc (DI) theo tầng

**Vấn đề:** interface viết sẵn cho mọi class thêm một tầng gián tiếp mà không ai thay class thật đứng sau; người đọc
phải tìm class thật đó.

**Cách xử lý:** chỉ dùng interface khi có từ hai class thật trở lên đứng sau nó (bản chạy trên mạch và bản giả trên
host, hoặc nhiều app). Chỉ có một class thì gọi thẳng class đó, không qua interface.

| Tầng | Cơ chế DI | Vì sao |
|---|---|---|
| `core/`, `ink_system/`, `apps/` (C++23), khi có từ hai class thật | C++23 interface + constructor injection | Đổi port khi test trên PC (như `study` nhận port giả) |
| Dịch vụ một thực thể (`storage`, đồng hồ) | Link-time DI | Chỉ có một bản thật trên mạch, một bản giả trên host |
| Service nhiều app dùng chung (`ink::Services`) | `main.cpp` dựng, `system` giữ, app lấy qua `ink::system::services()` | App không phụ thuộc app khác, `system` không phụ thuộc module của service |
| HAL đa thực thể (`ink_hal_button`) | Giữ C23 `operations` + `device` | Driver phần cứng viết bằng C23, tạo nhiều thực thể theo board |

## 8. Nhìn chữ ký hàm biết vai trò của object (C++23)

**Vấn đề:** object truyền vào hàm có thể là dữ liệu đọc, object bị sửa, chỗ ghi kết quả hoặc một phụ thuộc. Viết cùng
một kiểu (`T &`, `T *`) thì người đọc phải mở thân hàm mới biết hàm đọc hay ghi object nào. Tham số ra (`T &out`,
`T *out`) khó theo dõi nhất: kết quả không nằm ở dòng gọi.

**Cách xử lý:** mỗi vai trò một cách viết. Áp dụng cho code C++23 (`core/`, `ink_system/`, `apps/`); facade C giữ
tham số ra vì C không trả được `std::expected`.

| Vai trò | Cách viết C++23 | Ví dụ |
|---|---|---|
| Đầu vào | Giá trị, hoặc `const T &` | `bar.on_gesture(const ink_gesture_t &gesture, uint32_t now_ms)` |
| Bị tác động | Method; object bị sửa là `this` | `bar.tick(now_ms)` đổi state của `bar` |
| Đầu ra | `return`: `std::expected`, `std::optional` hoặc struct | `const ink::GestureResult result = machine.feed(event);` |
| Phụ thuộc | Nhận `T &` ở constructor, giữ trong field hậu tố `_` | `FrameLease(canvas)` giữ `canvas_` |

Hàm private cùng gom một kết quả thì ghi vào field của class, không truyền tham số ra giữa chúng. Ví dụ: các bước của
`GestureMachine::feed()` thêm gesture vào field `pending_`; `feed()` xoá `pending_` lúc bắt đầu và trả nó lúc kết thúc.

Biến nhận kết quả ghi rõ kiểu, để người đọc biết kiểu mà không cần mở header:

| Trường hợp | Cách viết | Ví dụ |
|---|---|---|
| Mặc định | Ghi rõ kiểu | `const std::optional<uint8_t> index = gesture_index_of_button(button);` |
| Kiểu dài, dùng nhiều chỗ | Đặt alias bằng `using` cạnh class, rồi dùng alias | `using GestureResult = std::expected<ink_gesture_output_t, ink_gesture_error_t>;` |
| Tên kiểu đã có trên cùng dòng | Được dùng `auto` | `const auto bits = static_cast<uint8_t>(mask);` |
| Lambda | Bắt buộc `auto` (kiểu không có tên) | `const auto keep_earlier = [&deadline](...) { ... };` |
