# Module e-paper WeAct 3.7": chân và đầu nối

Có ba chỗ cần phân biệt: đầu 8 chân nối ra ngoài (nơi ESP32 đấu dây), điện trở nối tiếp trên tín hiệu, và đầu FPC 24 chân nối vào panel.

## Ví dụ

Đấu ESP32 với module: chân BUSY của module vào một GPIO đầu vào, các chân RES, D/C, CS vào GPIO đầu ra, SCL vào chân SCK của SPI, SDA vào chân MOSI của SPI. Cấp 3,3 V vào VCC và nối GND. Số GPIO cụ thể của bo BB0 nằm ở `boards/bb0.md`.

## Đầu 8 chân ra ngoài

Cùng 8 tín hiệu có hai chỗ hàn song song: hàng chân 2 × 4 bước 2,54 mm (`P1`) và đầu Wafer 1,25 mm 8 chân (`J2`). Đánh số hai nơi trùng nhau. Đầu Wafer `J2` nằm cạnh hàng 2 × 4, chân 8 ở trên, chân 1 ở dưới (cùng chiều với `P1`); trên sơ đồ `J2` còn hai chân vỏ nối GND (PIN0, hai chân kẹp).


| Chân | Tên in trên module | Hướng (tính từ ESP32) | Chức năng                                                   | Chân UC8253 |
| ------- | ---------------------- | --------------------------- | --------------------------------------------------------------- | -------------- |
| 1     | BUSY                 | Vào                      | Mức thấp = controller đang bận, không được gửi lệnh | BUSY_N       |
| 2     | RES                  | Ra                        | Reset phần cứng, tích cực mức thấp                      | RST_N        |
| 3     | D/C                  | Ra                        | Thấp = byte kế là lệnh; cao = byte kế là dữ liệu      | DC           |
| 4     | CS                   | Ra                        | Chọn chip, tích cực mức thấp                             | CSB          |
| 5     | SCL                  | Ra                        | Xung nhịp SPI (SCK)                                          | SCL          |
| 6     | SDA                  | Ra                        | Dữ liệu SPI (MOSI)                                          | SDA          |
| 7     | GND                  |                           | Mass                                                          |              |
| 8     | VCC                  |                           | Nguồn vào của module (xem `electrical.md`)                 |              |

Ghi chú:

- Không có chân MISO. Controller trả dữ liệu đọc trên chính chân SDA (UC8253 tr.41–42). ESP32 đọc được bằng device SPI bán song công 3 dây, để chân MOSI vừa ghi vừa đọc; đã chạy trên BB0 (2026-10-30, `interface.md`).
- Bản vẽ hình dạng in nhãn theo cột dọc, số chân 1 và 2 nằm ở đầu dưới của hàng 2 × 4, số 7 và 8 ở đầu trên.

### Bố trí chân `P1` trên bo

Nhìn từ mặt trên bo (mặt có chữ lụa, như bản vẽ hình dạng), hàng 2 × 4 có 2 cột dọc và 4 hàng ngang. Số lẻ (1, 3, 5, 7) ở cột sát cạnh phải của bo, số chẵn (2, 4, 6, 8) ở cột bên trái. Chân 1 nằm ở hàng dưới cùng, chân 7 và 8 ở hàng trên cùng. Sơ đồ (`P1`, 2,54 mm) đánh số theo cùng quy tắc lẻ phải, chẵn trái: 1-2, 3-4, 5-6, 7-8 là từng hàng ngang.

| Hàng (từ dưới lên) | Cột phải (lẻ) | Cột trái (chẵn) |
|---|---|---|
| 1 (dưới cùng) | 1 BUSY | 2 RES |
| 2 | 3 D/C | 4 CS |
| 3 | 5 SCL | 6 SDA |
| 4 (trên cùng) | 7 GND | 8 VCC |

Toạ độ tâm chân tính từ góc trên trái của bo (nhìn mặt trên, X sang phải, Y xuống dưới), đơn vị mm, xem `mechanical.md`:

| Chân | X | Y |
|---|---|---|
| 1 | 103,86 | 15,92 |
| 2 | 101,32 | 15,92 |
| 3 | 103,86 | 13,38 |
| 4 | 101,32 | 13,38 |
| 5 | 103,86 | 10,84 |
| 6 | 101,32 | 10,84 |
| 7 | 103,86 | 8,30 |
| 8 | 101,32 | 8,30 |

Nguồn: `source/module-board-shape-3.7.pdf` tr.1 (kích thước 1,93 và 8,30 ghi trên bản vẽ; bước 2,54 mm đo lại từ toạ độ vector của hình, khớp sơ đồ `P1` ghi "2.54"). Trạng thái: `Đọc từ datasheet, chưa đo, 2026-12-21`. Hàng 2 × 4 là chân xuyên lỗ (thân nhựa đen ở mặt trên, đầu hàn lộ ra mặt dưới, theo hình 3D tr.2–3); hình không ghi đường kính chân hay lỗ, nên chọn footprint theo header 2,54 mm tiêu chuẩn và đo chân thật bằng thước kẹp.

## Điện trở nối tiếp trên tín hiệu

Sáu tín hiệu BUSY, RES, D/C, CS, SCL, SDA đều đi qua điện trở 100 Ω nối tiếp (R3–R8, cỡ 0402) giữa đầu 8 chân và panel. Điện trở này không đổi logic; mục đích (nhiều khả năng là giảm nhiễu và đỉnh dòng) là suy luận, sơ đồ không ghi.

