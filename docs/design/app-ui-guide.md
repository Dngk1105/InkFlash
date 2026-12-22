# Thiết kế UI và viết app cho panel e-ink

## Vấn đề

Một màn menu thiết kế theo thói quen LCD thường đảo màu cả hàng bằng intent `UI`. Mỗi lần thanh chọn rời rồi quay lại
một mục, mọi pixel trong hàng đó đều cộng debt nhanh gấp đôi. Khi chạm debt ceiling, display buộc phải cleanup fast cả
hàng hoặc cleanup strong chớp toàn màn. Trong khi đó, một mũi tên nhỏ cạnh lề dù cùng mức debt nhưng chỉ lắc rất ít
pixel và ít gây khó chịu.

Panel e-ink khác LCD ở ba điểm:

- Thời gian quét chậm hơn nhiều so với LCD; panel chỉ đổi khi được vẽ và giữ nguyên hình khi mất nguồn.
- Mỗi lần đổi màu để lại một phần điện tích dư (xám, viền, bóng mờ), được display theo dõi thành debt và làm sạch bằng
  cleanup; cleanup mạnh nhất chớp cả màn.
- Cách app bố trí pixel quyết định tốc độ tích debt và tần suất chớp. Display không sửa thay một thiết kế đổi quá nhiều
  pixel.

Tài liệu này là hướng dẫn chọn intent/flag và thiết kế bố cục cho app. Cơ chế bên dưới xem
`docs/design/display/display.md`, họa cụ xem `docs/design/ui.md`, vòng đời app xem `docs/design/app-framework.md`.

## Cách xử lý

### Những gì app cần biết về display

Các thông số mặc định (số frame, trọng số debt, debt ceiling, ngưỡng `debt_page`, `active_ms`, `fast_limit`, thời gian
cleanup stage, `auto_ui_percent`) sống tại `ink_frame_slots.h`, `ink_display_policy.h`, `ink_display.h` và
`ink_display_options.c`. App không chép cứng các con số này vào logic.

| Khái niệm | Ý nghĩa với app |
|---|---|
| Frame | Ảnh 1 bit cả màn theo `frame info` (`ink_display_frame.h`). Frame vừa acquire đã chứa sẵn ảnh của lần submit trước |
| Intent | App khai loại nội dung (`AUTO`, `TEXT`, `UI`, `PAGE`); display chọn preset tương ứng |
| Flag | Yêu cầu thêm cho một frame (`DEFER_CLEANUP`, `REDRAW_WINDOW`; `BEFORE_SLEEP` chỉ `system` dùng) |
| Debt và debt ceiling | Mỗi pixel đổi màu cộng `debt_weight` của intent; sắp vượt ceiling thì display cleanup ngay trong lần vẽ. Frame `UI` chỉ cộng tới `debt_ui_max` nên không tự gây chớp |
| Active period | Frame tới liên tục trong `active_ms` khiến display ưu tiên cleanup fast thay cho cleanup strong |
| Cleanup strong | Chớp cả màn, làm sạch toàn bộ pixel và đưa debt về 0 |
| Cleanup fast | Lắc các pixel bẩn trong changed window và vẽ luôn frame mới |
| Cleanup khi idle | Không có frame mới trong `strong_ms` mà còn debt thì display tự chạy cleanup strong |

Display tự quản lý mọi việc làm sạch. App không vẽ xen kẽ frame trắng/đen để "xoá bóng" và không tự đặt timer cleanup:
hai việc đó cộng debt và gây chớp thừa.

### Một vòng vẽ của app

1. App nhận command (không biết nút vật lý), cập nhật state của scene.
2. App acquire frame (đã chứa ảnh cũ) và bind canvas (qua `FrameLease` hoặc `ink::draw_frame()`).
3. Chỉ vẽ lại phần nội dung thay đổi; phần không đổi giữ nguyên.
4. App submit với intent và flag phù hợp.

Quy tắc khi submit:

- Tô lại cả màn rồi vẽ y hệt cũng không cộng thêm debt (display so với shown frame), nhưng vẽ lệch dù 1 pixel sẽ cộng
  debt cho pixel đó.
- Không cần tự chống submit dồn dập: frame pending cũ bị drop khi có frame mới hơn.
- Frame giống hệt shown frame không gây DRF và không cộng debt.
- Một frame mang một intent; màn lẫn chữ và nút thì chọn intent của phần quan trọng hơn hoặc tách hai nhịp.

### Chọn intent và flag

| Tình huống | Intent | Flag |
|---|---|---|
| Di chuyển con trỏ, đổi mục chọn trong menu | `UI` | |
| Lật thẻ, sang trang chữ trong cùng scene | `TEXT` | |
| Mở scene mới, quay lại scene trước (`BACK`) | `PAGE` | |
| Mở hoặc đóng popup đè lên nội dung | `UI` hoặc `TEXT` | `REDRAW_WINDOW` |
| Chuỗi frame phải hiện liền mạch (đếm ngược, hiệu ứng) | Theo nội dung | `DEFER_CLEANUP` ở các frame đầu, bỏ ở frame cuối |
| Không chắc | `AUTO` | |

