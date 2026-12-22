# Đường vẽ màn

## Vấn đề

Lật thẻ phải nhanh, chữ phải rõ, và panel không được hỏng dần vì ghosting hay lệch điện tích. Phần lớn thời gian vẽ
nằm ở lúc panel quét trong driver. Waveform ngắn cho cảm giác phản hồi nhanh nhưng dễ để lại màu xám, viền hoặc bóng
ảnh cũ. Không có một waveform duy nhất vừa nhanh vừa sạch, nên `display` chọn waveform theo nội dung đang vẽ và chạy
cleanup khi idle.

App không biết panel vẽ thế nào; app chỉ biết mình đang vẽ loại nội dung nào (trang chữ, con trỏ menu, màn mới).
`display` cần đúng thông tin đó (intent) để chọn waveform.

Controller UC8253 có hai vùng RAM ảnh (lệnh `0x10` và `0x13`). Sau mỗi DRF, hai vùng hoán đổi vai "ảnh mới" và "ảnh
cũ". Driver chỉ ghi một vùng trước DRF thì mọi DRF thứ chẵn kể từ reset sẽ không đổi hình.

## Cách xử lý

### Luồng một lần vẽ

| # | Đoạn | Ai làm | Task |
|---|---|---|---|
| 1 | Bấm nút → gesture → command của keymap | `gesture`, `keymap` | main |
| 2 | App vẽ vào frame (ảnh cả màn) | app + `ui` | main |
| 3 | Submit frame kèm intent cho display task | `display` | main → display |
| 4 | So với shown frame, tìm changed window, cập nhật `pixel_state`, chọn preset và old plane | `display` | display |
| 5 | Gửi profile (nếu khác lần trước), new plane và old plane của window qua SPI | driver | display |
| 6 | Panel quét; driver chờ chân BUSY | driver | display |

Người dùng bấm nhanh hơn tốc độ panel thì frame pending ở giữa bị drop; chỉ frame mới nhất được vẽ. Giữa hai lần bấm,
display task chạy các cleanup stage.

### Hợp đồng giữa app và display

Đổi cỡ panel hoặc đổi controller thì driver, profile và policy đổi theo; app và `ui` không đổi vì chúng chỉ biết bốn
thứ sau:

| Thứ | Nội dung | Chiều |
|---|---|---|
| Frame info | Rộng, cao theo hướng gốc của panel; pixel format | Display → app, đọc sau khi khởi động display |
| Frame | Ảnh cả màn theo đúng frame info | App vẽ vào frame đã acquire |
| Intent | Loại nội dung của frame | App → display, lúc submit |
| Flag | Yêu cầu thêm cho frame | App → display, lúc submit |

Luật giữ hợp đồng ổn định:

- App nói frame chứa gì, không nói vẽ thế nào. Waveform, profile, window, nhiệt độ và debt không lộ lên tầng app.
- Phần cứng báo khả năng bằng dữ liệu qua `capabilities`; `display` chuyển kích thước và pixel format thành frame info.
- Intent, flag và pixel format chỉ nối thêm giá trị vào cuối (append-only), không đổi nghĩa giá trị cũ (xem
  `ink_display_types.h`).
- Options và report đi đường riêng cho `system`, Settings và firmware bench.

Pixel format `K1`: 1 bit mỗi pixel, bit 1 là trắng, ghi theo hàng, pixel trái nhất ở bit cao nhất. `display` từ chối
khởi động nếu driver khai pixel format khác.

Header chia theo người dùng: `ink_display_frame.h` cho app và code vẽ; `ink_display.h` cho `system`, Settings và bench.

### Chuyển frame giữa main task và display task (`frame_slots`)

Main task acquire một frame (đã chứa sẵn ảnh của lần submit gần nhất để app chỉ vẽ phần đổi), vẽ, rồi submit kèm
`input_ms`, intent và flag. Display task thức dậy và take frame đó để vẽ.

