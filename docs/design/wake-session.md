# Wake session

## Vấn đề

Máy dùng deep sleep để dòng ngủ thấp. Deep sleep trên ESP32-S3 làm mất RAM và PSRAM; bấm nút thì chip boot lại từ
đầu. Người dùng vẫn phải thấy máy về đúng màn, đúng thẻ trước khi ngủ, và màn không chớp.

## Cách xử lý

### Mỗi lần thức là một wake session

| Trạng thái | Sang trạng thái | Khi |
|---|---|---|
| Deep sleep | Boot | Một nguồn wake kích: nút wake hoặc VBUS (bảng ở mục "Đi ngủ") |
| Boot | Restore | Boot xong |
| Restore | Active | Đọc xong snapshot |
| Active | Save | Hết giờ chờ, giữ `HOLD_AB_LONG`, hoặc chọn Ngủ trong Home |
| Save | Deep sleep | Save xong, background frame vẽ xong |

State machine này nằm trong `session`, là core module: nhận event (nút, hết giờ chờ, giữ máy thức, vẽ xong), trả
action (đặt timer, lưu snapshot và vẽ background frame, ngủ). Phần gọi phần cứng nằm ở `system`. Event đến sai trạng
thái thì bị drop: ví dụ bấm nút lúc đang Save thì không vẽ gì đè lên background frame.

Giờ chờ là lựa chọn của người dùng trong `Settings`; `Config::idle_ms` khác 0 thì thay nó (bản debug, xem `main.cpp`). Mỗi lần nhấn hoặc nhả
nút đặt lại giờ chờ ngay, không chờ gesture xong, nên thao tác giữ lâu không bị ngủ giữa chừng.

### Snapshot trong RTC memory

RTC memory là vùng RAM nhỏ vẫn giữ dữ liệu khi deep sleep. Snapshot nằm trong RTC slow memory (`RTC_DATA_ATTR`); RTC
fast memory dùng làm heap.

- Mỗi module sở hữu một RTC slot riêng, cỡ cố định, khai báo tại `ink_platform.h` (`system` lưu app đang mở, hướng màn và
  chữ của background frame; app lưu scene stack và state cấp app). Snapshot chỉ chứa dữ liệu thuần số, không chứa pointer
  hay địa chỉ RAM.
- Đầu mỗi RTC slot có header: magic, version, độ dài payload, CRC của payload (định nghĩa tại `ink_session.hpp`).
- Wake thấy RTC slot nào sai magic, sai version, sai độ dài hoặc sai CRC thì chỉ bỏ RTC slot đó; module đó khởi động
  như mới, module khác không ảnh hưởng.
- Cỡ struct snapshot của từng module được kiểm bằng `static_assert` lúc biên dịch để không vượt cỡ RTC slot đã cấp.

### Reset reason quyết định có đọc snapshot không

`system` đọc reset reason ngay sau boot. Chỉ deep sleep wake mới đọc RTC slot.

| Reset reason | Xử lý |
|---|---|
| Deep sleep wake | Đọc RTC slot, dựng lại background frame, vẽ màn trước khi ngủ không chớp |
| Mọi reason khác (cấp điện, nút reset, panic, watchdog, brownout, `esp_restart()`) | Cold boot: bỏ qua RTC slot, vào Home |

Máy chỉ vào deep sleep sau khi `display` báo đã tắt analog power, nên chỉ sau deep sleep wake thì panel mới chắc chắn
đang hiện background frame. Nếu brownout xảy ra giữa lúc panel đang quét, reset reason không phải deep sleep wake nên
máy cold boot và lần vẽ đầu là cleanup strong; không cần cờ riêng đánh dấu "panel đang vẽ".

Nạp firmware mới cũng gây reset khác deep sleep, nên snapshot luôn do chính firmware đang chạy ghi ra.

### Background frame dựng lại từ metadata

Một frame K1 đầy đủ vượt dung lượng RTC slow memory (8 KB). Vì vậy `system` không lưu ảnh, chỉ lưu hướng màn và những chữ đã vẽ
(`SleepCover` trong `ink_system.hpp`).

Background frame hiện thẻ vừa bị chấm Lại hoặc Khó, để người dùng gặp lại thẻ khó khi nhìn vào máy đang ngủ, cùng số thẻ của ngày
mai. Nội dung do `main.cpp` điền qua callback, vì `system` không biết module học thẻ. Màn không có bar: lúc ngủ máy không vẽ lại nên
số pin sẽ sai. Dòng cuối ghi tên mọi nút mở được máy, vì khi một nút kẹt thì chỉ nút còn lại mở được.