- **`AUTO`:** chọn `UI` khi changed window nhỏ hơn `auto_ui_percent` diện tích panel, ngược lại chọn `TEXT`.
- **Vẽ và xoá cùng intent:** con trỏ, glyph hoặc dấu chọn vẽ bằng `UI` thì xoá cũng bằng `UI`. Để frame `TEXT` xoá hộ thì
  hai waveform kéo mực khác thời gian, điện tích của pixel lệch dần.
- **Vẽ hai nhịp:** với màn có cả viền và chữ (ví dụ mặt thẻ), submit viền với `UI` để phản hồi nhanh, sau đó gọi
  `ink::system::wait_report()` và vẽ chữ với `TEXT` trong `after_report()`. Không tự chờ bằng delay.
- **`REDRAW_WINDOW`:** popup nền đen đè lên chữ đen tạo chuyển tiếp đen → đen nên chữ cũ hiện mờ nếu không lắc pixel
  (đo trên BB0). Đặt flag ở cả frame mở và frame đóng popup. Không lạm dụng cho thay đổi thường vì mỗi lần dùng đều tính
  vào bộ đếm `fast_limit` dẫn tới cleanup strong.

### Design system cho panel 1 bit

- **Lưới theo `x_align`:** đặt mép trái và mép phải của thành phần hay đổi (con trỏ, ô chọn, vùng chữ đổi) trên bội của
  `capabilities.x_align` (`ink_hal_display.h`) để không kéo pixel thừa vào changed window.
- **Màu và dither:** chỉ có đen và trắng; màu xám do canvas dựng pattern dither theo paint (`ink_ui.h`), app không tự
  vẽ chấm.

| Dùng | Nên | Tránh |
|---|---|---|
| Chữ | Đen trên trắng | Chữ xám (bị làm tròn đen/trắng theo ngưỡng 50 %) |
| Nền, khối lớn | Trắng; đen đặc khi cần nhấn | Dither gần bàn cờ (50 %) diện rộng đặt phía trên khối đen: đo trên BB0, khối đen ở hàng quét sau (phía cáp FPC) bị xám khi vẽ `TEXT`/`UI` |
| Phân vùng | Đường viền mảnh, khoảng trắng | Sọc ngang 1 px diện rộng (cùng hiện tượng như dither 50 %) |

- **Giữ ít pixel đổi màu:** dù debt tính theo từng pixel, diện tích đổi quyết định vùng bị lắc khi cleanup fast và độ
  lộ bóng mờ.

| Thành phần | Nên | Tránh |
|---|---|---|
| Mục đang chọn | Mũi tên, chấm, hoặc viền đậm quanh mục | Đảo màu đen kín cả hàng |
| Tiến độ | Thanh mảnh, tô thêm đoạn mới mỗi bước | Vẽ lại cả thanh mỗi bước |
| Số đếm | Vùng số cố định, chỉ đổi chữ số | Đổi bố cục khi số đổi độ dài |
| Popup | Viền và nền trắng, vị trí cố định; dùng `REDRAW_WINDOW` | Popup nền đen lớn mở đóng liên tục |

- **Bố cục ổn định giữa các scene:** giữ cố định tiêu đề, chân trang và lề ở mọi scene để đổi scene ít đổi màu và ít
  chạm ngưỡng cleanup strong của `PAGE`.
- **Chữ:** dùng họa cụ chữ của `ui` để tự xuống dòng, cắt dấu ba chấm và căn lề; danh sách font xem `ink_ui.h`.

### Khi nào màn chớp

Thiết kế app sao cho lần chớp rơi vào lúc đổi scene hoặc khi idle, tránh rơi vào lúc người dùng đang đọc.

| Màn chớp khi | Ai gây | App làm gì |
|---|---|---|
| Idle đạt `strong_ms` mà còn debt | `display` | Không làm gì: đây là cơ chế làm sạch chính |
| `PAGE` khi debt đạt `debt_page`, hoặc đạt `fast_limit` | `display` | Dùng `PAGE` khi chuyển scene |
| Vượt debt ceiling ngoài active period | `display` | Giảm số pixel đổi ở mỗi lần bấm |
| Đạt `fast_limit` lần cleanup fast liên tiếp | `display` | Không đặt `REDRAW_WINDOW` cho thay đổi thường |
| Trước khi ngủ mà còn debt | `system` | Không làm gì |
| Cold boot, sau lỗi vẽ hoặc brownout | `display` | Không làm gì |

App không tắt được debt ceiling, chỉ có thể hoãn cleanup stage khi idle bằng `DEFER_CLEANUP`.

### Kiểm tra một màn trước khi xong

1. Chạy mọi thao tác chính liên tục trên board và đếm số lần chớp cả màn.
2. Để idle đủ `strong_ms` cho cleanup strong chạy, kiểm tra vùng đen gần cáp FPC phải đen đều như vùng phía trên.
3. Mở và đóng mọi popup nhiều lần: không còn chữ mờ dưới vùng popup.
4. Chụp màn bằng `tools/vision_test/capture.py` để đối chiếu trước và sau thay đổi.