`display` giữ số frame cố định (`INK_FRAME_SLOTS_COUNT` tại `ink_frame_slots.h`) trong RAM nội (phục vụ SPI DMA). Mỗi
frame luôn có đúng một owner:

| Owner | Frame |
|---|---|
| Main task | Frame đang vẽ (đã acquire, chưa submit) |
| Pending | Frame mới nhất đã submit, display task chưa take |
| Display task | Shown frame, và frame đang được vẽ ra panel |

- Display task giữ shown frame làm old plane cho lần vẽ sau. Vẽ xong, frame vừa vẽ thành shown frame và shown frame cũ
  trở về free.
- Display task đang giữ hai frame mà main task acquire: main task lấy lại frame pending; frame đó tính là drop.
- Submit khi đã có frame pending: frame pending cũ bị drop và được đếm. Intent và flag đi theo frame mới.
- Acquire lần hai khi chưa submit là lỗi của caller. Cancel trả frame về free và làm mất ảnh trong frame đó; nếu frame
  vừa cancel từng lấy lại từ pending, lần acquire sau chép từ frame display task đang vẽ (hoặc shown frame) và app phải
  vẽ lại.

**Lý do tách `frame_slots`:** việc đổi owner nằm trong core module `frame_slots` (C++23, API C tại `ink_frame_slots.h`),
có host test trên PC và không giữ bộ nhớ ảnh hay lock. `display` gọi nó trong critical section, rồi chép ảnh vào frame
ngoài lock. Đọc frame nguồn ngoài lock an toàn vì frame submit gần nhất chỉ được free khi đã có frame mới hơn.

### Intent và flag

Mỗi frame mang đúng một intent (định nghĩa tại `ink_display_types.h`). Một DRF chỉ chạy một bộ waveform trên một
window, nên frame lẫn chữ và nút chọn intent của phần quan trọng hơn.

| Intent | App dùng khi | Display ưu tiên |
|---|---|---|
| `AUTO` | Không muốn chọn | Changed window nhỏ hơn `auto_ui_percent` thì là `UI`, còn lại là `TEXT` |
| `TEXT` | Trang chữ người dùng đọc (mặt thẻ) | Chữ rõ |
| `UI` | Con trỏ, mục chọn, nút nhỏ | Phản hồi nhanh; chấp nhận xám nhẹ, cleanup xử lý sau |
| `PAGE` | Đổi cả màn (sang scene khác) | Kéo mọi pixel trong changed window (cleanup fast); debt cao thì cleanup strong |

Flag đi kèm frame (định nghĩa tại `ink_display_frame.h` và khớp `ink_display_policy.h` qua `static_assert`):

| Flag | Nghĩa |
|---|---|
| `DEFER_CLEANUP` | Chặn mọi cleanup stage tới frame sau không có flag này. Debt ceiling và tắt analog power vẫn chạy |
| `BEFORE_SLEEP` | Frame là background frame. Còn debt hoặc edge flag thì vẽ bằng cleanup strong rồi tắt analog power |
| `REDRAW_WINDOW` | App vừa mở hoặc đóng lớp đè lên nội dung. Kéo mọi pixel trong changed window bằng cleanup fast |

**Vì sao cần `REDRAW_WINDOW`:** popup đen đè lên chữ đen tạo chuyển tiếp đen → đen. Pixel không đổi chạy LUT giữ màu
KK (0 V ở `lut10f50`), nên mực cũ không được kéo và chữ cũ hiện nhạt trong khối đen (đo trên BB0). Khi đặt flag ở cả
frame mở và frame đóng popup, cleanup fast lắc cả pixel đen → đen để xoá bóng chữ.

### Preset, cleanup và lượt đẩy (`strong_push`)

Display không phân biệt full và partial. Mọi lần gọi driver dùng bốn thông tin: window (mép x căn theo `x_align`),
old plane, profile, và draw config (`partial_mode`, `scan_outside_window`, `drive_border` tại `ink_hal_display.h`).

