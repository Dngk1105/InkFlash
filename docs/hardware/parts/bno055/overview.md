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
| CHIP_ID | Thanh ghi 0x00 đọc ra 0xA0 | `source/bno055-datasheet.pdf` tr.60 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Nguồn, điện áp, dòng

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VDD (sensor) | 2,4 V đến 3,6 V | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VDDIO (MCU, I/O) | 1,7 V đến 3,6 V | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thứ tự cấp nguồn | VDD phải có điện và đạt mức quy định trước hoặc cùng lúc với VDDIO | `source/bno055-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức logic vào (I2C, UART) | VDDIO 2,7–3,6 V: VIL max 0,3 × VDDIO, VIH min 0,55 × VDDIO. VDDIO 1,7–2,7 V: VIL max 0,25 × VDDIO, VIH min 0,7 × VDDIO | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức logic ra | VOL max 0,2 × VDDIO (typ 0,1 × VDDIO) ở IOL = 20 mA, VDDIO > 3 V. VOH min 0,8 × VDDIO ở IOH = 10 mA | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ vận hành | −40 đến +85 °C | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, normal mode | IDD + IDDIO tối đa 12,3 mA (VDD = 3 V, VDDIO = 2,5 V, 9DOF, output 100 Hz) | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, suspend mode | Tối đa 0,04 mA (dùng I2C) | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, low power mode | Bảng in min 0,33 và typ 2,72, dấu # ghi '80 % suspend và 20 % normal, 9DOF 100 Hz'. Ý nghĩa của hai số chưa rõ, không dùng làm số thiết kế khi chưa đối chiếu | `source/bno055-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Khởi động, reset, power mode

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thời gian khởi động | Từ tắt đến config mode: typ 400 ms. Từ reset đến config mode (POR time): typ 650 ms | `source/bno055-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Reset | POR chạy mỗi lần cấp nguồn. Kích hoạt lại bằng nRESET thấp ít nhất 20 ns hoặc bit RST_SYS trong SYS_TRIGGER. Sau POR chip ở CONFIGMODE | `source/bno055-datasheet.pdf` tr.19; tr.22 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Power mode | Ba chế độ chọn qua PWR_MODE: normal (00), low power (01), suspend (10); 11 không hợp lệ. Mặc định sau khởi động là normal | `source/bno055-datasheet.pdf` tr.20 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Low power mode | Không phát hiện chuyển động trong khoảng cấu hình được (mặc định 5 s) thì vào low power, chỉ accelerometer chạy; có chuyển động thì quay về normal. Chỉ dùng no-motion và any-motion interrupt | `source/bno055-datasheet.pdf` tr.20; tr.21 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Suspend mode | Hệ thống dừng, mọi sensor và MCU ngủ; thanh ghi không cập nhật. Thoát bằng cách ghi PWR_MODE | `source/bno055-datasheet.pdf` tr.21 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chuyển operation mode | CONFIGMODE sang mode khác: 7 ms. Mode khác về CONFIGMODE: 19 ms | `source/bno055-datasheet.pdf` tr.22 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Sensor

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Gia tốc kế | Dải chọn được ±2 g, ±4 g, ±8 g, ±16 g; 14 bit | `source/bno055-datasheet.pdf` tr.2; tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Con quay | Dải chọn được ±125, ±250, ±500, ±1000, ±2000 °/s; 16 bit | `source/bno055-datasheet.pdf` tr.2; tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Từ kế | Có, 3 trục. Số liệu dải đo trong bảng bị lỗi khi trích xuất, chưa ghi | `source/bno055-datasheet.pdf` tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Fusion | Các mode NDOF, IMU, COMPASS, M4G, NDOF_FMC_OFF cho quaternion, Euler, gia tốc tuyến tính, gravity | `source/bno055-datasheet.pdf` tr.22 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sai số tần số output | ±1 % (9DOF, 100 Hz, dao động nội) | `source/bno055-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Breakout, không thuộc datasheet chip

Datasheet trên chỉ mô tả chip LGA-28. Breakout dùng trên BB0 và BB1 không có datasheet đi kèm trong repo: nhãn chân, PS0 và PS1 có nối sẵn GND hay phải tự nối, COM3 nối sẵn mức nào (quyết định 0x28 hay 0x29), có điện trở kéo SDA, SCL trên module hay không, có bộ đổi mức hay LDO hay không, phải nhìn mạch thật. Kiểm bằng mắt trước khi nối. Khi biết, ghi vào đây cùng ngày đo.
