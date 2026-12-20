# Hướng dẫn Agent hệ thống hóa InkFlash (Kiến trúc Docs 3 tầng — Bản Freeze)

Tài liệu này là runbook chuẩn để Agent (Claude Code, Codex, Antigravity, Gemini) hệ thống hóa source code và toàn bộ `docs/` của **InkFlash** theo kiến trúc đã chốt (freeze) phục vụ phát triển bền vững và làm báo cáo trình bày.

## 1. Kiến trúc Docs 3 tầng đã chốt (Freeze)

| Tầng | Phạm vi | Quy tắc bắt buộc |
|---|---|---|
| **Tầng 1: Kiến trúc & Bất biến** | `README.md`, `docs/decisions.md`, `docs/benchmarks.md`, `docs/design/*.md` | Chỉ giữ *Why*, C4 Context, ADR, mục tiêu/số đo chất lượng, luồng hệ thống, ranh giới module, ràng buộc phần cứng. **Không** chép hằng số cấu hình, cỡ struct/buffer, chữ ký hàm hay trạng thái tạm (*"hiện chưa có X"*). |
| **Tầng 2: Hợp đồng & Thông số thật** | `components/**/include/*.h*`, `main/*` | Nguồn duy nhất cho tên hàm, struct, enum, hằng số mặc định, cỡ RTC slot (`static_assert`) và tag `WARN`/`REVIEW`/`TODO`/`EXTEND`. |
| **Tầng 3: Bảng tổng hợp tự sinh** | `docs/architecture.md` (khối `AUTO`), `docs/generated/*.md` | Sinh tự động bởi `python tools/sync_docs.py --apply`. **Cấm sửa tay.** |
| **Lớp Trực quan (Hoãn theo lệnh)** | 18 file `*.html` (`docs/design/**/*.html`, `components/**/test/*_sim.html`, `waveform_view.html`) | **Không sửa lẻ tẻ** khi đổi code. `sync_docs.py` tự so SHA-256 nguồn trong `docs/visuals-manifest.json` và đánh dấu `MARKED` tại `docs/generated/visuals-status.md`. Chỉ cập nhật đồng loạt khi người làm ra lệnh. |

## 2. Những gì đã vá và cài sẵn trong bản đóng gói này

| Hạng mục | File | Trạng thái |
|---|---|---|
| Trang bìa & C4 Level 1 | `README.md` | Đã tạo |
| Nhật ký quyết định kiến trúc (7 ADR) | `docs/decisions.md` | Đã tạo |
| Khung Quality Goals & Benchmarks BB0 | `docs/benchmarks.md` | Đã tạo |
| Đồng bộ tự động + theo dõi 18 file HTML | `tools/sync_docs.py`, `docs/visuals-manifest.json`, `docs/generated/*.md` | Đã chạy & đồng bộ |
| Drift Gate + Link Checker + `check_priv` theo owner | `tools/check.py`, `tools/README.md` | Đã nâng cấp & xác minh |
| Khóa cứng lock-free atomic cho ISR IRAM | `components/ink_system/ink_system.cpp` (`static_assert`) | Đã vá |
| Chuẩn hóa line-ending CRLF → LF | Toàn bộ file text trong repo | Đã chuẩn hóa |
| Mẫu chuẩn Tầng 1 | `docs/writing-docs.md`, `docs/design/wake-session.md`, `docs/architecture.md` | Đã cập nhật |
| Mẫu hook Claude Code | `templates/claude-hooks.example.json`, `AGENTS.md`, `CLAUDE.md` | Đã tạo |

## 3. Lộ trình thực thi từng pha cho Agent

> **Nguyên tắc:** Chạy lần lượt từng pha trên nhánh riêng (`agy/docs-freeze`). Không gộp quá 2 file `docs/design/*.md` trong một phiên agent. **Tuyệt đối không sửa file `.html` ở Pha 1–2.**

### Pha 0 — Kích hoạt hook và kiểm tra baseline trên máy ESP-IDF
1. Gộp `templates/claude-hooks.example.json` vào `.claude/settings.local.json` (nếu dùng Claude Code).
2. Chạy trong terminal ESP-IDF v6.1:
   ```powershell
   python tools/sync_docs.py --check
   python tools/check.py --diff
   python tools/build_all.py
   ```

### Pha 1 — Tái cấu trúc các file `docs/design/*.md` còn lại sang chuẩn Tầng 1

Lấy `docs/design/wake-session.md` làm mẫu chuẩn. Thực hiện lần lượt theo thứ tự ưu tiên:

