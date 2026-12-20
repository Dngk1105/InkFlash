# Viết docs

## Mô hình 3 tầng nguồn sự thật (Single Source of Truth)

Mỗi loại thông tin chỉ sống ở **một** tầng để tránh sửa lặp và lệch giữa docs với code:

| Tầng | Nơi lưu | Chỉ chứa gì | Cách cập nhật |
|---|---|---|---|
| **Tầng 1: Kiến trúc & Bất biến** | `docs/design/*.md` | **Tại sao (Why)**, luồng hệ thống, ranh giới module, ràng buộc phần cứng, đánh đổi thiết kế | Chỉ sửa khi đổi kiến trúc hoặc public boundary |
| **Tầng 2: Hợp đồng & Thông số thật** | `components/**/include/*.h*` (Doxygen + `static_assert`) | Chữ ký hàm, struct, enum, hằng số mặc định, cỡ RTC slot, timeout, tag `WARN`/`REVIEW`/`TODO` | Sửa ngay trong code khi triển khai |
| **Tầng 3: Bảng tổng hợp tự sinh** | Block `<!-- BEGIN:AUTO:... -->` và `docs/generated/*.md` | Danh sách component, ngôn ngữ thực tế, dependency, danh sách public header, tổng hợp tag việc dở | Chạy `python tools/sync_docs.py --apply` (cấm sửa tay) |

### Quy tắc cấm nhân đôi thông tin
- Không chép hằng số cấu hình, cỡ byte/buffer, timeout mặc định hoặc chữ ký hàm vào `docs/design/*.md`. Ghi quy tắc bất biến và trỏ tên header (ví dụ: *"cỡ RTC slot khai báo tại `ink_platform.h`, kiểm bằng `static_assert`"*).
- Không ghi câu trạng thái tạm thời (*"hiện chưa có `study`"*, *"hiện luôn là 0"*) vào `docs/design/*.md`; ghi bằng tag `TODO`/`REVIEW` ngay tại dòng code liên quan để `docs/generated/status.md` tự tổng hợp.

## Nhịp đồng bộ 2 pha

1. **Trước khi code:** Chốt ranh giới và contract ngắn (5–10 gạch đầu dòng trong `.claude/specs/<task>.md` hoặc trong chat). Không sửa `docs/design/*.md` trong lúc code còn đang thử nghiệm.
2. **Sau khi code và test qua:** Chạy `python tools/sync_docs.py --apply`, sau đó chạy `python tools/check.py --diff`. Chỉ soát đúng các file `docs/design/*.md` được drift gate báo ảnh hưởng bởi thay đổi ở `include/` hoặc `CMakeLists.txt`.

## Ví dụ

| Không | Có |
|---|---|
| Task màn luôn vẽ khung mới nhất, bỏ khung giữa. | Display task luôn vẽ frame mới nhất. Frame pending bị drop khi main task submit frame mới. |
| Chờ panel quét một lúc rồi mới tắt nguồn. | Display task tắt analog power sau `power_off_ms` không có DRF. |
| Về cơ bản policy sẽ dọn màn khi cần thiết. | Frame có intent PAGE và debt lớn nhất ≥ `debt_page`: policy chọn cleanup strong. |
| `main` đặt `idle_ms` = 60 s; RTC slot của app dài 256 byte. | Giờ chờ cấu hình qua `idle_ms` khi khởi động `system`; cỡ RTC slot khai báo cố định tại `ink_platform.h` và kiểm bằng `static_assert`. |

## Ngôn ngữ

- Tên file tiếng Anh. Nội dung viết câu tiếng Việt.
- Thuật ngữ viết đúng `term` trong `docs/glossary.yaml`, không dịch. `python tools/terms.py check` báo lỗi khi gặp từ trong `avoid`.
- Chỉ thêm vào `docs/glossary.yaml` các thuật ngữ domain xuất hiện ở ≥ 2 module; tên biến/hàm cục bộ trong một module không cần đưa vào glossary.
- Tên hàm, struct, file, lệnh đặt trong backtick: `ink_display_submit()`.

## 5C

| Quy tắc | Nghĩa | Không | Có |
|---|---|---|---|
| Clear | Câu đơn, một nghĩa | "Chủ của 3 khung đệm của display" | "`ink_frame_slots` giữ owner của 3 frame." |
| Concise | Bỏ chữ thừa, đi thẳng vào việc | "Hàng chờ đã có khung thì khung cũ đó bị bỏ" | "`pending` đã có frame: frame cũ bị drop." |
| Complete | Đủ bước, điều kiện, bất biến | "Driver chờ BUSY." | "Driver chờ BUSY lên theo timeout tính từ `drf_ms` của profile." |
| Correct | Tên linh kiện, part number, đơn vị, số liệu phần cứng đã kiểm | Số không rõ nguồn | Số phần cứng lấy từ `docs/hardware/` hoặc datasheet. Thông số phần mềm đọc từ header. |
| Concrete | Định tính đổi thành quy tắc/điều kiện rõ | "SPI chạy nhanh." | "SPI dùng `spi_clock_hz` từ config; giá trị 0 dùng mặc định trong driver." |

## Giọng văn

- Mẫu câu: `[chủ thể] [làm gì] [vì sao/khi nào]`.
- Mỗi đoạn một ý. Bước làm thì đánh số, mỗi bước một hành động.
- Bỏ từ đệm: "về cơ bản", "thực ra", "có lẽ", "thường thì", "khá", "một chút".
- Bỏ đại từ thừa ("chúng ta", "bạn") khi chủ thể đã rõ.

## Cấu trúc thư mục

- File trong `docs/design/` theo khung: Vấn đề → Cách xử lý. Mỗi file một vấn đề, tự đứng được: chép lại vài câu ngữ cảnh cần thiết thay vì link sang file thiết kế khác. Link chỉ dùng trong `architecture.md`.
- Thêm file thiết kế mới thì thêm dòng vào bảng "Gặp vấn đề" trong `architecture.md`.
- Quyết định mới: ghi vào file thiết kế của vấn đề đó; vấn đề mới thì tạo file mới. Lịch sử thay đổi xem bằng git.
- Phần cứng: mỗi linh kiện một thư mục `docs/hardware/parts/<linh-kiện>/` (bắt buộc có `overview.md`, mỗi đặc tính thêm một file riêng); mỗi board một file `docs/hardware/boards/<mã-board>.md`. Thêm linh kiện, file hoặc board thì sửa bảng trong `docs/hardware/index.md`.
