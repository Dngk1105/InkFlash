# Figma → code

## Vấn đề

Màn được thiết kế trong Figma. Chép toạ độ, font và cỡ chữ sang C bằng tay chậm và dễ lệch pixel; panel chỉ có 1 bit mỗi
pixel nên lệch một pixel cũng lộ rõ và cộng debt thừa. Sinh code riêng cho từng màn thì một component sửa một chỗ kéo
theo hàng chục màn, và view sinh ra không nhận được dữ liệu của app.

## Cách xử lý

### Figma chỉ giữ component và bố cục

| Page trong Figma | Chứa gì | Thành gì trong C |
|---|---|---|
| Icons | Icon và glyph của gesture, ghép từ ô vuông nằm đúng pixel | Bitmap 1 bit |
| Kit | Component dùng chung | Mỗi component một hàm và một struct trong `ink_kit` |
| Bố cục | Mỗi màn hai frame: `<view>_portrait` và `<view>_landscape` | Một view: một struct dữ liệu, một hàm vẽ cho cả hai hướng |

Cùng một bố cục với dữ liệu khác (danh sách rỗng, hàng đang sửa...) là một trạng thái, không phải một frame mới.

### Luồng chuyển đổi

```text
 Figma ──pull──► design/figma/snapshot.json ──build──► *.gen.c, *.gen.h ──verify──► ảnh mới so với ảnh chuẩn ──accept──► ảnh chuẩn
                       (lint)                          ink_kit và view             build-render/gallery.html          design/figma/golden
```

| Bước | Việc | Module trong `tools/figma2ink_lib/` |
|---|---|---|
| pull | Đọc REST API, bỏ field thừa, kiểm luật thiết kế, tải ảnh Figma của các frame | `pull.py` |
| build | Đổi snapshot thành lệnh vẽ, gộp các variant, ghi C | `ir.py`, `emit.py` |
| verify | Biên dịch view, `ink_kit` và `ink_ui` thật bằng gcc, vẽ mọi trạng thái, so từng pixel | `verify.py`, `png.py` |
| accept | Chép ảnh mới thành ảnh chuẩn | |

`python tools/figma2ink.py sync` chạy ba bước đầu. Snapshot, trạng thái và ảnh chuẩn nằm trong repo, nên `build` và `verify`
không cần mạng, và mọi thay đổi thiết kế hiện trong diff. `tools/check.py` báo lỗi khi file sinh ra bị sửa tay (hash ở dòng
đầu) hoặc không khớp snapshot.

`verify` so hai thứ: trạng thái với ảnh chuẩn (người làm đã duyệt), và frame bố cục với chính ảnh Figma xuất ra (để phát hiện
Figma và `ink_ui` vẽ khác nhau).

### Component thành hàm C

Hàm nhận `rect` và struct thuộc tính. Toạ độ tính từ cạnh của `rect` theo constraints, nên một component đúng ở mọi bề rộng.

| Trong Figma | Trong C |
|---|---|
| Thuộc tính Text, Boolean | `const char *`, `bool` |
| Variant có tên | Enum |
| Variant toàn số | `uint8_t` |
| Instance swap của icon | `const ink_ui_bitmap_t *`; `nullptr` thì không vẽ |
| Instance swap của glyph | `ink_kit_gesture_t`: tập bit, vẽ chồng mọi glyph trong tập |
| Instance con được expose | Struct con cùng tên layer |
| Constraints Left, Right, Left and right (và Top, Bottom) | Tính từ cạnh trái, phải, hoặc cả hai |
| Auto Layout có chữ Hug | Đo chữ lúc chạy, layer sau đứng tiếp ngay sau |
| Description có `@native` | Chỉ sinh struct và khai báo; hàm viết tay ở `ink_kit_native.cpp` |
| Description có `@size` | View xuất bề rộng và chiều cao của field đó thành macro, để app chia trang hoặc chọn cỡ chữ |

- Lệnh vẽ giống nhau ở mọi variant được sinh một lần; lệnh chỉ có ở vài variant nằm trong `if` theo thuộc tính.
- Variant `orientation` không vào struct: hàm tự biết hướng từ canvas.
- Component dùng `@native` khi hình phụ thuộc phép tính (chia bề rộng thành n đoạn), không vẽ được bằng layer.

