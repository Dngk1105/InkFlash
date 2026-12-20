# Figma → code

## Vấn đề

Màn của app được thiết kế trong Figma. Chép toạ độ, font và cỡ chữ sang C bằng tay chậm, dễ lệch pixel và phải chép lại
mỗi khi sửa thiết kế. Panel chỉ có 1 bit mỗi pixel, nên lệch một pixel cũng lộ rõ và cộng debt thừa.

## Cách xử lý

### Một màn Figma là một view sinh lại, không sửa tay

View là hàm C vẽ một màn Figma lên canvas. Công cụ sinh view đọc Figma rồi ghi ba file vào thư mục `views/` của app:

```text
components/apps/ink_app_<app>/
  scene_<màn>.cpp (hoặc .c)          viết tay: command, scene state, chọn intent, acquire, submit
  views/<app>_<màn>_view.gen.c       sinh từ Figma (C23)
  views/<app>_<màn>_view.gen.h       sinh từ Figma: struct dữ liệu và prototype (có extern "C" guard)
  views/<app>_<màn>_view.sample.json sinh từ Figma: dữ liệu mẫu cho host renderer
```

- **Quy ước tên:** frame màn trong Figma phải tên `<app>_<màn>`; view sinh ra tên `<app>_<màn>_view`. Tiền tố app ngăn
  trùng symbol toàn cục khi hai app có cùng tên màn. `tools/figma2ink.py` và `tools/check.py` đều từ chối view lệch tiền
  tố.
- **Ranh giới C23/C++23:** `.gen.c` và `.gen.h` sinh dưới dạng C23; `.gen.h` bọc khai báo trong `#ifdef __cplusplus
  extern "C"` guard để scene C++23 gọi trực tiếp.
- **Cơ chế hash chống sửa tay:** dòng đầu của `.gen.c` và `.gen.h` ghi nguồn Figma (file key, node, version) và hash:

  ```c
  /* Generated from Figma: AbCdEf123 node 12:34 (version 2087441375); hash: sha256:4fc2079e9c812221 */
  ```

  Hash là 16 chữ số hex đầu của SHA-256 trên nội dung từ dòng 2 tới hết, tính **sau** khi chạy `clang-format`.
  `tools/check.py` tính lại hash và báo lỗi nếu file bị sửa tay. File mẫu viết tay trong `templates/` ghi `hash: none`
  để bỏ qua kiểm hash.
- Hành vi (command, scene state, intent, acquire, submit) nằm trong scene viết tay. View chỉ vẽ.

### View là hàm C gọi `ink_ui`

View gọi thẳng các họa cụ của `ui` (`ink_ui.h`), không có bảng layout hay bộ đọc chạy trên máy.

- Đọc và debug được như code viết tay.
- Host renderer biên dịch thẳng file `.gen.c` cùng `ink_ui` thật để so ảnh với Figma.
- View không acquire, không submit và không giữ state.

### Dữ liệu động khai báo bằng tên layer

Layer đặt tên theo quy ước sau thành field của struct `<view>_data_t` trong `.gen.h`; layer khác là phần tĩnh:

| Tên layer | Loại layer | Field sinh ra | Ví dụ |
|---|---|---|---|
| `{tên}` | Text | `const char *tên` | `{front}` → `const char *front` |
| `?tên` | Bất kỳ | `bool show_tên`; `false` thì không vẽ layer đó | `?empty_hint` → `bool show_empty_hint` |
| `*tên` | Frame Auto Layout chứa các hàng giống nhau | Mảng struct của một hàng (cỡ = số hàng vẽ trong Figma) kèm `uint8_t tên_count` | `*rows` có 6 hàng → `rows[6]`, `rows_count` |

Quy tắc cho `*tên`:

- Hàng đầu tiên là hàng mẫu; các hàng còn lại dùng để đếm số hàng tối đa và làm dữ liệu mẫu.
- Struct một hàng tên `<view>_<tên>_row_t`; macro giới hạn mảng tên `<VIEW>_<TÊN>_MAX`.
- Hàng mẫu phải hiện mọi layer `?tên` của nó; các hàng sau được phép ẩn `?tên` để làm dữ liệu mẫu.

