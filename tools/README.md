# InkFlash Tools

Thư mục chứa các công cụ phát triển phần cứng và phần mềm của dự án InkFlash.

## Danh sách công cụ

- `new.py`: tạo khối mới từ template (`python tools/new.py core <tên> --design docs/design/<file>.md`).
- `sync_docs.py`: đồng bộ tự động bảng component trong `docs/architecture.md`, `docs/generated/api-index.md`, `docs/generated/status.md` và đánh dấu trạng thái sơ đồ HTML trong `docs/generated/visuals-status.md` (`python tools/sync_docs.py --apply`; `--check` chỉ kiểm tra; `--mark-visuals-reviewed` xác nhận sau khi cập nhật đồng loạt các file `.html`).
- `check.py`: kiểm tra quy ước code, API cấm, cấm heap, định dạng, thuật ngữ, link nội bộ trong `docs/`, đồng bộ docs tự sinh và drift gate (`python tools/check.py --diff`; hỗ trợ `--staged`, `--strict-diff`, `--no-format`).
- `terms.py`: kiểm tra và đổi tên thuật ngữ/identifier theo `docs/glossary.yaml` (`python tools/terms.py check`, `python tools/terms.py rename [--apply]`).
- `profile_gen.py`: kiểm và sinh danh sách profile bảng sóng của driver màn từ `components/drivers/ink_drv_uc8253/profiles/profiles.json` (`python tools/profile_gen.py`; `--list` in danh sách; `--blob <tên> -o <file>.inkw` gói một profile cho firmware test ở nhánh `bench`).
- `fix_compile_commands.py`: xoá cờ `-m*`, `-f*` khỏi `build/compile_commands.json` để clangd hết báo "Unknown argument"; `idf.py build` tự chạy nó.
- `render_view.py`: host renderer, vẽ một view `.gen.c` trên PC ra PNG hoặc PBM để so với Figma (`python tools/render_view.py example_view`; xem `docs/design/figma-to-code.md`).
- `figma2ink.py`: công cụ sinh view, đọc một frame Figma (link hoặc snapshot) rồi ghi `.gen.c`, `.gen.h`, `.sample.json` (`python tools/figma2ink.py <link> --app <app> --save <thư mục>`; cần `FIGMA_TOKEN` khi đọc link; xem `docs/design/figma-to-code.md`). `figma2ink/make_unifont_ttf.py` tạo font Unifont TTF cho máy thiết kế.
- `figma2ink/png2svg.py`: đổi PNG pixel art 1 bit (đen, trắng, trong suốt) thành SVG vector để kéo vào Figma (`python tools/figma2ink/png2svg.py assets/pixel/mascot/*.png -o build-render/svg`). PNG gốc nằm trong `assets/pixel/`.
- `u8g2_font.py`: chép một font của U8g2 ra file `.c` trong `components/core/ink_ui/fonts/`.
- `u8g2_font_ttf.py`, `u8g2_font_raster.py`: sinh font `.c` từ font pixel nét thẳng, hoặc từ font có đường cong (FreeType vẽ 1 bit, giải mã lại để so từng pixel).
- `gate.py`: các cổng chất lượng: clang-tidy, host test (GCC, rồi Clang với sanitizer), stack frame, DIRAM và Stop hook. Chạy cả bộ bằng `pre-commit run --all-files`; nợ có sẵn nằm trong `gate_debt.json` và chỉ được giảm.
- `build_all.py`: chạy check, clang-tidy, host test, host renderer với view mẫu, sinh và vẽ view từ snapshot Figma mẫu, build `templates/` và firmware, kiểm stack frame và DIRAM (chạy trong terminal ESP-IDF).
- `vision_test/`: bộ công cụ kiểm thử thị giác thời gian thực cho màn hình e-ink từ camera iPhone qua cáp Lightning hoặc Webcam. Xem chi tiết tại `tools/vision_test/README.md`.
