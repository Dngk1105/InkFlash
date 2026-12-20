# WS2812B

LED RGB điều khiển bằng 1 dây (Worldsemi WS2812B, gói 5050). Có sẵn trên DevKitC-1 (BB0). BB1 dùng LCSC C114586 (`WS2812B-B/W`).

Datasheet: `source/ws2812b-datasheet.pdf` (Worldsemi WS2812B, Ver. V5, 2019-02-19). Số trang `tr.N` là số trang in trên PDF.

## Kết luận về 3,3 V

| Cấu hình | Trong spec không | Căn cứ |
|---|---|---|
| VDD = 5 V, data 3,3 V từ ESP32 | Có, với biên nhỏ. Bảng "Electrical Characteristics" (VDD = 5 V, TA = 25 °C) ghi VIH tối thiểu 2,7 V cố định (không ghi theo tỉ lệ VDD) và VIL tối đa 0,7 V; DIN 3,3 V cao hơn VIH 0,6 V. Nhưng VOH tối thiểu của ESP32-S3 là 0,8 × VDD = 2,64 V (`docs/hardware/parts/esp32-s3-wroom-1/overview.md`, datasheet ESP32 tr.27), thấp hơn 2,7 V khoảng 60 mV: ở mức tối thiểu đảm bảo hai bên không chồng nhau, dù mức thực tế gần 3,3 V thường đủ. Điện trở nối tiếp 1 kΩ với CI tối đa 15 pF cho hằng số thời gian cỡ 15 ns, nhỏ hơn nhiều so với T0H tối thiểu 220 ns | `source/ws2812b-datasheet.pdf` tr.2 (bảng điện), tr.3 (CI, timing) |
| VDD = 3,3 V | Không. Khoảng VDD datasheet cho là +3,7 đến +5,3 V (bảng ghi dưới tên "Absolute Maximum Ratings"), 3,3 V nằm dưới cận dưới | `source/ws2812b-datasheet.pdf` tr.2 |
| VDD = pin 3,0–4,2 V | Chỉ phần trên 3,7 V. Datasheet không có điện áp hoặc đặc tính nào dưới 3,7 V | `source/ws2812b-datasheet.pdf` tr.2 |
| Bản datasheet khác của Worldsemi | Kiến thức chung: bản WS2812B đời cũ ghi VIH = 0,7 × VDD (3,5 V ở 5 V), khi đó 3,3 V không đạt. Datasheet V5 trong thư mục này ghi 2,7 V; module bán ở Việt Nam có thể là bản khác hoặc hàng nhái, chưa kiểm chứng | Kiến thức chung, chưa đối chiếu datasheet |
| VDD thấp hơn 5 V, data 3,3 V | Datasheet chỉ ghi VIH ở VDD = 5 V; không ghi VIH ở VDD khác. Ngoài ra VIH cho phép tới VDD + 0,7 V | `source/ws2812b-datasheet.pdf` tr.2 |

## Chân (nhìn từ trên)

