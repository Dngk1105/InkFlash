# Thiết lập Figma cho pixel art

## Vấn đề

Panel 240 × 416, 1 bit mỗi pixel. Figma mặc định làm việc với vector và nửa pixel: chữ Inter làm mờ viền, fill gradient và
shadow không vẽ được trên panel. File Figma chưa cấu hình thì `tools/figma2ink.py` báo lỗi hoặc ảnh Figma lệch ảnh do
firmware vẽ.

## Cách xử lý

### Font

Text style trong Figma đặt tên đúng tên font của `ink_ui`: `sans_<cỡ>`, `sans_<cỡ>_bold`, `serif_<cỡ>`. Font Figma tương ứng là
`Ink Sans <cỡ>`, `Ink Sans <cỡ> Bold`, `Ink Serif <cỡ>`; mỗi cỡ là một font riêng. File font nằm ở `third_party/fonts/figma/`.

- Cỡ chữ trong Figma luôn là 16, cỡ thật nằm trong tên font. Font sinh từ bitmap của firmware với units per em 1024, một em là
  16 pixel font, nên cỡ 16 vẽ 1 pixel font thành 1 pixel. Units per em không phải lũy thừa của 2 thì Figma đặt glyph lệch 1/8 px
  từ khoảng ký tự thứ 13 của dòng, chữ có viền xám.
- Line height của từng font khai báo ở `FONTS` trong `tools/figma2ink_lib/ir.py` và đã đặt sẵn trong text style. Đổi line height
  trên layer là lỗi: `ink_ui` xếp dòng theo font.
- Letter spacing 0, một style trong một text.
- Cỡ khác thì sinh font mới: `tools/u8g2_font_raster.py` tạo file `.c`, `tools/figma2ink/make_u8g2_ttf.py` giải mã chính file đó
  thành TTF. Nhờ vậy glyph trong Figma trùng bitmap trên panel.
- Cài font: chuột phải file TTF → Install, thoát hẳn rồi mở lại Figma. Figma bản web thì upload font vào file hoặc team.

### Grid và toạ độ

1. Frame màn: 240 × 416 (dọc) hoặc 416 × 240 (ngang).
2. Layout grid: Grid, size 1, để mọi layer nhảy theo pixel.
3. View → Pixel Grid bật, View → Snap to pixel grid bật. Zoom từ 800 % trở lên thì thấy từng pixel.
4. Nudge: Preferences → Nudge amount `1` và `8` (Shift + mũi tên).
5. Mọi X, Y, W, H là số nguyên. Layer sau khi scale hoặc rotate dễ ra số lẻ: kiểm cột X, Y trong panel Design.
6. Đường kẻ: Rectangle cao hoặc rộng 1 px, không dùng Line.
7. Constraints: layer kéo dài theo màn đặt Left and right; giá trị canh phải đặt Right. Component dùng ở nhiều bề rộng nhờ hai
   constraints này.

### Màu

Chỉ đen và trắng, lấy từ variable. Không opacity, shadow, blur.

### Icon và glyph

- Mỗi icon là một component set `icon/<tên>` có variant `size`; mỗi glyph là một variant trong `gesture/<hướng>_<cỡ>`.
- Hình ghép từ Rectangle đen nằm đúng pixel, lưới 5 × 5 ô: cỡ 15 mỗi ô 3 px, cỡ 20 mỗi ô 4 px. Công cụ gom các ô thành một
  bitmap.
- Đổi PNG pixel art thành SVG để kéo vào Figma: `tools/figma2ink/png2svg.py`.

### Kiểm sau khi sửa

Chạy `python tools/figma2ink.py sync`. Mục "Code vẽ khác Figma" trong trang so sánh phải trống: có màn ở đó nghĩa là Figma đang
hiện một hình mà panel không vẽ giống được.
