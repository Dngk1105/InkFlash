# Font lưu trữ

| File | Family trong Figma | Dùng cho text style | Nguồn | Giấy phép |
|---|---|---|---|---|
| `figma/ink-sans-*.ttf` | Ink Sans 12, 14, 16, 20; Bold ở cỡ 14, 16, 20 | `sans_<cỡ>`, `sans_<cỡ>_bold` | `andika/`, qua `tools/u8g2_font_raster.py --ipa` rồi `tools/figma2ink/make_u8g2_ttf.py` | OFL 1.1, `andika/OFL.txt` |
| `figma/ink-serif-*.ttf` | Ink Serif 16, 28, 36, 72 (cỡ 72 chỉ có chữ số) | `serif_<cỡ>` | `charis/`, như trên, không có `--ipa` | OFL 1.1, `charis/OFL.txt` |
| `andika/Andika-*.ttf`, `charis/CharisSIL-Regular.ttf` | (không dùng trực tiếp trong Figma) | | Google Fonts `ofl/andika`, `ofl/charissil`, font gốc | OFL 1.1 |

OFL giữ riêng các tên "Andika", "Charis" và "SIL": font sinh ra từ hai font này phải mang tên khác, nên đặt là Ink Sans và
Ink Serif.

Cài trên máy mới: chuột phải từng file trong `figma/` → Install, rồi thoát hẳn và mở lại Figma. Cỡ chữ và line height:
`docs/design/figma-setup.md`.
