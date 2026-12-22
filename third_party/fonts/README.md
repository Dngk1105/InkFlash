# Font lưu trữ

| File | Family trong Figma | Dùng cho text style | Nguồn | Giấy phép |
|---|---|---|---|---|
| `figma/unifont-vi-18.0.01.ttf` | Unifont | `unifont_vi_16` | GNU Unifont 18.0.01, qua `tools/figma2ink/make_unifont_ttf.py` | OFL 1.1 hoặc GPL 2+ có Font Embedding Exception |
| `figma/fixed-6x10.ttf` | Fixed 6x10 | `fixed_10` | `u8g2_font_6x10_tf`, qua `tools/figma2ink/make_u8g2_ttf.py` | `third_party/u8g2/LICENSE` |
| `figma/tiny5-ink.ttf` | Tiny5 Ink | `tiny5_8`, `tiny5_16`, `tiny5_24` | `ink_ui_font_tiny5_8.c`, qua `tools/figma2ink/make_u8g2_ttf.py` | OFL 1.1, `tiny5/OFL.txt` |
| `figma/ink-sans-*.ttf` | Ink Sans 12, 14, 16, 20; Bold ở cỡ 14, 16, 20 | `sans_<cỡ>`, `sans_<cỡ>_bold` | `andika/`, qua `tools/u8g2_font_raster.py --ipa` rồi `tools/figma2ink/make_u8g2_ttf.py` | OFL 1.1, `andika/OFL.txt` |
| `figma/ink-serif-*.ttf` | Ink Serif 16, 28, 36, 72 (cỡ 72 chỉ có chữ số) | `serif_<cỡ>` | `charis/`, như trên, không có `--ipa` | OFL 1.1, `charis/OFL.txt` |
| `andika/Andika-*.ttf`, `charis/CharisSIL-Regular.ttf` | (không dùng trực tiếp trong Figma) | | Google Fonts `ofl/andika`, `ofl/charissil`, font gốc | OFL 1.1 |
| `tiny5/Tiny5-VF.ttf` | Tiny5 (không dùng trong Figma) | | Google Fonts `ofl/tiny5`, font variable gốc, giữ để tham khảo | OFL 1.1, `tiny5/OFL.txt` |

OFL giữ riêng các tên "Andika", "Charis" và "SIL": font sinh ra từ hai font này phải mang tên khác, nên đặt là Ink Sans và
Ink Serif.

Cài trên máy mới: chuột phải từng file trong `figma/` → Install, rồi thoát hẳn và mở lại Figma. Cỡ chữ và line height:
`docs/design/figma-setup.md`.