### Scene chọn intent, view chia part

Figma không ghi intent vì intent thuộc về hành vi: cùng một view có thể vẽ bằng `PAGE` khi mở scene và `TEXT` khi cập
nhật nội dung.

Frame con cấp một của màn có tên `part:<tên>` sinh thêm hàm `<view>_draw_<tên>()` bên cạnh `<view>_draw()`. Scene dùng
các hàm part để vẽ hai nhịp (ví dụ submit viền với `UI`, chờ report, rồi vẽ chữ với `TEXT`).

### Bảng ánh xạ Figma → `ink_ui`

| Figma | `ink_ui` |
|---|---|
| Frame Auto Layout dọc / ngang | `ink_ui_rect_split()` (`INK_UI_AXIS_COLUMN` / `INK_UI_AXIS_ROW`) |
| Con Fixed / Hug | `ink_ui_length_t.fixed` (Hug dùng cỡ Figma tính sẵn) |
| Con Fill | `ink_ui_length_t.flex = 1` |
| Item spacing | Tham số `gap` của `ink_ui_rect_split()` |
| Padding đều hai phía | `ink_ui_rect_inset()` |
| Padding lệch | Rect tính sẵn bằng số |
| Căn con trong frame | `ink_ui_rect_align()` |
| Layer đặt tự do | Rect tính sẵn theo frame cha |
| Rectangle có fill | `ink_ui_fill()` kèm `radius` |
| Stroke canh trong | `ink_ui_stroke()` kèm `thickness` |
| Line ngang / dọc dày 1 px | `ink_ui_line()`; dày hơn 1 px dùng `ink_ui_fill()` |
| Text | `ink_ui_text_draw()` (font, căn ngang, `max_lines`, `line_gap`) |
| Vector, icon | Bitmap 1 bit `INK_UI_BITMAP_FORMAT_MASK1`, `static const` trong `.gen.c`, vẽ bằng `ink_ui_bitmap()` |
| Màu đen / trắng / xám (R = G = B) | `INK_UI_PAINT_BLACK`, `INK_UI_PAINT_WHITE`, `INK_UI_PAINT_GRAY(level)` |

Danh sách text style ánh xạ sang font `ink_ui` nằm tại `FONTS` trong `tools/figma2ink.py` và `ink_ui.h`. Cách tạo và
cài font pixel trên máy thiết kế xem `docs/design/figma-setup.md` và `tools/README.md`.

### Luật kiểm thiết kế

Công cụ sinh view kiểm tra trước khi sinh; gặp **lỗi** thì dừng và không ghi file, gặp **cảnh báo** vẫn sinh và in ra:

| Luật | Mức | Lý do |
|---|---|---|
| Cỡ frame màn khớp kích thước panel dọc hoặc ngang (theo `SIZES` trong `tools/figma2ink.py`) | Lỗi | Cỡ panel |
| Tên frame phải là `<app>_<màn>` | Lỗi | Tránh trùng symbol khi link |
| Toạ độ và cỡ layer phải là số nguyên | Lỗi | Panel không vẽ nửa pixel |
| Text style phải tồn tại trong danh sách font của `ui` | Lỗi | Firmware không có font đó |
| Cấm màu không xám (R, G, B khác nhau), gradient, opacity < 100 %, effect | Lỗi | Panel 1 bit không vẽ được |
| Cấm chữ màu xám | Lỗi | Chữ xám bị làm tròn đen/trắng theo ngưỡng 50 % |
| Cấm stroke canh giữa hoặc canh ngoài | Lỗi | `ink_ui_stroke()` chỉ vẽ vào trong |
| Text `{tên}` không được để Hug hoặc Auto height | Lỗi | Cỡ chữ động không biết trước lúc sinh |
| Cấm text căn dọc giữa/dưới (trừ cao đúng 1 dòng), letter spacing ≠ 0, nhiều style | Lỗi | `ink_ui_text_draw()` vẽ từ mép trên, một font |
| Cấm ẩn layer `?tên` trong frame Auto Layout | Lỗi | Figma dồn chỗ trống khác view, làm lệch ảnh mẫu |
| Cấm Line lệch nửa pixel | Lỗi | Dùng Rectangle 1 px thay cho Line |
| Cấm kiểu layer ngoài bảng ánh xạ (ảnh, video, wrap, stroke/bo góc không đều) | Lỗi | `ink_ui` không có họa cụ tương ứng |
| Mép trái/phải của layer động (`{}`, `?`, `*`) không nằm trên bội của `x_align` | Cảnh báo | Display căn changed window theo `x_align` |
| Fill xám có corner radius | Cảnh báo | Fill dither bỏ qua radius |
| Stroke, line màu xám | Cảnh báo | Bị làm tròn đen/trắng theo ngưỡng 50 % |