### Bố cục thành view

Layer trong frame đặt tên theo quy ước sau thành field của `<view>_data_t`; layer khác là phần tĩnh:

| Tên layer | Loại layer | Field |
|---|---|---|
| `{tên}` | Text hoặc instance | `const char *tên`, hoặc struct của component |
| `?tên` | Bất kỳ | `bool show_tên` |
| `?{tên}` | Text hoặc instance | Cả hai field trên |
| `*tên` | Auto Layout chứa instance của cùng một component | Mảng `tên`, `tên_count`; cỡ mảng là số instance trong Figma |
| `~tên` | Text Hug đứng cuối | Bỏ cả đoạn khi không vừa, không cắt giữa câu |
| `content` | Frame | Vùng của app; toạ độ tính từ đây |
| `system:bar` | Instance | Bỏ qua: bar do `system` vẽ |

- Hai hướng dùng chung một struct, nên field phải cùng tên và cùng kiểu. Field chỉ có ở một hướng thì công cụ cảnh báo và hướng
  kia không vẽ.
- App truyền `rect` là vùng nội dung. Bar ẩn thì `rect` rộng ra và các layer neo hai bên tự co giãn.
- View chỉ vẽ: không acquire, không submit, không giữ state. Intent do scene chọn, vì cùng một view có thể vẽ bằng `PAGE` khi
  mở scene và `TEXT` khi cập nhật nội dung.

### Nơi đặt và tên

`design/figma/manifest.json` ghi page nào chứa gì và mỗi view sinh vào thư mục nào. View của một app nằm trong `views/` của app
đó và tên bắt đầu bằng tên app, để không trùng symbol khi link. View nhiều app dùng nằm trong `ink_kit`, tên thêm tiền tố
`ink_`: frame `kit_list` thành `ink_kit_list_view_draw()`.

Code sinh ra là C23, header có `extern "C"`. `ink_kit` là core module: không include ESP-IDF, có host test.

### Trạng thái

`design/figma/states/<view>.json` là danh sách trạng thái: `name` (tên ảnh chuẩn), `landscape`, `bar` (`null` là ẩn bar), `data`
(key trùng field của struct, mảng tự điền `_count`). Key lạ hoặc giá trị sai kiểu là lỗi. Thêm trạng thái khi một màn có cách hiện
mới cần giữ đúng: chữ dài, danh sách rỗng, bước đang sửa.

### Luật kiểm thiết kế

Gặp lỗi thì `pull` dừng, in tên layer và cách sửa, và giữ nguyên snapshot cũ.

| Luật | Lý do |
|---|---|
| Toạ độ, cỡ, spacing là số nguyên | Panel không vẽ nửa pixel |
| Chỉ màu đặc đen hoặc trắng; không opacity, gradient, effect | Panel 1 bit |
| Text dùng text style có trong `ink_ui`, giữ nguyên line height, canh Top, một style | `ink_ui_text_draw()` vẽ một font từ mép trên |
| Text cố định cao ít nhất một dòng | Thấp hơn thì không dòng nào được vẽ |
| Constraints không dùng Center, Scale | Chữ và hình rơi vào nửa pixel khi bề rộng đổi |
| Auto Layout canh Top left, không Wrap | Vị trí phải tính được bằng phép cộng |
| Stroke canh trong; đường kẻ là Rectangle | Line canh giữa rơi vào nửa pixel |
| Tên component, thuộc tính, field: chữ thường, số, `_` | Thành identifier trong C |
| Mọi thuộc tính gắn vào ít nhất một layer | Thuộc tính thừa thành field không tác dụng |

### Luồng làm việc khi sửa Figma

1. Sửa component ở page Kit hoặc frame ở page Bố cục.
2. Chạy `python tools/figma2ink.py sync`. Trang so sánh tự mở khi có màn đổi.
3. Đúng ý thì chạy `python tools/figma2ink.py accept`, chưa đúng thì sửa tiếp trong Figma.
4. Thêm field mới thì điền nó trong scene và trong `states/`.

### Tham khảo

- Relay (Google): component Figma thành hàm, variant thành enum, ánh xạ component sang code viết tay.
- Roborazzi: ghi ảnh chuẩn, so, xem khác biệt, nhận.