Mỗi lần vẽ chọn một **preset**: danh sách band nhiệt độ → id profile, và draw config. Draw preset (theo intent) có
thêm `debt_weight` và `marks_edges`; cleanup preset (theo `ink_display_cleanup_t`) không cộng debt nên không có hai
trường này. Tách preset khỏi profile để một waveform dùng lại được cho nhiều preset.

Kiểu intent, loại cleanup và action dùng chung qua `ink_display_types.h`. Giá trị 0 của `action` và `cleanup` là
`INVALID` để struct quên điền bị từ chối.

| Preset | Dùng cho | Old plane | Window |
|---|---|---|---|
| Draw `TEXT`, `UI`, `PAGE` | Vẽ frame theo intent | Shown frame | Changed window |
| `CLEANUP_STRONG` | Cold boot, sau lỗi, vượt debt ceiling ngoài active period, sau `fast_limit` lần cleanup fast, `PAGE` khi debt đạt `debt_page`, stage cuối, trước khi ngủ | Frame mới đảo bit | Cả panel |
| `CLEANUP_FAST` | Vượt debt ceiling trong active period; frame có `REDRAW_WINDOW` hoặc intent `PAGE` | Frame mới, đảo bit tại pixel được chọn trong changed window | Bao các pixel được chọn |
| `CLEANUP_EDGE_CENTER` | Cleanup stage 1 | Shown frame, đảo bit tại pixel có edge flag | Bao các pixel có edge flag |
| `CLEANUP_EDGE_NEIGHBOR` | Cleanup stage 1, ngay sau edge center | Shown frame, đảo bit tại pixel kề cạnh pixel có edge flag | Bao các pixel đó |
| `CLEANUP_LIGHT` | Cleanup stage 2 | Shown frame, đảo bit tại pixel có debt ≥ `debt_light` | Bao các pixel đó |
| `strong_push` | Lượt đẩy ngay sau mỗi cleanup strong | Frame mới (old plane = new plane) | Cả panel |

Bất biến của các loại cleanup:

- **Cleanup fast giới hạn trong changed window:** chỉ kéo pixel bẩn (có debt hoặc edge flag; policy cộng debt cho pixel
  đổi trước đó) nằm trong changed window. Không giới hạn window thì một trang chữ đã cộng debt sẽ bị lắc lại toàn bộ
  (đo trên BB0 ngày 2026-11-09: chữ đứng yên quanh ô lật bị xám nặng).
- **Cleanup fast lắc cùng chiều, không ngược pha:** đo trên BB0 (2026-11-16), waveform ngược pha trên vùng dither diện
  rộng làm đường source đổi VSH ↔ VSL liên tục và cả window không về đúng màu. Waveform kéo một chiều làm vùng đứng
  yên đậm dần. Chi tiết số đo tại `docs/hardware/parts/weact-epaper-3.7/refresh.md`.
- **Drive border:** bật ở cleanup strong và `PAGE` để border không xám dần (đo trên BB0). `TEXT`, `UI`, cleanup fast
  và các cleanup stage để border nổi.
- **Đọc lại nhiệt độ:** bảng `READS_TEMPERATURE` trong `ink_display_task.c` quy định loại cleanup nào đọc lại cảm biến
  trước khi vẽ (cleanup strong và cleanup fast).
- **Old plane của cleanup cả panel là frame mới đảo bit:** dùng shown frame thì waveform chỉ kéo pixel đổi màu, ảnh vẫn
  mờ sau cleanup (đã gặp trên BB0 với band TR6).