Wake xong, `system` vẽ lại background frame bằng chính hàm vẽ đã dùng trước khi ngủ từ metadata đọc trong RTC slot.
Cùng firmware, cùng hàm, cùng metadata thì ra cùng pixel. `system` đưa callback `draw_background` cho
`ink_display_start()`; `display` gọi nó để vẽ thẳng vào frame sẽ thành shown frame.

### Đi ngủ

1. Mỗi module ghi snapshot vào RTC slot của mình.
2. `system` lấy metadata cần thiết và ghi vào RTC slot của mình.
3. Vẽ background frame từ metadata đó với flag `BEFORE_SLEEP`: còn debt thì `display` vẽ bằng cleanup strong rồi tắt
   analog power. Debt và edge flag của từng pixel nằm trong PSRAM và mất khi deep sleep, nên panel phải sạch trước khi
   ngủ.
4. Sau POF của frame `BEFORE_SLEEP`, `display` đưa controller màn vào deep sleep (nếu driver có), rồi mới gửi report
   `POWER_OFF`. RAM ảnh của controller mất, nhưng không cần: boot nào cũng reset cứng controller và background frame ghi
   lại cả hai vùng ảnh. Dòng màn khi ngủ giảm từ 25 µA (sleep giữ RAM) còn 1 µA (deep sleep), theo
   `docs/hardware/parts/weact-epaper-3.7/electrical.md`.
5. Chờ report `POWER_OFF` của display tới main queue.
6. Chờ thả hết nút wake (tránh mức thấp kích wake lại ngay), tối đa `RELEASE_TIMEOUT_MS` (`ink_platform.c`). Có giới hạn
   vì nút kẹt (chập, bị đè trong túi) không được giữ máy thức tới cạn pin.
7. Vào deep sleep với chân wake do board cấu hình (xem `docs/hardware/boards/`).

Nguồn wake của chip:

| Nguồn | Chân | Mức kích |
|---|---|---|
| ext1 | Nút wake, nối GND | Theo bảng nút kẹt bên dưới |
| ext0 | Chân dò VBUS, nếu board có | Ngược mức lúc đi ngủ: đang rút USB thì kích mức cao, đang cắm thì kích mức thấp |

ext1 kích theo mức và chỉ có một mức chung cho mọi chân, nên một nút kẹt ở mức thấp quyết định cách cấu hình cả nhóm:

| Nút wake khi hết thời gian chờ | Chân vào ext1 | Mức kích |
|---|---|---|
| Đã thả hết | Mọi nút wake | Một chân bất kỳ xuống thấp |
| Có nút kẹt, còn nút đã thả | Chỉ nút đã thả; nút kẹt tắt pull-up để không tốn dòng qua chỗ chập | Một chân bất kỳ xuống thấp |
| Mọi nút đều kẹt | Mọi nút wake | Một chân bất kỳ lên cao: thả nút thì máy thức |

Board chỉ có một nút wake mà nút đó kẹt thì rơi vào dòng cuối; bỏ nút đó khỏi ext1 thì chỉ còn nút RESET mở được máy.
Wake do thả nút vẫn là deep sleep wake: máy về đúng màn cũ, không có gesture nào, hết giờ chờ thì ngủ lại. Vì vậy deep
sleep wake không có nghĩa là người dùng vừa bấm nút.

VBUS (mức cao khi cắm) không gộp với nút, cũng vì ext1 chỉ có một mức. ext0 kích theo mức, không theo cạnh: kích mức cao
trong lúc USB đang cắm thì chip thức ngay. Vì vậy cắm USB đánh thức máy, rút USB cũng đánh thức một lần để lần cắm sau
được kích lại.

Không lấy được frame để vẽ background frame thì `system` xoá RTC slot của mình rồi ngủ luôn; lần wake sau là cold boot.

### Giữ máy thức

App gọi `keep_awake(ms)` để hoãn hết giờ chờ khi cần chạy tác vụ dài (ví dụ phát âm thanh). Thời gian giữ mỗi lần gọi
bị chặn trên tại `ink_session.hpp`; cần lâu hơn thì app phải gọi lại để tránh treo vô hạn không vào ngủ.

### Wake

1. Đọc reset reason. Wake từ deep sleep dùng kết quả dò phần cứng đã lưu, không dò lại.
2. Đọc snapshot. RTC slot của `system` hỏng thì cold boot. RTC slot của app hỏng thì mở lại đúng app đó như mới.
3. Dựng lại background frame từ metadata và coi nó là shown frame (panel e-ink giữ hình khi mất nguồn). Vẽ màn cần hiện
   trên cả panel bằng preset của intent với old plane là background frame để không chớp; mọi pixel bắt đầu với debt
   bằng 0.

Cold boot thì dò phần cứng, không đọc snapshot, máy vào Home.
