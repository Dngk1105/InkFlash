# Lưu dữ liệu và đồng bộ

## Vấn đề

Ví dụ một tuần dùng máy:

1. Nạp deck từ máy tính.
2. Ôn 20 thẻ trên máy; đang chấm thẻ thứ 15 thì pin sụt.
3. Ôn tiếp 10 thẻ trên điện thoại, lúc máy không kết nối.
4. Sửa nghĩa một thẻ trên máy tính.
5. Máy đồng bộ: phải có đủ 15 + 10 lần ôn, nghĩa mới nhất, lịch ôn giống hệt điện thoại.

## Cách xử lý

### Tiến độ học là log sự kiện

Mỗi lần chấm điểm thêm một bản ghi vào cuối log, không sửa bản ghi cũ. Mỗi bản ghi có CRC (mã kiểm tra): mất điện
giữa lúc ghi chỉ hỏng bản ghi cuối, lúc đọc phát hiện và bỏ qua.

Trạng thái FSRS của từng thẻ chỉ là bản nháp, tính lại được từ log bất cứ lúc nào (khi đồng bộ, khi đổi tham số FSRS).

### Nhận diện và sửa thẻ

| Việc | Cách làm |
|---|---|
| Mã thẻ | Số ngẫu nhiên 64 bit, do nơi tạo thẻ sinh ra |
| Sửa nội dung | Bản sửa sau thắng; mỗi bản sửa kèm thời điểm và mã thiết bị (phân xử khi trùng giờ) |
| Xoá thẻ | Ghi dấu "đã xoá" (tombstone), không xoá hẳn, để thiết bị khác xoá theo |
| Âm thanh, hình | Tên file là hash của nội dung: trùng nội dung thì lưu một lần, không bao giờ xung đột |

### Nội dung thẻ

Thẻ có loại (`CardKind`) quyết định màn nào hiện nó, và năm trường chữ (`CardField`):

| Loại | Term | Detail | Body | Example | Note |
|---|---|---|---|---|---|
| Từ vựng | Từ | Loại từ, phiên âm | Nghĩa | Câu ví dụ | Ghi chú |
| Khái niệm | Khái niệm | Câu hỏi | Đáp án | Câu hỏi rút gọn cho màn ngang | |
| Thường | Mặt trước | | Mặt sau | | |

- Các trường dùng chung một vùng chữ (`kCardTextMaxBytes`), nên đáp án dài dùng được chỗ mà từ ngắn để lại. Trên flash chỉ ghi phần
  chữ có thật.
- `\n` trong Body bắt đầu một đoạn mới, mỗi đoạn một trang. U+00AD trong Term đánh dấu chỗ được ngắt khi từ quá dài.

### Nơi lưu và định dạng

| | Cách làm | Lý do |
|---|---|---|
| Dữ liệu chính (deck, log) | LittleFS trên flash trong | Chịu mất điện, tự rải đều số lần ghi |
| microSD (nếu có) | Chỉ media | FAT dễ hỏng khi mất điện; media tải lại được, log thì không |
| Định dạng lưu | Nhị phân tự định nghĩa | Gọn, đọc nhanh |
| Định dạng gửi giữa thiết bị | Tách riêng khỏi định dạng lưu | Đổi cách lưu trong máy không làm hỏng app khác |

### Quy tắc gộp khi đồng bộ

Không phụ thuộc kênh truyền (server, WiFi, Bluetooth, cáp).

| Dữ liệu | Khi hai bên khác nhau |
|---|---|
| Lần chấm điểm | Gộp tất cả, bỏ trùng theo (mã thiết bị, số thứ tự), sắp theo thời gian, tính lại FSRS |
| Nội dung thẻ | Bản sửa sau thắng |
| Xoá | Dấu "đã xoá" thắng nếu mới hơn bản sửa |
| Media | Thiếu file nào thì tải file đó |

Mỗi thiết bị nhớ đã gửi tới số thứ tự nào, mỗi lần chỉ gửi phần mới.

Bản ghi tạo lúc giờ chưa đáng tin (RTC mất giờ sau ship mode hoặc hết pin) được gắn cờ.

### Đồng hồ

Lịch ôn cần khoảng cách giữa hai lần chấm, không cần máy chạy ngầm: RTC timer của chip đếm tiếp trong deep sleep và
qua mọi reset, trừ khi mất nguồn.

| Tình huống | Cách xử lý |
|---|---|
| Chưa có giờ thật | Đồng hồ đếm từ 0 lúc cấp nguồn; khoảng cách giữa hai lần chấm vẫn đúng |
| Máy đang chạy | Mỗi lần nạp lại dữ liệu, `study` lưu giờ hiện tại vào flash, cách nhau tối thiểu `kClockSaveStepS` (`ink_study.cpp`) |
| Mất nguồn | Đồng hồ về 0; `study` đẩy nó tới mốc muộn hơn giữa giờ đã lưu và bản ghi mới nhất, nên bản ghi mới luôn xếp sau bản ghi cũ |
| Giờ do `study` đẩy tới | Vẫn là giờ chưa đáng tin, bản ghi tạo ra vẫn gắn cờ |

Đồng hồ mất khoảng từ lần lưu cuối tới lúc có nguồn lại, gồm cả thời gian tắt máy. Thẻ đến hạn trễ bằng tổng các khoảng
đó. Người dùng gạt công tắc tắt máy ngay sau mỗi lần học thì lịch ôn gần như không chạy, cho tới khi có giờ thật.

Nguồn: `C:\esp\v6.1\esp-idf\docs\en\api-reference\system\system_time.rst`.

### Phiên bản dữ liệu

- Mỗi file có số version ở đầu.
- Firmware mới gặp version cũ thì nâng cấp dữ liệu lên, một lần: ghi file mới cạnh file cũ rồi đổi tên, nên mất điện giữa chừng không
  mất thẻ. Nâng cấp lỗi thì vẫn đọc được bản cũ và thử lại ở lần boot sau.
- Firmware cũ gặp version mới hơn thì không ghi đè.

### Xoá dữ liệu

Xoá trong `Settings` ghi file deck và file thẻ rỗng rồi xoá log. File còn tồn tại nên lần boot sau không nạp lại deck mẫu; deck mẫu chỉ
dành cho storage chưa từng có deck. Cấu hình và đồng hồ giữ nguyên.

### Khi nào một lần chấm là chắc chắn

Ghi xuống flash ngay sau mỗi lần chấm, không gom trong RAM. Thứ tự: ghi flash, sửa RAM, rồi mới submit frame của thẻ sau.

- **Vì sao ghi trước:** ghi lỗi thì máy dừng ở thẻ hiện tại và báo lỗi, người dùng chấm lại được. Nếu đổi thẻ trước, người
  dùng tưởng lần chấm đã lưu trong khi log không có.
- **Cái giá:** thẻ sau hiện trễ thêm thời gian ghi, vì lúc ghi flash mọi task chạy code từ flash phải chờ. Lần ghi nào phải
  xoá sector 4 KB thì chờ lâu nhất: 70 ms điển hình, tối đa 500 ms theo datasheet
  (`docs/hardware/parts/esp32-s3-wroom-1/overview.md`), chưa đo trên board.

Định dạng bản ghi chính xác do bộ test vector quyết định. Mọi bản code đọc ghi log (máy, điện thoại, Kindle) phải
chạy qua cùng bộ test vector.