**Lượt đẩy sau cleanup strong (`strong_push`):** đo trên BB0, ô đen nằm dưới vùng dither gần bàn cờ ở các hàng quét sau
(gần cáp FPC) bị xám sau cleanup strong đơn lẻ. Mỗi cleanup strong vì vậy gọi driver hai lần: (1) preset
`CLEANUP_STRONG` với old plane là frame mới đảo bit; (2) preset `strong_push` cùng window với old plane bằng chính
frame mới để chỉ kéo thêm pixel đen. Danh sách band rỗng thì bỏ lượt đẩy. Không gộp pha đẩy vào cuối waveform strong vì
đo trên BB0 cách đó làm vùng trắng đục. Lượt đẩy lỗi xử lý như lần vẽ lỗi (lần decide sau là cleanup strong); hai lần
gọi dùng chung một report mang id profile của lần 1.

### Quyết định vẽ (`display_policy`)

**Lý do tách `display_policy`:** phần so frame, tính changed window, cập nhật `pixel_state`, quyết định preset và lên
lịch cleanup nằm trong core module `display_policy` (C++23, API C tại `ink_display_policy.h`), có host test trên PC và
không phụ thuộc FreeRTOS hay driver.

Policy xét các điều kiện theo thứ tự, gặp điều kiện đúng trước thì dừng:

| # | Điều kiện | Decision |
|---|---|---|
| 1 | Chưa biết panel đang hiện gì (cold boot hoặc lần vẽ trước lỗi) | Cleanup strong |
| 2 | Flag `BEFORE_SLEEP`, và còn debt hoặc edge flag | Cleanup strong |
| 3 | Frame giống hệt shown frame | Không vẽ |
| 4 | Lần vẽ đầu sau wake (shown frame là background frame) | Preset của intent, window cả panel |
| 5 | Intent `PAGE` và debt lớn nhất ≥ `debt_page` | Cleanup strong |
| 6 | Flag `REDRAW_WINDOW`, hoặc intent `PAGE` | Cleanup fast trên mọi pixel của changed window (đã căn `x_align`); đủ `fast_limit` lần thì cleanup strong |
| 7 | Một pixel trong changed window sẽ vượt debt ceiling (frame `UI` chỉ cộng tới `debt_ui_max`) | Trong active period: cleanup fast (chỉ pixel bẩn) hoặc cleanup strong nếu đủ `fast_limit`; ngoài active period: cleanup strong. Vẽ luôn frame mới |
| 8 | Còn lại | Preset của intent, chỉ changed window |

**Vì sao `PAGE` chạy như `REDRAW_WINDOW`:** chuyển qua lại giữa màn có ô đen/dither và màn chữ bằng draw preset `PAGE`
thì pixel đen → đen không được kéo, để lại chữ sáng trong ô đen sau vài lần chuyển (đo trên BB0 ngày 2026-11-16). Kéo
mọi pixel trong changed window giữ cả hai màn sạch; draw preset `PAGE` chỉ còn dùng cho lần vẽ đầu sau wake.

Sau wake, display coi background frame là shown frame (panel e-ink giữ hình khi mất nguồn) và dùng nó làm old plane để
lần vẽ đầu không chớp. Lúc khởi động, `system` đưa callback `draw_background`; display gọi nó một lần để vẽ thẳng vào
frame sẽ thành shown frame, trước khi tạo display task, nên không cần thêm bộ nhớ cho một frame tạm. Không có callback thì
display coi như chưa biết panel đang hiện gì.

### `pixel_state`, debt và edge flag

`display` cấp phát `pixel_state` trong PSRAM (chỉ CPU đọc); hai plane gửi driver nằm trong RAM nội (DMA).

- **Edge flag** (theo bằng sáng chế US 11,568,827): đánh dấu pixel không đổi nằm cạnh pixel vừa đổi màu khi preset bật
  `marks_edges`. Luật thưa đảm bảo không có pixel nào trong 8 pixel xung quanh đã mang flag. Mặc định chỉ `UI` bật
  `marks_edges` (`ink_display_options.c`): vẽ trang chữ tạo hàng nghìn edge flag khiến cleanup edge center làm chớp lấm
  tấm cả trang (đo trên BB0).
  - Dark edge: trắng → trắng, 4 pixel kề cạnh ở frame mới đều trắng, ít nhất 1 pixel kề cạnh ở shown frame không trắng.
  - Light edge: đen → đen, ít nhất 1 pixel kề cạnh đi trắng → đen.
