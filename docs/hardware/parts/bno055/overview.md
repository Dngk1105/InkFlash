# BNO055

IMU 9 trục có sẵn bộ sensor fusion (xuất quaternion, Euler, gia tốc tuyến tính...), giao tiếp I2C, UART hoặc HID-I2C. Chỉ dùng trên breakout ở breadboard, không phải linh kiện của sản phẩm. Trên BB1 dùng lại breakout từ BB0.

Datasheet: `source/bno055-datasheet.pdf` (Bosch Sensortec, BST-BNO055-DS000-18, Revision 1.8, 2021-10). Số trang `tr.N` là số trang in trên PDF.

## Giao diện, địa chỉ I2C

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Chọn giao thức (PS1, PS0) | 00: I2C Standard/Fast. 01: HID over I2C. 10: UART. 11: Reserved. Không được để PS1, PS0 hở. Trên I2C: PS1 và PS0 đều nối GNDIO | `source/bno055-datasheet.pdf` tr.99 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân I2C | COM0 là SDA, COM1 là SCL, COM2 nối GNDIO, COM3 chọn địa chỉ | `source/bno055-datasheet.pdf` tr.99 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Địa chỉ I2C | COM3 cao: 0x29 (mặc định). COM3 thấp: 0x28. Chỉ địa chỉ 7 bit. Chế độ HID-I2C: 0x40 | `source/bno055-datasheet.pdf` tr.100 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| COM3 để hở | Có điện trở kéo lên VDDIO bên trong 20 đến 60 kΩ (typ 40 kΩ), nên để hở cho 0x29 | `source/bno055-datasheet.pdf` tr.99 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tốc độ I2C | Standard và Fast mode, fSCL tối đa 400 kHz. tLOW min 1,3 µs, tHIGH min 0,6 µs, tBUF min 1,3 µs | `source/bno055-datasheet.pdf` tr.100 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Clock stretching | Giao diện I2C của BNO055 dùng clock stretching: master phải hỗ trợ | `source/bno055-datasheet.pdf` tr.100 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện dung bus | Tối đa 400 pF; SDA và SCL cần điện trở kéo lên VDDIO bên ngoài | `source/bno055-datasheet.pdf` tr.99; tr.100 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| CHIP_ID | Thanh ghi 0x00 đọc ra 0xA0. Thanh ghi 0x01 (ACC_ID) 0xFB, 0x02 (MAG_ID) 0x32, 0x03 (GYR_ID) 0x0F | `source/bno055-datasheet.pdf` tr.60 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Timing I2C bổ sung | tSUDAT min 0,1 µs; tHDDAT min 0,0 µs; tSUSTA, tHDSTA, tSUSTO min 0,6 µs. Nghỉ giữa hai lần ghi: tối thiểu 2 µs (normal, standby, low-power mode 2), 450 µs (suspend, low-power mode 1) | `source/bno055-datasheet.pdf` tr.100 (bảng 4-8) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| START rồi STOP liền nhau | Không hỗ trợ: START theo sau ngay bởi STOP (SCL không đổi mức) thì STOP không được nhận | `source/bno055-datasheet.pdf` tr.101 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện dung chân vào | COM: Cin typ 5 pF, max 10 pF. Tải bus I2C tối đa 400 pF | `source/bno055-datasheet.pdf` tr.99 (bảng 4-6) | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Nguồn, điện áp, dòng

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VDD (sensor) | 2,4 V đến 3,6 V | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VDDIO (MCU, I/O) | 1,7 V đến 3,6 V | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thứ tự cấp nguồn | VDD phải có điện và đạt mức quy định trước hoặc cùng lúc với VDDIO | `source/bno055-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức logic vào (I2C, UART) | VDDIO 2,7–3,6 V: VIL max 0,3 × VDDIO, VIH min 0,55 × VDDIO. VDDIO 1,7–2,7 V: VIL max 0,25 × VDDIO, VIH min 0,7 × VDDIO | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức logic ra | VOL max 0,2 × VDDIO (typ 0,1 × VDDIO) ở IOL = 20 mA, VDDIO > 3 V. VOH min 0,8 × VDDIO ở IOH = 10 mA | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ vận hành | −40 đến +85 °C | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ngưỡng POR trên VDDIO | Lên: typ 1,45 V. Xuống: typ 0,99 V (VDDIO giảm ≤ 1 V/ms) | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, normal mode | IDD + IDDIO tối đa 12,3 mA (VDD = 3 V, VDDIO = 2,5 V, 9DOF, output 100 Hz) | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, suspend mode | Tối đa 0,04 mA (dùng I2C) | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, low power mode | Bảng in min 0,33 và typ 2,72, dấu # ghi '80 % suspend và 20 % normal, 9DOF 100 Hz'. Hai số nằm ở cột Min và Typ, cột Max trống; datasheet không giải thích thêm, không dùng làm số thiết kế khi chưa đo | `source/bno055-datasheet.pdf` tr.13 (bảng 0-1) | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Khởi động, reset, power mode

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thời gian khởi động | Từ tắt đến config mode: typ 400 ms. Từ reset đến config mode (POR time): typ 650 ms | `source/bno055-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Reset | POR chạy mỗi lần cấp nguồn. Kích hoạt lại bằng nRESET thấp ít nhất 20 ns hoặc bit RST_SYS trong SYS_TRIGGER. Sau POR chip ở CONFIGMODE | `source/bno055-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Power mode | Ba chế độ chọn qua PWR_MODE: normal (00), low power (01), suspend (10); 11 không hợp lệ. Mặc định sau khởi động là normal | `source/bno055-datasheet.pdf` tr.20 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Low power mode | Không phát hiện chuyển động trong khoảng cấu hình được (mặc định 5 s) thì vào low power, chỉ accelerometer chạy; có chuyển động thì quay về normal. Chỉ dùng no-motion và any-motion interrupt | `source/bno055-datasheet.pdf` tr.20; tr.21 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Suspend mode | Hệ thống dừng, mọi sensor và MCU ngủ; thanh ghi không cập nhật. Thoát bằng cách ghi PWR_MODE | `source/bno055-datasheet.pdf` tr.21 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chuyển operation mode | CONFIGMODE sang mode khác: 7 ms. Mode khác về CONFIGMODE: 19 ms | `source/bno055-datasheet.pdf` tr.22 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Sensor

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Gia tốc kế | Dải chọn được ±2 g, ±4 g, ±8 g, ±16 g; 14 bit | `source/bno055-datasheet.pdf` tr.2; tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Con quay | Dải chọn được ±125, ±250, ±500, ±1000, ±2000 °/s; 16 bit | `source/bno055-datasheet.pdf` tr.2; tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Từ kế, dải đo | Trục x, y: min ±1200 µT, typ ±1300 µT. Trục z: min ±2000 µT, typ ±2500 µT (TA = 25 °C) | `source/bno055-datasheet.pdf` tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Từ kế, độ phân giải và offset | Độ phân giải 0,3 µT. Zero-B offset typ ±40 µT (25 °C); sau hiệu chuẩn trong fusion mode typ ±2 µT | `source/bno055-datasheet.pdf` tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Fusion | Các mode NDOF, IMU, COMPASS, M4G, NDOF_FMC_OFF cho quaternion, Euler, gia tốc tuyến tính, gravity. Mode mặc định sau khi bật nguồn là CONFIGMODE | `source/bno055-datasheet.pdf` tr.2; tr.21; tr.22 (bảng 3-3, 3-5) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sai số tần số output | ±1 % (9DOF, 100 Hz, dao động nội) | `source/bno055-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cài đặt mặc định sau POR | Gia tốc kế ±4 g, băng thông 62,5 Hz. Từ kế băng thông 10 Hz. Con quay 2000 °/s, băng thông 32 Hz | `source/bno055-datasheet.pdf` tr.22 (bảng 3-4) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gia tốc kế, độ nhạy | 1 LSB/mg (mọi dải, 25 °C). Zero-g offset typ ±80 mg, tối đa ±150 mg (±2 g, 25 °C) | `source/bno055-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Con quay, độ nhạy | 16 LSB/(°/s) (900 LSB/(rad/s)) ở 25 °C. Zero-rate offset typ ±1 °/s, tối đa ±3 °/s | `source/bno055-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Giới hạn tuyệt đối

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Điện áp chân VDD | −0,3 đến 4,2 V | `source/bno055-datasheet.pdf` tr.18, bảng 2-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp chân VDDIO | −0,3 đến 3,6 V | `source/bno055-datasheet.pdf` tr.18, bảng 2-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp chân logic | −0,3 V đến VDDIO + 0,3 V | `source/bno055-datasheet.pdf` tr.18, bảng 2-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ bảo quản | −50 đến +150 °C (độ ẩm ≤ 65 %) | `source/bno055-datasheet.pdf` tr.18, bảng 2-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sốc cơ học | 10 000 g (≤ 200 µs); 2000 g (≤ 1 ms); rơi tự do 1,8 m xuống nền cứng | `source/bno055-datasheet.pdf` tr.18, bảng 2-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ESD | HBM 2 kV (mọi chân); CDM 500 V; MM 200 V | `source/bno055-datasheet.pdf` tr.18, bảng 2-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Chân chip (LGA-28)

