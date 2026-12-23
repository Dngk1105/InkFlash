# UI: canvas và họa cụ

## Vấn đề

App cần vẽ chữ, hình và bố cục lên frame mà không lặp lại code ghi bit, xuống dòng chữ hay tính toạ độ. Đồng thời app
cần giữ nguyên code vẽ khi panel đổi cỡ, đổi chiều, hoặc thêm pixel format mới.

## Cách xử lý

### App là người vẽ, `ui` là hộp họa cụ

| Việc | Ai làm |
|---|---|
| Acquire frame, quyết định nội dung và chia nhịp, chọn intent, submit | App |
| Ghi pixel, vẽ chữ, đo chữ, chia chữ nhật | `ui` |
| Tìm changed window, chọn waveform, cleanup | `display` |

- `ui` không gọi `ink_display_acquire()` hay `ink_display_submit()`.
- `ui` không giữ danh sách những gì đã vẽ (immediate mode): canvas chỉ trỏ tới pixel của frame.
- `ui` không biết app hay cấu hình người dùng.
- `ui` là core module C++23 có host test trên PC và không include ESP-IDF.

### API C và API C++23

- **`ink_ui.h`:** API C cho view sinh từ Figma (`*.gen.c`) và các nơi gọi C23.
- **`ink_ui.hpp`:** wrapper C++23 `ink::Canvas` (non-owning view trên `ink_ui_canvas_t`) cho code C++ viết tay trong
  `ink_system` và `apps/`.

### Canvas

Canvas gắn một frame với `frame info` (rộng, cao, pixel format), góc rotation và vùng clip (`ink_ui.h`).

| Việc | Nguyên tắc |
|---|---|
| Khởi tạo | Một lần từ `frame info` và góc rotation của app; struct không được di chuyển sau khi init vì backend giữ con trỏ nội bộ |
| Bind | Gắn canvas vào frame vừa acquire (không cấp phát bộ nhớ ảnh); tầng C++23 dùng RAII `FrameLease` để tự bind/unbind |
| Toạ độ | App vẽ theo toạ độ sau rotation; canvas chuyển sang hướng gốc panel khi ghi pixel |
| Clip | Lệnh vẽ ngoài vùng clip không ghi pixel nào |
| Truy cập thẳng | App lấy được con trỏ frame và `frame info` khi cần ghi pixel trực tiếp |

Canvas kiểm pixel format từ `frame info` và từ chối format chưa được hỗ trợ (hiện hỗ trợ `INK_DISPLAY_PIXEL_FORMAT_K1`,
khai báo tại `ink_display_types.h`). Cỡ vùng đệm nội bộ của backend (`INK_UI_CANVAS_SCREEN_BYTES`) sống tại `ink_ui.h`
và được kiểm bằng `static_assert`.

### Họa cụ và ánh xạ màu

Bốn nhóm họa cụ khai báo đầy đủ tại `ink_ui.h`:

- **Primitive:** `fill`, `stroke`, `line`, `bitmap` 1 bit.
- **Paint:** màu mong muốn (`red`, `green`, `blue`) và mode (`COPY` / `XOR`).
- **Text:** đo chữ, vẽ chữ UTF-8 xuống dòng theo từ, giới hạn số dòng, cắt bằng dấu ba chấm
  (dòng cuối điền đầy tới mép như Figma), căn trái/giữa/phải, đếm số byte vừa trong n dòng để chia trang.
- **Ruler:** `inset`, `split` (fixed + flex), `align` thuần số học, không cần canvas.

Paint giữ màu mong muốn để tách app khỏi pixel format. Ánh xạ sang `K1`:

| Độ sáng của màu | `fill` | `stroke`, `line`, text, bitmap |
|---|---|---|
| Đen hoặc trắng | Pixel đen hoặc trắng | Pixel đen hoặc trắng |
| Mức giữa | Pattern dither 4 × 4 theo độ sáng | Đen dưới ngưỡng 50 %, còn lại trắng |

### Font

Font là dữ liệu const trong flash theo định dạng U8g2, sinh bởi các script `tools/u8g2_font*.py` vào
`components/core/ink_ui/fonts/`. Danh sách symbol font (`ink_ui_font_*`), chiều cao dòng và độ phủ ký tự khai báo trực
tiếp tại `ink_ui.h`. Font có dấu chồng cao (như `tiny5_*`) dùng `line_gap` âm để thu gọn khoảng cách dòng.

### U8g2 nằm sau API của `ui`

| Khối | Việc |
|---|---|
| `third_party/u8g2` | Mã nguồn U8g2 (git submodule ghim theo commit) |
| `ink_u8g2` | Component bọc C23 (header có `extern "C"`): chọn file biên dịch và dựng màn ảo trỏ vào frame |
| `ink_ui` | API cho app; gọi `ink_u8g2` qua ranh giới `extern "C"` |

App chỉ thấy API `ink_ui_*` / `ink::Canvas`, không lộ kiểu của U8g2 nên có thể thay backend vẽ mà không sửa app.
Layout pixel của U8g2 khớp trực tiếp với `K1` (pixel trái nhất ở bit cao nhất mỗi byte) nên ghi thẳng vào frame, không
cần bước chép đổi dạng.

## Tham khảo

- U8g2: thư viện đồ hoạ đơn sắc C (BSD 2 điều khoản); giấy phép font đi kèm theo từng font.
- Flipper Zero: mô hình canvas để app tự vẽ trong hàm draw.