- **Debt và debt ceiling co giãn:** debt tối đa mỗi pixel là `INK_DISPLAY_POLICY_MAX_DEBT` (`ink_display_policy.h`) và
  không tự giảm theo thời gian; chỉ cleanup mới xoá. Trong active period (frame tới trong `active_ms`), debt ceiling
  tăng dần tới `debt_ceiling_max` để ít ngắt người dùng. Idle quá `active_ms` thì debt ceiling quay về `debt_ceiling`.
- **Debt của `UI` có giới hạn riêng (`debt_ui_max`):** con trỏ và glyph trên bar bật tắt cùng một nhóm pixel ở mỗi lần
  bấm. Nếu cộng debt như chữ thì vài chục pixel đó chạm debt ceiling trước và cả màn chớp đúng lúc người dùng bấm nút.
  Frame `UI` vì vậy ngừng cộng khi debt của pixel tới `debt_ui_max`, và không hạ debt mà chữ đã để lại. Giới hạn này thấp
  hơn `debt_page` và debt ceiling (`static_assert` trong `ink_display_options.c`), nên riêng `UI` không gây cleanup trong
  lúc bấm, nhưng pixel vẫn được đánh dấu bẩn để cleanup khi idle và trước khi ngủ.
  - Luật này dựa vào việc vẽ và xoá dùng cùng waveform `UI`, vốn cân bằng điện tích. Vẽ bằng `UI` rồi để frame `TEXT` xoá
    thì điện tích lệch dần mà debt không thấy.
  - Không nâng debt ceiling chung thay cho luật này: chữ cũng để bẩn lâu hơn, và `PAGE` vẫn chớp vì `debt_page` không đổi.
  - Chưa đo trên BB0 vùng glyph sau vài trăm lần bật tắt. Số gần nhất: 100 lần đổi màu bằng 10 LUT frame ở 50 Hz còn xám
    nhẹ, một lần full refresh xoá sạch (`docs/hardware/parts/weact-epaper-3.7/refresh.md`).
- **Cleanup strong là cách làm sạch chính:** cleanup fast xoá debt cục bộ nhưng không cân bằng triệt để bằng cleanup
  strong. Đủ `fast_limit` lần cleanup fast liên tiếp kể từ lần cleanup strong trước thì policy ép cleanup strong kể cả
  trong active period.
- **Deep sleep và flash:** deep sleep làm mất PSRAM và RTC memory quá nhỏ để giữ `pixel_state`, nên panel phải sạch
  trước khi ngủ (`BEFORE_SLEEP`) và sau wake mọi pixel bắt đầu với debt 0. Khi task khác ghi flash, cache tắt làm PSRAM
  không đọc được nên display task dừng chờ ghi xong.

### Cleanup khi idle và tắt analog power

Không có frame mới thì display task chạy lần lượt 3 cleanup stage theo `edge_ms`, `light_ms`, `strong_ms`
(`ink_display_options.c`, `ink_display_policy.h`). Idle càng lâu thì cleanup càng mạnh vì người dùng ít nhìn và điện
áp dư đã rã.

- Stage có thời gian bằng 0 thì bỏ qua. Mặc định trong `ink_display_options.c` tắt stage 1 và 2: đo trên BB0
  (2026-11-12), cleanup edge và light để lại vệt xám dọc do pha kéo cuối quá ngắn.
- Mỗi stage chạy tối đa một lần trong một idle period. Frame mới tới giữa hai cleanup thì dừng các stage để vẽ ngay.
- DRF không ngắt được: profile cho cleanup nhanh phải ngắn để hạn chế chặn lần lật thẻ trùng lúc cleanup. Cleanup edge
  center là ngoại lệ được chọn trên BB0 vì làm mờ viền rõ rệt dù DRF dài hơn.