| Thứ tự | File mục tiêu | Việc Agent cần làm | Header đối chiếu (Tầng 2) |
|---|---|---|---|
| 1 | `docs/design/display/display.md` (494 dòng) | Gỡ bảng giá trị mặc định, ngưỡng `debt_*`, timeout cụ thể, chữ ký hàm lặp; giữ nguyên lý e-ink, preset/intent, chu trình cleanup, lý do tách `display_policy` / `frame_slots`. Bổ sung Doxygen vào header nếu thiếu. | `ink_display.h`, `ink_display_policy.h`, `ink_display_types.h`, `ink_display_profile.h`, `ink_frame_slots.h` |
| 2 | `docs/design/figma-to-code.md` (277 dòng) | Giữ quy ước đặt tên layer, luật kiểm thiết kế, cơ chế hash; chuyển chi tiết flag CLI sang `tools/figma2ink.py --help` / `tools/README.md`. | `tools/figma2ink.py` |
| 3 | `docs/design/input/input.md` (193 dòng) | Gỡ hằng số debounce/hold/double-press cứng; giữ state machine, nguyên tắc resync, `wait mask` và ranh giới C23/C++23. | `ink_input.h`, `ink_gesture.hpp`, `ink_gesture_types.h`, `ink_keymap.hpp`, `ink_bar.hpp` |
| 4 | `docs/design/code-structure.md` (175 dòng) | Cập nhật mục `tools/check.py` bổ sung `sync_docs.py`, link checker và `--diff` drift gate; gỡ danh sách component trùng với `architecture.md`. | `tools/check.py`, `tools/sync_docs.py` |
| 5 | `docs/design/app-framework.md` (154 dòng) & `docs/design/app-ui-guide.md` (142 dòng) | Gỡ cỡ stack/slot cứng và câu *"hiện chưa có Settings/study"*; giữ vòng đời app, scene stack contract, quy tắc chọn intent/flag. | `ink_system.hpp`, `ink_scene.hpp`, `ink_app_home.hpp` |
| 6 | `docs/design/ui.md` (97 dòng) & `docs/design/tasks.md` (41 dòng) | Gỡ số byte stack/queue cụ thể (`8192 B`, `32`) khỏi văn xuôi, trỏ về `ink_system.cpp`. | `ink_ui.h`, `ink_ui.hpp`, `ink_system.cpp` |

**Checklist mỗi file ở Pha 1:**
- [ ] Mọi con số/hằng số bị gỡ khỏi `.md` đã có mặt kèm Doxygen rõ ở header tương ứng.
- [ ] Không làm mất *Why*, ràng buộc phần cứng hay kịch bản lỗi (brownout/ISR).
- [ ] Chạy `python tools/sync_docs.py --apply`, `python tools/terms.py check` và `python tools/check.py --diff` qua 0 lỗi.

### Pha 2 — Tinh gọn `docs/glossary.yaml` & điền số đo thật vào `docs/benchmarks.md`
1. Trong `docs/glossary.yaml`: giữ toàn bộ `modules[]` và `terms[]` dùng xuyên suốt ≥ 2 module; gỡ thuật ngữ cục bộ gây vướng refactor rồi chạy `python tools/terms.py check`.
2. Mở `docs/generated/status.md`, đo thực tế trên board BB0 các mục `REVIEW` (stack, queue, refresh timing, `vision_test/analyze.py`) và điền số đo thật (kèm ngày + board) vào `docs/benchmarks.md`.

### Pha 3 — Cập nhật ĐỒNG LOẠT các file `.html` (CHỈ CHẠY KHI NGƯỜI LÀM RA LỆNH)
1. Mở `docs/generated/visuals-status.md`, lấy danh sách toàn bộ file đang có trạng thái `MARKED`.
2. Đọc code/header trong cột *Nguồn theo dõi* của từng file `MARKED`, cập nhật lại sơ đồ/simulator `.html` cho khớp 100% với code hiện tại (tuân thủ `docs/writing-visualizations.md`).
3. Chạy lệnh chốt baseline mới:
   ```powershell
   python tools/sync_docs.py --mark-visuals-reviewed
   python tools/check.py --diff
   ```

## 4. Prompt mẫu giao việc cho Agent

### Prompt cho Pha 1 (chạy từng file `docs/design/*.md`)
```text
Đọc AGENTS.md, docs/writing-docs.md và file mẫu docs/design/wake-session.md.
Tái cấu trúc <ĐƯỜNG_DẪN_FILE_DOC> sang chuẩn Tầng 1:
- Giữ nguyên toàn bộ Why, luồng hệ thống, ranh giới module, ràng buộc phần cứng và edge case.
- Gỡ hằng số cấu hình, cỡ struct/buffer, chữ ký hàm lặp và câu trạng thái tạm, thay bằng tham chiếu tới header Tầng 2.
- Nếu thông số bị gỡ chưa có Doxygen rõ ở header tương ứng, bổ sung Doxygen vào header trước.
- KHÔNG sửa file .html nào; chỉ để sync_docs.py tự đánh dấu.
- Chạy `python tools/sync_docs.py --apply` và `python tools/check.py --diff`. Báo cáo số dòng trước/sau và thông số đã chuyển về header.
```

### Prompt cho Pha 3 (chỉ dùng khi người làm ra lệnh cập nhật đồng loạt HTML)
```text
Đọc docs/generated/visuals-status.md và docs/writing-visualizations.md.
Cập nhật đồng loạt TẤT CẢ các file .html đang ở trạng thái MARKED để khớp 100% với code/header hiện tại trong cột "Nguồn theo dõi".
Không sửa các file đang ở trạng thái OK.
Sau khi sửa xong, chạy `python tools/sync_docs.py --mark-visuals-reviewed` và `python tools/check.py --diff`, liệt kê tóm tắt thay đổi của từng file HTML.
```

## 5. Tiêu chí nghiệm thu trước khi xuất báo cáo trình bày

- `python tools/sync_docs.py --check`, `python tools/terms.py check`, `python tools/check.py --diff` và `python tools/build_all.py` đều qua 0 lỗi.
- `docs/generated/visuals-status.md` có 0 file `MARKED` sau khi hoàn tất Pha 3.
- `README.md`, `docs/architecture.md`, `docs/decisions.md`, `docs/benchmarks.md` và `docs/generated/status.md` tạo thành bộ hồ sơ hoàn chỉnh có thể trích thẳng vào báo cáo và slide thuyết trình.
