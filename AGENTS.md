# InkFlash

Máy học flashcard bỏ túi: ESP32-S3, màn e-ink, 2 nút, chạy pin. ESP-IDF v6.1 + FreeRTOS.
Bản cũ: tag `skeleton-v2`, `demo-v0`.

File này là luật chung cho mọi agent (Claude, Antigravity, Codex, Gemini). Luật riêng của Claude nằm trong `CLAUDE.md`.

## Đọc gì

Không đọc hết `docs/`. Bắt đầu từ `docs/architecture.md`: toàn cảnh, bảng component tự sinh, rồi bảng "Gặp vấn đề thì đọc file nào". Tra nhanh header, tag việc dở và trạng thái sơ đồ HTML trong `docs/generated/api-index.md`, `docs/generated/status.md` và `docs/generated/visuals-status.md`.

## Luật

- Không commit nhánh `main` nếu chưa được người làm cho phép.
- Repo được AI hỗ trợ viết khi người làm yêu cầu; người làm duyệt và tối ưu. Đầu phiên kiểm tra MCP kết nối được trước khi trả lời.
- **Mô hình docs 3 tầng (Single Source of Truth — đã chốt):**
  - `docs/design/*.md` chỉ giữ *Why*, luồng hệ thống, ranh giới, bất biến; không chép hằng số/cỡ struct/chữ ký hàm từ code sang docs.
  - Chi tiết API, hằng số, cỡ slot, `WARN`/`REVIEW`/`TODO` sống duy nhất trong header/code (`include/*.h*`).
  - Các bảng tổng hợp (`docs/architecture.md` khối `AUTO`, `docs/generated/*.md`) do `python tools/sync_docs.py --apply` tự sinh, cấm sửa tay.
- **Quy tắc cho file sơ đồ & simulator `.html`:** Không tự ý sửa lẻ tẻ file `.html` mỗi khi đổi code. Khi code/header liên quan thay đổi, `tools/sync_docs.py --apply` tự động đánh dấu `MARKED` trong `docs/generated/visuals-status.md`. Chỉ cập nhật đồng loạt các file `MARKED` khi người làm ra lệnh trực tiếp, sau đó chạy `python tools/sync_docs.py --mark-visuals-reviewed`.
- **Nhịp đồng bộ 2 pha:** Chốt contract ngắn trước khi code; code và test xong thì chạy `python tools/sync_docs.py --apply` và `python tools/check.py --diff` một lần để soát đúng các file `Design:` bị ảnh hưởng bởi thay đổi public boundary.
- Kiến trúc chốt cùng người làm từng phần. Chưa chốt thì bàn trong chat, không ghi vào docs.
- Thông số phần cứng chưa có trong `docs/hardware/` thì hỏi, không đoán.
- Biết thêm thông số phần cứng (datasheet, số đo, tra ESP-IDF): ghi ngay vào `docs/hardware/parts/<linh-kiện>/`. Datasheet lưu vào `source/`, mỗi số ghi kèm nguồn (`source/x.pdf` tr.N) và trạng thái (`Đọc từ datasheet, chưa đo` / `Đã đo trên <board>, <ngày>`). Số đo lệch datasheet: ghi cả hai.
- Viết code ESP-IDF: chép từ `templates/`, không viết API theo trí nhớ. Tra thêm: docs offline v6.1 → MCP
  `espressif-docs` (bản mới nhất, phải đối chiếu lại v6.1) → web.
- Ngôn ngữ và ranh giới C23 / C++23: giữ C23 (`-std=c23`) cho HAL, driver, `platform`, `u8g2`, `display`, `input` và view Figma (`*.gen.c`); dùng C++23 (`-fno-exceptions -fno-rtti`; `-std=c++23` cho core, `-std=gnu++23` cho các thư mục còn lại) cho `components/core/`, `components/ink_system/`, `components/apps/`, `main/`.
- Bộ nhớ: không cấp phát heap sau boot trong `core/` và `apps/` (cấm `malloc`/`free`/`new`/`delete` và STL cấp phát heap); dùng RAII, static pool và `<expected>` (`std::expected`), `std::to_underlying`, `std::array`/`std::span`/`std::optional`/`std::string_view`.
- Tạo khối mới bằng `tools/new.py`; `tools/sync_docs.py --apply` và `tools/check.py --diff` phải qua trước khi báo xong.
- Build và kiểm tra toàn bộ: `python tools/build_all.py` trong terminal ESP-IDF.
- Build lẻ: `idf.py build` (firmware), `idf.py -C templates build`.
- Terminal ESP-IDF trên máy này: trong PowerShell chạy `. C:\Espressif\tools\Microsoft.v6.1.PowerShell_profile.ps1`
  (profile của EIM). Không dùng `C:\esp\v6.1\esp-idf\export.ps1`: nó tìm venv Python ở chỗ của cách cài cũ, nên lỗi.
- MCP `esp-idf`: `build_project` từng treo 30 phút ở lần build đầu. Build lần đầu thì chạy `idf.py` trực tiếp, chạy nền.
- Kiểm thử hiển thị e-ink bằng camera (iPhone qua Lightning/Webcam): gọi `python tools/vision_test/capture.py -o <subpath> --json`, xem ảnh trả về bằng tool đọc file/image để đối chiếu màn hình thực tế. Phân tích chỉ số định lượng (tương phản, độ nét, ghosting debt) bằng `python tools/vision_test/analyze.py -i <image.jpg> --json`. Xem hướng dẫn tại `tools/vision_test/README.md`.

## Viết comment, docs, chat

| Việc | Đọc trước |
|---|---|
| Comment trong code (tiếng Anh, Doxygen, tag `TODO`/`FIXME`/`BUG`/`HACK`/`PERF`/`REVIEW`/`EXTEND`/`WARN`/`NOTE`) | `docs/writing-comments.md` |
| Docs (tiếng Việt, thuật ngữ tiếng Anh, 5C, 3 tầng) | `docs/writing-docs.md` |
| Thuật ngữ, đổi tên identifier | `docs/glossary.yaml` |
| Visualize, file mô phỏng (`*_sim.html`) | `docs/writing-visualizations.md` |
| Giọng văn tiếng Việt (chat, docs, 5C) | skill `inkflash-vn` |

- Chat với người làm: tiếng Việt, câu ngắn, thuật ngữ viết đúng `term` trong `docs/glossary.yaml`. Không dịch `frame`, `display task`, `debt`... sang tiếng Việt.
- Trước khi báo xong: `python tools/sync_docs.py --apply`, `python tools/terms.py check` và `python tools/check.py --diff` phải qua. Cả hai cần PyYAML, có sẵn trong terminal ESP-IDF.
- Đổi tên identifier: sửa `docs/glossary.yaml`, rồi `python tools/terms.py rename` (xem diff), `--apply` (ghi). Không đổi tên bằng tay.
- Thấy việc còn thiếu, lỗi, chỗ tạm, chỗ chậm, chỗ cần người làm duyệt khi đang sửa code: gắn tag ngay tại dòng đó
  (bảng "Tag việc dở" trong `docs/writing-comments.md`), không cần hỏi trước.