Số chân theo hình 8 (nhìn từ đáy, thấy pad), tr.105: chân 1 ở góc trên phải, chân 1–5 đi xuống cạnh phải (2–5), chân 6–15 chạy dọc cạnh dưới từ phải sang trái, chân 16–19 đi lên cạnh trái, chân 20–28 chạy dọc cạnh trên từ trái sang phải đến chân 28 rồi tới chân 1.

| Chân | Tên | Loại | Chức năng | Nối khi dùng I2C | Nguồn | Trạng thái |
|---|---|---|---|---|---|---|
| 1 | PIN1 | — | Không nối (DNC) | Để hở | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 2 | GND | Nguồn | Đất | GND | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 3 | VDD | Nguồn | Cấp cho sensor, 2,4–3,6 V | VDD | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 4 | nBOOT_LOAD_PIN | Vào số | Chọn bootloader, tích cực mức thấp | Kéo lên VDD qua 10 kΩ (hình 9) | `source/bno055-datasheet.pdf` tr.106; tr.107 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 5 | PS1 | Vào số | Chọn giao thức 1 | GNDIO | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 6 | PS0 | Vào số | Chọn giao thức 0 | GNDIO | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 7 | SWDIO | Vào/ra số | Giao diện debug | Datasheet không ghi; hình 9 nối ra đầu debug tùy chọn | `source/bno055-datasheet.pdf` tr.106; tr.107 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 8 | SWCLK | Vào số | Giao diện debug | Datasheet không ghi; hình 9 nối ra đầu debug tùy chọn | `source/bno055-datasheet.pdf` tr.106; tr.107 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 9 | CAP | — | Tụ ngoài | Tụ 1 µF xuống GND | `source/bno055-datasheet.pdf` tr.106; tr.107 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 10 | BL_IND | Ra số | Báo bootloader | DNC trong bảng; hình 9 vẽ ra đầu BL_IND tùy chọn | `source/bno055-datasheet.pdf` tr.106; tr.107 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 11 | nRESET | — | Reset, tích cực mức thấp | Hình 9: kéo lên VDDIO tùy chọn 10 kΩ | `source/bno055-datasheet.pdf` tr.106; tr.107 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 12, 13 | PIN12, PIN13 | — | Không nối (DNC) | Để hở | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 14 | INT | Ra số | Ngắt | Nối MCU nếu dùng ngắt | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 15, 16 | PIN15, PIN16 | — | Không nối (DNC) | Để hở | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 17 | COM3 | Vào số | Chọn địa chỉ I2C | Hở hoặc VDDIO: 0x29; GNDIO: 0x28 | `source/bno055-datasheet.pdf` tr.99; tr.100; tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 18 | COM2 | Vào/ra số | Giao diện số 2 | GNDIO | `source/bno055-datasheet.pdf` tr.99; tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 19 | COM1 | Vào/ra số | SCL (I2C), Rx (UART) | SCL, kéo lên VDDIO | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 20 | COM0 | Vào/ra số | SDA (I2C), Tx (UART) | SDA, kéo lên VDDIO | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 21–24 | PIN21–PIN24 | — | Không nối (DNC) | Để hở | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 25 | GNDIO | Nguồn | Đất cho miền I/O | GND | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 26 | XOUT32 | Ra số | Cổng dao động 32 kHz tùy chọn | Để hở khi dùng dao động nội | `source/bno055-datasheet.pdf` tr.106; tr.111 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 27 | XIN32 | Vào số | Cổng dao động 32 kHz tùy chọn | Để hở khi dùng dao động nội | `source/bno055-datasheet.pdf` tr.106; tr.111 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 28 | VDDIO | Nguồn | Cấp cho I/O và MCU, 1,7–3,6 V | VDDIO | `source/bno055-datasheet.pdf` tr.106 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Datasheet ghi chân PS1 = 1 và PS0 = 0 chọn UART, PS1 = 0 và PS0 = 1 chọn HID-I2C (tr.99, bảng 4-4, tr.106).