## Chọn SPI 3 dây hay 4 dây

Chân BS của controller chọn kiểu giao tiếp. Trên module, BS đi qua điện trở 5,1 kΩ (R9) tới hai cầu hàn:


| Cầu hàn | Nối BS tới  | Kiểu SPI                          |
| ----------- | --------------- | ------------------------------------ |
| SB1       | GND           | 4 dây (BS thấp), dùng chân D/C |
| SB2       | VDD33 (3,3 V) | 3 dây (BS cao), dữ liệu 9 bit   |

Các ví dụ của WeAct điều khiển chân D/C nên module chạy 4 dây. Sơ đồ vẽ R9 đi tới SB1 (GND) và SB2 (VDD33) song song, nên chỉ được hàn một trong hai. Danh sách "SB1,2,4,5 đã hàn" ghi ở `electrical.md` có cả SB1 lẫn SB2: nếu cả hai cùng đóng thì VDD33 nối thẳng xuống GND (R9 không nằm giữa SB2 và VDD33), nên danh sách đó cần kiểm tra lại bằng đồng hồ trước khi cấp nguồn. Trạng thái hàn thật của SB1/SB2 trên module chưa kiểm tra bằng đồng hồ. Nếu dùng 3 dây thì UC8253 yêu cầu chân DC nối GND (UC8253 tr.7), mà trên module chân D/C đi thẳng ra đầu 8 chân nên ESP32 phải giữ D/C ở mức thấp.

## Đầu FPC 24 chân vào panel (J1)

`J1` là đầu FPC bước 0,5 mm, 24 chân. Sơ đồ WeAct đánh số J1 ngược chiều với bảng chân của panel: chân J1 = 25 − chân panel. Ví dụ: SDA là chân 14 của panel, nên ở J1 là chân 11.


| Chân panel | Tín hiệu panel | Chân J1 | Nối tới trên module |
| --- | --- | --- | --- |
| 1 | NC | 24 | Để hở (panel ghi "Keep Open") |
| 2 | GDR | 23 | Cổng MOSFET Q1 của mạch tăng áp |
| 3 | RESE | 22 | Điện trở cảm biến dòng R2 (2,2 Ω) của mạch tăng áp |
| 4 | NC | 21 | Để hở (panel ghi "Keep Open") |
| 5 | VSH2 | 20 | Tụ C2 1 µF về GND |
| 6 | TSCL | 19 | Không nối (cảm biến nhiệt I²C ngoài, module không dùng) |
| 7 | TSDA | 18 | Không nối (như TSCL) |
| 8 | BS1 | 17 | Chọn SPI 3/4 dây qua R9, SB1/SB2 |
| 9 | BUSY | 16 | BUSY (qua R3) |
| 10 | RES# | 15 | RES (qua R4) |
| 11 | D/C# | 14 | D/C (qua R5) |
| 12 | CS# | 13 | CS (qua R6) |
| 13 | SCL | 12 | SCL (qua R7) |
| 14 | SDA | 11 | SDA (qua R8) |
| 15 | VDDIO | 10 | VDD33 (3,3 V) |
| 16 | VCI | 9 | VDD33 (3,3 V) |
| 17 | VSS | 8 | GND |
| 18 | VDD | 7 | Tụ C10 1 µF về GND (VDD lõi do controller tự tạo) |
| 19 | VPP | 6 | Không nối (chân "FOR TEST") |
| 20 | VSH1 | 5 | Tụ C11 1 µF về GND |
| 21 | VGH | 4 | Rail điện áp cực cổng dương (net E_VGH), có tụ lọc C7 1 µF về GND |
| 22 | VSL | 3 | Tụ C13 1 µF về GND |
| 23 | VGL | 2 | Rail điện áp cực cổng âm (net E_VGL), có tụ lọc C1 1 µF về GND |
| 24 | VCOM | 1 | Tụ C14 1 µF về GND |
| (vỏ) | | 25, 26 | GND (hai chân kẹp của đầu nối) |

Nguồn bảng: tên và chức năng chân panel ở `source/gdey037t03-spec.pdf` tr.7; cột J1 và linh kiện nối ở `source/module-schematic-4.2-3.7.pdf` (1 trang). Trạng thái: `Đọc từ datasheet, chưa đo, 2026-12-21`. Hàng 1, 2, 3, 8–16, 21, 23 đã có ở bản cũ và khớp; hàng 4–7, 17–20, 22, 24, 25–26 là hàng thêm. Bản cũ ghi chân panel 4 là NC (đúng với panel tr.7); chân panel 5 là VSH2 và không còn trong danh sách NC.

File sơ đồ có tiêu đề "4.2 Inch" vì WeAct dùng chung một trang cho hai cỡ 4,2" và 3,7". Các chân lọc nguồn của panel (VCOM, VSL, VSH1, VSH2, VDD) đều chỉ có tụ 1 µF về GND; VPP, TSCL, TSDA không nối.

Đối chiếu gốc: `source/module-schematic-4.2-3.7.pdf` (1 trang); `source/module-board-shape-3.7.pdf` tr.1–3; `source/gdey037t03-spec.pdf` tr.7; `source/panel-e037a75-a0-spec.pdf` tr.6–8 (panel khác, chỉ tham khảo); `source/uc8253-datasheet.pdf` tr.6–7.