Chân 1 ở góc trên trái, chân 2 góc dưới trái, chân 3 góc dưới phải (góc này vát chéo, đánh dấu cathode), chân 4 góc trên phải (`source/ws2812b-datasheet.pdf` tr.2). Datasheet không có chân NC và không có đế nhiệt; chỉ 4 pad. Mạch mẫu: các VDD nối chung, các VSS nối chung, DOUT nối DIN pixel kế tiếp; không tụ lọc riêng (tr.4). Pixel cuối: DOUT để hở (datasheet không ghi cách xử lý, suy từ mạch mẫu tr.4).

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | VDD | Nguồn (3,7–5,3 V) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 2 | DOUT | Ngõ ra dữ liệu (nối sang pixel kế tiếp) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 3 | VSS | Đất (cho cả data và nguồn) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 4 | DIN | Ngõ vào dữ liệu | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VDD | +3,7 đến +5,3 V. Datasheet đặt dải này trong bảng "Absolute Maximum Ratings" và không có bảng "Recommended Operating Conditions" riêng: coi 5,3 V là giới hạn trên, 3,7 V là giới hạn dưới để chạy | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp chân logic VI | VDD − 0,3 V đến VDD + 0,7 V (đúng chữ in). Cận dưới "VDD − 0,3 V" mâu thuẫn với VIL min = −0,3 V cùng trang: nhiều khả năng bản in sai, đúng ra là −0,3 V đến VDD + 0,7 V. | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VIH (mức cao DIN) | Tối thiểu 2,7 V, tối đa VDD + 0,7 V (VDD = 5 V, TA = 25 °C) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VIL (mức thấp DIN) | Từ −0,3 V đến tối đa 0,7 V (VDD = 5 V) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng vào DIN | Tối đa ±1 µA (VI = VDD hoặc VSS) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng tĩnh | 0,6 mA (ghi ở tiêu đề bảng LED Characteristics) | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng mỗi màu, dòng tổng | Datasheet chỉ ghi 12 mA ở điều kiện đo độ sáng và bước sóng (Red, Green, Blue). Không có bảng dòng theo màu riêng, không ghi dòng tổng khi sáng trắng, không ghi dòng ở độ sáng tối đa | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Độ sáng ở 12 mA | Đỏ 300 / 310 / 500 mcd; Lục 600 / 780 / 1000 mcd; Lam 200 / 215 / 300 mcd (min / typ / max) | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Bước sóng | Đỏ 620–630 nm (typ 621); Lục 515–525 nm (typ 520); Lam 465–475 nm (typ 471) | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Timing bit 0 | T0H 220–380 ns, T0L 580 ns–1 µs | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Timing bit 1 | T1H 580 ns–1 µs, T1L 580 ns–1 µs | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Reset | Mức thấp lớn hơn 280 µs thì chốt frame | `source/ws2812b-datasheet.pdf` tr.3; tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Tốc độ dữ liệu | 800 kbps; 24 bit mỗi pixel, thứ tự GRB, bit cao trước | `source/ws2812b-datasheet.pdf` tr.1; tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Trễ truyền DIN sang DOUT | Tối đa 300 ns (CL = 15 pF, RL = 10 kΩ, VDD = 5 V) | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện dung vào CI | Tối đa 15 pF | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước | 5,0 × 5,4 × 1,57 mm, dung sai mặc định 0,05 mm. Chi tiết footprint ở mục "Gói 5050 và footprint" | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tụ ngoài | Không cần tụ lọc riêng | `source/ws2812b-datasheet.pdf` tr.1; tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Độ nhạy ẩm, hàn | MSL "LEVEL 5a"; dùng trong 24 giờ sau khi mở túi (dưới 30 °C, 60 % RH). Đường cong reflow ở tr.7 | `source/ws2812b-datasheet.pdf` tr.6; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Mạch ứng dụng

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Mạch mẫu | VDD 5 V chung cho các pixel, GND chung, DIN nối vi điều khiển, DOUT nối DIN pixel kế tiếp. Ghi rõ "no need extra filter capacitor in PCB layout" | `source/ws2812b-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện trở nối tiếp DIN, tụ nguồn | Datasheet không có điện trở nối tiếp trên mạch mẫu và không yêu cầu tụ. Tụ 100 nF sát VDD là việc của người thiết kế | `source/ws2812b-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Fall time đầu ra LED (tTHZ) | Tối đa 120, đơn vị in là µs, ở CL = 300 pF, chân OUTR/OUTG/OUTB (đầu ra dòng LED bên trong, không phải DOUT) | `source/ws2812b-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dung sai timing | Datasheet chỉ ghi khoảng (ví dụ T0H 220–380 ns) và không ghi ±150 ns. Chu kỳ bit 1,25 µs ở 800 kbps | `source/ws2812b-datasheet.pdf` tr.1, tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cascade | Pixel thứ nhất lấy 24 bit đầu rồi phát lại phần còn lại qua DO; reset > 280 µs | `source/ws2812b-datasheet.pdf` tr.1, tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Gói 5050 và footprint

Bản vẽ `source/ws2812b-datasheet.pdf` tr.2 (nhìn mặt sau và hình "Solder Pad"). Số từ bản vẽ; ý nghĩa suy từ hình.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thân và chiều cao | Nhìn trên 5,0 × 5,0 mm; mặt sau 5,4 mm theo chiều ngang (tính cả pad); cao 1,57 ±0,05 mm, ghi thêm 0,80 ±0,03 mm; hình cạnh còn ghi 5,40 ±0,05, 4,00 ±0,05 và 3,35 ±0,05 mm mà không nói rõ cạnh nào | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad LED (mặt sau) | 4 pad, mỗi pad 0,9 × 0,9 mm | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad theo chiều dọc | Khoảng ngoài–ngoài hai pad cùng bên 4,2 mm, pad cao 0,9 mm, suy ra tâm–tâm 3,3 mm; khớp số 3,35 ±0,05 mm ở hình cạnh (suy luận) | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad PCB | Mỗi pad PCB rộng 1,5 mm (tính từ mép trong), cao 0,9 mm, khe giữa hai pad cùng hàng 3,4 mm | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern khuyến nghị | Hình "Solder Pad" như trên; datasheet không có bảng riêng | `source/ws2812b-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Hàn và reflow

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Đường cong reflow (không chì) | Preheat Tsmin 150 °C đến Tsmax 200 °C trong 60–180 s; tốc độ tăng dưới 3 °C/s; trên 217 °C (TL) trong 60–150 s; đỉnh Tp 240 °C, dưới 10 s trong vùng Tp − 5 °C; làm nguội dưới 6 °C/s; từ nhiệt độ phòng đến đỉnh dưới 6 phút. Nhiệt độ đo trên mặt thân | `source/ws2812b-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Reflow lần hai | Phơi ngoài môi trường 30 °C / 60 % RH trong 2 giờ thì còn được reflow lần hai; quá 2 giờ phải sấy 70–75 °C, ≥ 12 giờ; phơi ngoài môi trường trên 12 giờ sau lần hàn đầu thì không được reflow lần hai | `source/ws2812b-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sấy khử ẩm | 70–75 °C | `source/ws2812b-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn tay, khò | Datasheet không ghi nhiệt độ hàn tay hay khò. Đỉnh reflow 240 °C là mốc duy nhất | Datasheet không ghi | Chưa đối chiếu |
| Điều kiện lưu | Không rửa siêu âm, không dùng dung môi hữu cơ; không xếp chồng; không chạm mặt keo | `source/ws2812b-datasheet.pdf` tr.6, tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