### Cách sinh code và màn ngang

- Thứ tự vẽ theo thứ tự layer trong Figma (layer dưới vẽ trước). Layer ẩn không bắt đầu bằng `?` được bỏ qua.
- Hàm part tô nền bằng fill của frame part (hoặc fill của màn nếu part không có fill). `<view>_draw()` tô nền màn rồi
  gọi các hàm part theo thứ tự.
- Công cụ mô phỏng lại phép chia `ink_ui_rect_split()` để chỉ dùng slot khi khớp chính xác số học của `ink_ui`; trường
  hợp lệch trục ngang dùng `ink_ui_rect_align()`, còn lại ghi rect bằng số để view luôn khớp Figma.
- Layer bên trong hàng của `*tên` ghi toạ độ tương đối theo rect hàng.
- `.gen.h` xuất `<VIEW>_WIDTH` và `<VIEW>_HEIGHT` theo hướng màn. View ngang vẽ theo toạ độ ngang như Figma; app dùng
  view ngang phải khởi tạo canvas với `INK_UI_ROTATION_90` hoặc `INK_UI_ROTATION_270` (`ink_ui.h`).

### Công cụ CLI và host renderer

- **Sinh view (`tools/figma2ink.py`):** đọc qua Figma REST API (cần biến môi trường `FIGMA_TOKEN`, quyền File content:
  Read-only) hoặc từ thư mục snapshot đã lưu (không cần mạng). Tra tham số đầy đủ bằng `python tools/figma2ink.py --help`
  và `tools/README.md`.
- **Host renderer (`tools/render_view.py`):** biên dịch `.gen.c` cùng `ink_ui` thật bằng `gcc`/`g++` trên PC (cấu hình
  CMake tại `tools/render_view/`) và vẽ ra PNG/PBM từ `<view>.sample.json` hoặc file JSON tuỳ chọn để so với ảnh
  Figma. Tra tham số bằng `python tools/render_view.py --help` và `tools/README.md`.
- **Quy tắc dữ liệu JSON cho renderer:** key khớp field của struct `<view>_data_t`; mảng tự điền `<tên>_count` nếu
  thiếu; key lạ hoặc vượt `<VIEW>_<TÊN>_MAX` gây lỗi biên dịch. Renderer tự xoay ảnh view ngang về đúng hướng Figma.
- **Snapshot và template kiểm tra tự động:** `tools/figma2ink/` chứa snapshot mẫu (`fixture/`, `fixture_wide/`,
  `fixture_figma/`); `templates/components/ink_app_example/views/` chứa `example_view` viết tay (`hash: none`).
  `tools/build_all.py` tự sinh và render các mẫu này để ngăn công cụ hỏng âm thầm.

### Luồng làm việc

1. Thiết kế màn trong Figma theo design system của panel (xem `docs/design/figma-setup.md`).
2. Chạy `python tools/figma2ink.py` để kiểm luật thiết kế, lưu snapshot và sinh `.gen.c`, `.gen.h`, `.sample.json`.
3. Chạy `python tools/render_view.py` để vẽ view ra ảnh và so lệch pixel với `figma.png`.
4. Build firmware, nạp board và đối chiếu thực tế bằng `tools/vision_test/capture.py`.
