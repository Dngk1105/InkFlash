# WS2812B

LED RGB điều khiển bằng 1 dây (Worldsemi WS2812B, gói 5050). Có sẵn trên DevKitC-1 (BB0). BB1 dùng LCSC C114586 (`WS2812B-B/W`).

Datasheet: `source/ws2812b-datasheet.pdf` (Worldsemi WS2812B, Ver. V5, 2019-02-19). Số trang `tr.N` là số trang in trên PDF.

## Kết luận về 3,3 V

| Cấu hình | Trong spec không | Căn cứ |
|---|---|---|
| VDD = 5 V, data 3,3 V từ ESP32 | Có. VIH tối thiểu 2,7 V (đo ở VDD = 5 V) thấp hơn 3,3 V | `source/ws2812b-datasheet.pdf` tr.2 |
| VDD = 3,3 V | Không. Khoảng VDD datasheet cho là +3,7 đến +5,3 V (bảng ghi dưới tên "Absolute Maximum Ratings"), 3,3 V nằm dưới cận dưới | `source/ws2812b-datasheet.pdf` tr.2 |
| VDD = pin 3,0–4,2 V | Chỉ phần trên 3,7 V. Datasheet không có điện áp hoặc đặc tính nào dưới 3,7 V | `source/ws2812b-datasheet.pdf` tr.2 |
| VDD thấp hơn 5 V, data 3,3 V | Datasheet chỉ ghi VIH ở VDD = 5 V; không ghi VIH ở VDD khác. Ngoài ra VIH cho phép tới VDD + 0,7 V | `source/ws2812b-datasheet.pdf` tr.2 |

## Chân (nhìn từ trên)

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | VDD | Nguồn | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 2 | DOUT | Ngõ ra dữ liệu (nối sang pixel kế tiếp) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 3 | VSS | Đất (cho cả data và nguồn) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 4 | DIN | Ngõ vào dữ liệu | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VDD | +3,7 đến +5,3 V | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp chân logic VI | VDD − 0,3 V đến VDD + 0,7 V | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VIH (mức cao DIN) | Tối thiểu 2,7 V, tối đa VDD + 0,7 V (VDD = 5 V, TA = 25 °C) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VIL (mức thấp DIN) | Từ −0,3 V đến tối đa 0,7 V (VDD = 5 V) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng vào DIN | Tối đa ±1 µA (VI = VDD hoặc VSS) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng tĩnh | 0,6 mA (ghi ở tiêu đề bảng LED Characteristics) | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng mỗi màu | Datasheet chỉ ghi 12 mA ở điều kiện đo độ sáng và bước sóng (Red, Green, Blue). Không có bảng dòng theo màu riêng | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Độ sáng ở 12 mA | Đỏ 300 / 310 / 500 mcd; Lục 600 / 780 / 1000 mcd; Lam 200 / 215 / 300 mcd (min / typ / max) | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Bước sóng | Đỏ 620–630 nm (typ 621); Lục 515–525 nm (typ 520); Lam 465–475 nm (typ 471) | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Timing bit 0 | T0H 220–380 ns, T0L 580 ns–1 µs | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Timing bit 1 | T1H 580 ns–1 µs, T1L 580 ns–1 µs | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Reset | Mức thấp lớn hơn 280 µs thì chốt frame | `source/ws2812b-datasheet.pdf` tr.3; tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Tốc độ dữ liệu | 800 kbps; 24 bit mỗi pixel, thứ tự GRB, bit cao trước | `source/ws2812b-datasheet.pdf` tr.1; tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Trễ truyền DIN sang DOUT | Tối đa 300 ns (CL = 15 pF, RL = 10 kΩ, VDD = 5 V) | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện dung vào CI | Tối đa 15 pF | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước | 5,0 × 5,4 × 1,57 mm (dung sai 0,05 mm); pad hàn xem hình | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Tụ ngoài | Không cần tụ lọc riêng | `source/ws2812b-datasheet.pdf` tr.1; tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Độ nhạy ẩm, hàn | MSL "LEVEL 5a"; dùng trong 24 giờ sau khi mở túi (dưới 30 °C, 60 % RH). Đường cong reflow ở tr.7 | `source/ws2812b-datasheet.pdf` tr.6; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
