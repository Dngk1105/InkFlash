# InkFlash (Claude)

@AGENTS.md

Luật chung ở `AGENTS.md`. Phần dưới chỉ dành cho Claude.

<!-- agy-dieu-phoi -->

## Điều phối (giảm hạn mức Claude)

Cấu hình: `.claude/agy.json`. Trạng thái agy in ở đầu phiên (hook SessionStart).


| Tình huống                                                       | Làm gì                                  |
| -------------------------------------------------------------------- | ------------------------------------------- |
| Repo có MCP DocGraph                                              | `trace` / `pack` của DocGraph trước    |
| Cần đọc ≥ `scan_min_files` file, tóm tắt module, tìm luồng | skill `agy-scan`; lỗi → agent `scout`   |
| Code theo mẫu có sẵn, có test, > ~150 dòng                    | skill `agy-build` (theo `build_mode`)     |
| Sửa nhỏ < ~50 dòng, nghiệp vụ tinh tế, bảo mật             | Claude tự làm                           |
| Trước khi kết luận / sửa code                                 | Mở lại 1–3 `file:dòng` để xác minh |

## Cổng xác minh trước khi báo xong (Verification Gate)

1. Chạy `python tools/sync_docs.py --apply` nếu có thay đổi component, dependency, header hoặc tag.
2. Chạy `python tools/check.py --diff` — nếu drift gate báo public boundary thay đổi mà `Design:` doc chưa soát, mở đúng file đó để cập nhật hoặc xác nhận không đổi kiến trúc.
3. Trước khi merge nhánh `agy/*`: review diff bằng ngữ cảnh sạch (fresh-context) tập trung vào `IRAM_ATTR`/ISR, stack, RTC layout và drift giữa header với `Design:` doc.
4. Mẫu hook tự động nằm tại `templates/claude-hooks.example.json` (gộp vào `.claude/settings.local.json`).

- Đặc tả: `.claude/specs/<task>.md`. Log: `.claude/agy-runs/` (không commit).
- KHÔNG merge nhánh `agy/*` khi người dùng chưa đồng ý.