- Cleanup edge center xong nhưng chưa kịp chạy neighbor thì giữ nguyên edge flag để chạy lại ở idle period sau.
- Flag `DEFER_CLEANUP` chặn cả ba stage.
- **Tắt analog power:** driver không tự tắt sau DRF. Sau `power_off_ms` không có DRF, display gọi `power_off()`; trong
  active period giữ bật để tránh tốn thời gian bật lại. Trước khi ngủ luôn tắt analog power.

### Nhiệt độ và chọn profile (`display_profile`)

Mỗi preset có danh sách band xếp theo `max_celsius`. `display` đọc cảm biến nhiệt độ của controller trước cleanup strong
và cleanup fast rồi dùng giá trị đó cho tới lần đọc sau.

- Ngưỡng nhiệt độ tin được (`INK_DISPLAY_PROFILE_MIN_TRUSTED_CELSIUS`, `INK_DISPLAY_PROFILE_MAX_TRUSTED_CELSIUS`) và
  logic chọn band nằm trong core module `display_profile` (`ink_display_profile.h`). Giá trị mặc định khi chưa đọc được
  nằm trong `ink_display_task.c`.
- Số đọc ngoài khoảng tin được thì bỏ qua và giữ nhiệt độ cũ.
- Driver luôn nạp profile qua thanh ghi (`REG = 1`), không dùng tự chọn band của OTP, để firmware biết chính xác
  waveform đang chạy.

### Ranh giới display và driver (`ink_hal_display.h`)

| Việc | Ai làm |
|---|---|
| Giữ shown frame, so frame, drop frame pending, `pixel_state`, chọn preset, dựng old plane, cleanup stage, tắt analog power khi idle, chọn profile theo nhiệt độ | `display` (logic quyết định tách vào core module có host test) |
| Ghi new plane và old plane theo lượt, nạp profile được chỉ định, bật/tắt analog power, tốc độ SPI, đọc cảm biến nhiệt | driver |

Driver không biết shown frame; nó chỉ nhận cặp bit `(new, old)` để controller chọn một trong 4 LUT. `display` tận dụng
điều này để truyền old plane đảo bit hoặc old plane chọn lọc nhằm ra lệnh từng pixel.

Điều khoản hợp đồng trong `ink_hal_display.h` (chữ ký và struct đầy đủ xem tại header):

- Toạ độ theo hướng gốc của panel (xoay do tầng trên lo); layout frame `K1`.
- `draw` chạy đồng bộ trên display task: tự bật analog power nếu đang tắt và giữ bật sau DRF.
- Lượt ghi ping-pong trên UC8253: đếm DRF từ lần reset để luân phiên ghi new plane và old plane vào `0x10` và `0x13`.
- Sau reset, RAM ảnh controller là rác nên lần vẽ đầu driver tự nới window ra cả panel.
- `profile_index` là index trong `capabilities.profiles` (không phải id).
- Mép x window căn ra ngoài theo `x_align`.
- **TIEG = 0 (`0x00` byte 2 = `0x0A`):** đo trên BB0, mặc định `0x0D` (TIEG = 1, nối VGL xuống đất sau POF) làm vùng
  trắng tối dần ngay khi tắt nguồn.
- **Timeout chờ BUSY:** tính theo `drf_ms × 1,5 + 100 ms` cho mỗi lần quét.
- Controller giữ thanh ghi và RAM ảnh giữa các lần vẽ, không tự deep sleep.

### Profile waveform và kiểm tra

Danh sách profile nguồn nằm tại `components/drivers/ink_drv_uc8253/profiles/profiles.json` và bản dump OTP; mảng C
const trong flash được sinh tại `ink_drv_uc8253_profiles.c` bằng `python tools/profile_gen.py` (không sửa tay). Xem
danh sách profile hiện hành bằng `python tools/profile_gen.py --list`.