## Mạch ứng dụng I2C

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Tụ VDD | 100 nF giữa VDD và GND | `source/bno055-datasheet.pdf` tr.107, hình 9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tụ VDDIO | 120 nF giữa VDDIO và GNDIO | `source/bno055-datasheet.pdf` tr.107, hình 9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tụ CAP | 1 µF từ chân 9 xuống GND | `source/bno055-datasheet.pdf` tr.107, hình 9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kéo lên nBOOT_LOAD_PIN | 10 kΩ lên VDD | `source/bno055-datasheet.pdf` tr.107, hình 9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kéo lên nRESET | 10 kΩ lên VDDIO, vẽ là tùy chọn | `source/bno055-datasheet.pdf` tr.107, hình 9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kéo lên SDA, SCL | Hình 9 chỉ ghi RPULL lên VDDIO, không ghi giá trị | `source/bno055-datasheet.pdf` tr.107, hình 9; tr.100 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vị trí tụ | Tụ tách nguồn đặt gần chip, mỗi cặp chân nguồn một tụ | `source/bno055-datasheet.pdf` tr.110, chú thích 10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dao động 32 kHz | Mặc định dùng dao động nội (sai lệch đến +3 %). Dao động ngoài: thạch anh 32 kHz với tụ tải 22 pF ở XIN32, XOUT32 (ví dụ), chọn bằng bit CLK_SEL; khởi động tối thiểu khoảng 600 ms | `source/bno055-datasheet.pdf` tr.110; tr.111 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Gói và hàn

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Gói | LGA 28 chân, thân 5,20 × 3,80 mm, cao tối đa 1,180 mm (tham chiếu 1,000 mm); sai số mặc định ±0,1 mm | `source/bno055-datasheet.pdf` tr.112, hình 13; tr.2 (ghi cao 1,13 mm) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad | 20 pad 0,250 × 0,475 mm (±0,05) ở hai cạnh dài, bước 0,50 mm; 8 pad 0,375 × 0,250 mm (±0,05) ở hai cạnh ngắn | `source/bno055-datasheet.pdf` tr.112, hình 13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân 1 | Góc có dấu chấm tròn, mép trên trái ở hình mặt trên; pad nhận dạng chân 1 kích thước 0,250 × 0,100 mm | `source/bno055-datasheet.pdf` tr.105; tr.112 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern khuyến nghị | Datasheet không ghi | `source/bno055-datasheet.pdf` tr.113 (chỉ khuyên liên hệ Bosch lấy tài liệu hàn, lắp) | Datasheet không ghi |
| Reflow | Không chì theo IPC/JEDEC J-STD-020E, nhiệt độ đỉnh đến 260 °C. MSL 1 | `source/bno055-datasheet.pdf` tr.113 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Xử lý | Chống tĩnh điện như linh kiện CMOS; chân vào không dùng phải nối mức logic xác định | `source/bno055-datasheet.pdf` tr.113 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Breakout, không thuộc datasheet chip

Datasheet trên chỉ mô tả chip LGA-28. Breakout dùng trên BB0 và BB1 không có datasheet đi kèm trong repo: nhãn chân, PS0 và PS1 có nối sẵn GND hay phải tự nối, COM3 nối sẵn mức nào (quyết định 0x28 hay 0x29), có điện trở kéo SDA, SCL trên module hay không, có bộ đổi mức hay LDO hay không, phải nhìn mạch thật. Kiểm bằng mắt trước khi nối. Khi biết, ghi vào đây cùng ngày đo.

### Breakout GY-BNO055

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thứ tự chân | 1 hàng 8 chân, bước 2,54 mm: VIN, GND, SCL/Rx, SDA/Tx, ADD, INT, BOOT, REST | Ảnh sản phẩm người làm gửi, 2026-12-21 | Xem trên ảnh shop, chưa đối chiếu board thật |
| Linh kiện trên board | Có một IC SOT-23 cạnh hàng chân, nhiều khả năng là LDO cho chân VIN; PS0, PS1, mức mặc định của ADD và điện trở kéo SDA/SCL chưa rõ | Ảnh sản phẩm người làm gửi, 2026-12-21 | Suy từ ảnh, chưa đo |