- Mỗi profile lưu id cố định (options lưu id, không lưu index), 5 LUT, số lần quét, `drf_ms`, và điện áp riêng (vì các
  band OTP có VCOM khác nhau, tài liệu UC8253 tr.37).
- Không đọc profile từ LittleFS hay đọc OTP lúc chạy; đổi panel thì dump OTP mới và sinh lại file.
- Driver nhớ `profile_index` đang nạp để chỉ gửi lại LUT khi đổi profile; reset controller thì xoá bộ nhớ đệm này.
- `tools/profile_gen.py` kiểm tra mọi profile trước khi sinh file: cân bằng điện tích cho profile custom (tổng
  `điện áp × LUT frame` của `LUTWK + LUTKW = 0`, tránh kẹt hạt mực), giới hạn pha/nhóm/số lần quét, PLL và điện áp
  trong khoảng thanh ghi UC8253, id không trùng và không tái sử dụng id đã bỏ.

### Hiện tượng vật lý của mực và tầng xử lý

| Hiện tượng | Tầng xử lý |
|---|---|
| Điện trường pixel lan sang pixel bên cạnh gây viền xám | `display_policy` đặt edge flag; cleanup stage 1 xử lý center và neighbor |
| Mất cân bằng điện tích làm hạt mực bị kẹt | `profile_gen.py` kiểm cân bằng trước khi sinh file |
| Hạt chưa tới đích, màu xám | Profile (LUT frame, PLL); debt theo pixel, cleanup light và cleanup strong |
| Pixel không đổi bị LUT giữ màu kéo thêm | Profile custom có LUT giữ màu 0 V |
| Tắt nguồn làm vùng trắng tối đi | Driver đặt TIEG = 0 |
| Dòng rò TFT làm sụt điện áp trong một LUT frame | Phần cứng; phần mềm chỉnh qua PLL (LUT frame rate) |
| Nhiệt độ đổi độ nhớt mực | Driver đọc cảm biến; `display_profile` chọn profile theo band |
| Điện áp dư sau xung rã chậm | Cleanup strong đặt ở stage cuối khi idle lâu |

### Options, report, lỗi và brownout

- Runtime options (`ink_display_options_t`), giá trị mặc định (`ink_display_default_options()`), cập nhật an toàn trên
  display task (`ink_display_set_options()`) và cấu trúc report (`ink_display_report_t`) khai báo tại `ink_display.h`.
  Ý nghĩa từng trường nằm tại `ink_display_policy.h`; giá trị mặc định hiện hành nằm tại `ink_display_options.c`.
- Callback `on_report` chạy trên display task nên không được chờ: `system` chép report thành message rồi post vào main
  queue để phục vụ vẽ hai nhịp và đi ngủ khi nhận `POWER_OFF`.
- **Lỗi và brownout:** mọi lỗi policy hoặc driver (trong `draw`, `strong_push` hoặc `drive_cleanup`) gọi
  `ink_display_policy_invalidate()` để ép cleanup strong ở lần decide kế tiếp và gửi report kèm lỗi. Nếu brownout xảy
  ra giữa lúc panel đang quét, reset reason không phải deep sleep wake nên máy cold boot, coi shown frame là chưa biết
  và lần vẽ đầu luôn là cleanup strong.

## Khi nào xem lại

- Đoạn 2 (vẽ frame) vượt ngân sách của main task: cân nhắc gửi danh sách lệnh vẽ sang display task.
- App cần chuyển động liên tục: cân nhắc chế độ ngân sách xung theo từng pixel.
- App cần nhiều intent khác nhau trong cùng một frame: cân nhắc gắn intent theo vùng.
- Pixel trắng đậm dần khi đứng yên gây khó chịu trước cleanup stage: thử waveform cân bằng trong từng lần vẽ thay vì
  kéo một chiều.
- Trộn waveform ngắn và dài gây lệch điện tích thấy rõ: cân nhắc bộ đếm độ lệch điện tích (xem tag `EXTEND` trong
  `ink_display_policy.h`).
