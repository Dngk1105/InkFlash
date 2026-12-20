# INMP441

Mic MEMS số omni (lỗ âm ở đáy), xuất I2S 24 bit, nối thẳng vi điều khiển, không cần codec. Chỉ dùng trên breakout ở breadboard; mic của sản phẩm chưa chốt. Trên BB1 dùng lại breakout từ BB0.

Datasheet: `source/inmp441-datasheet.pdf` (InvenSense, DS-INMP441-00, Rev 1.0, 2014-02-06; bản lấy từ mirror của Farnell. Mouser có Rev 1.1 ngày 2014-05-21 nhưng tải về không được). Số trang `tr.N` là số trang in trên PDF.

- Chân L/R phải nối GND hoặc 3V3, không để hở. Datasheet chỉ ghi mức thấp là kênh trái, mức cao là kênh phải; không ghi mức mặc định khi chân hở.

## Chân (gói 9 chân, nhìn từ đáy)

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | SCK | Serial-data clock của I2S | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 2 | SD | Serial-data out của I2S. Tri-state khi không phát; nên có điện trở kéo xuống 100 kΩ trên đường SD | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 3 | WS | Word select của I2S | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 4 | L/R | Chọn kênh. Thấp: mic xuất ở kênh trái. Cao: kênh phải. Datasheet không ghi mức mặc định khi để hở; hình 7 nối L/R thẳng GND hoặc VDD | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 5, 6, 9 | GND | Đất. Datasheet ghi nối tất cả vào GND của PCB. Chân 5 là pad GND ở giữa, vòng quanh lỗ âm (hình 3, hình outline tr.19) | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 7 | VDD | Nguồn 1,8 đến 3,3 V; tụ 0,1 µF nối với chân 6 | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 8 | CHIPEN | Thấp (GND): tắt mic, vào power-down. Cao (VDD): bật. Datasheet không ghi ngưỡng VIH/VIL riêng cho CHIPEN và không ghi chân hở mặc định; hình 7 nối thẳng VDD | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Nhìn từ đáy (hình 3, tr.8): cột trái từ dưới lên là SCK (1), SD (2), WS (3), L/R (4); cột phải từ dưới lên là GND (9), CHIPEN (8), VDD (7), GND (6). Lỗ âm và pad GND chân 5 ở giữa (hình 3 vẽ phía trên, giữa hai cột). Hình outline (tr.19) vẽ cùng 9 chân theo hướng khác: xem mục Gói và footprint.

## Nguồn, hiệu năng

Điều kiện đo: TA −40 đến 85 °C, VDD 1,8 đến 3,3 V, clock 2,4 MHz, CLOAD 30 pF (tr.4). Min và max đảm bảo trên toàn dải nhiệt, áp, clock; typ không đảm bảo.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VDD vận hành | Min 1,62 V, max 3,63 V (bảng điện); văn bản chân ghi 1,8 đến 3,3 V | `source/inmp441-datasheet.pdf` tr.4; tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tối đa tuyệt đối | VDD −0,3 đến +3,63 V. Chân số: −0,3 V đến VDD + 0,3 V hoặc 3,63 V, lấy giá trị nhỏ hơn. Nhiệt độ vận hành −40 đến +85 °C, lưu trữ −55 đến +150 °C | `source/inmp441-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tối đa tuyệt đối, cơ khí và âm | Sound pressure level 160 dB; sốc cơ 10.000 g; rung theo MIL-STD-883 method 2007 điều kiện B; nhiệt độ có bias −40 đến +85 °C | `source/inmp441-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ESD | Linh kiện nhạy ESD (cảnh báo ở tr.6); datasheet không ghi mức HBM/CDM | `source/inmp441-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, VDD = 1,8 V | Normal typ 1,4 mA, max 1,6 mA. Standby max 0,8 mA. Power-down max 2 µA | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, VDD = 3,3 V | Normal typ 2,2 mA, max 2,5 mA. Standby max 0,8 mA. Power-down max 4,5 µA | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp ra SD (VOH, VOL) | VDD = 1,8 V: VOL max 0,1 × VDD ở ISINK 0,25 mA, 0,3 × VDD ở 0,7 mA; VOH min 0,9 × VDD ở 0,25 mA, 0,7 × VDD ở 0,7 mA. VDD = 3,3 V: VOL max 0,1 × VDD ở 0,5 mA, 0,3 × VDD ở 1,7 mA; VOH min 0,9 × VDD ở 0,5 mA, 0,7 × VDD ở 1,7 mA. Giới hạn từ đặc trưng hoá, không thử sản xuất | `source/inmp441-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sensitivity | −26 dBFS typ (min −29, max −23), 1 kHz, 94 dB SPL | `source/inmp441-datasheet.pdf` tr.4; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| SNR | 61 dBA typ (20 Hz–20 kHz, A-weighted) | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| EIN, dynamic range | 33 dBA SPL; 87 dB | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Noise floor | −87 dBFS typ (20 Hz–20 kHz, A-weighted, RMS) | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đáp tuyến tần số | −3 dB ở 60 Hz và ở 15 kHz | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| THD | Max 3 % ở 105 dB SPL | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Âm lượng tối đa | 120 dB SPL (đỉnh) | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| PSR | −75 dBFS typ (217 Hz, 100 mVp-p chồng lên VDD = 1,8 V) | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| PSR theo tần số | Đường cong điển hình: khoảng −72 dB ở 100 Hz, khoảng −69 dB ở 1 kHz, khoảng −51 dB ở 10 kHz (đọc từ đồ thị, không phải số bảng) | `source/inmp441-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Output code | −26 dBFS tương ứng đỉnh 420.426 (full-scale 2^23 − 1) cho tín hiệu 1 kHz, 1 Pa RMS | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Giao diện I2S, clock

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Định dạng | I2S slave, 24 bit bù hai, MSB trước; MSB trễ một chu kỳ SCK so với đầu mỗi nửa frame | `source/inmp441-datasheet.pdf` tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Số SCK mỗi frame | Phải đúng 64 chu kỳ SCK cho mỗi frame stereo (32 mỗi word): fSCK = 64 × fWS | `source/inmp441-datasheet.pdf` tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| fSCK | 0,5 đến 3,2 MHz; chu kỳ SCK tối thiểu 312 ns; SCK high và low tối thiểu 50 ns | `source/inmp441-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| fWS (sample rate) | 7,8 đến 50 kHz | `source/inmp441-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| WS | Setup tối thiểu 0 ns, hold tối thiểu 20 ns so với SCK | `source/inmp441-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức logic vào | L/R, WS, SCK: VIH min 0,7 × VDD; VIL max 0,25 × VDD | `source/inmp441-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| SD | Tri-state ngay sau LSB để mic khác dùng chung đường. Cần điện trở 100 kΩ kéo xuống trên đường SD khi mọi mic tri-state | `source/inmp441-datasheet.pdf` tr.8; tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Stereo | Hai mic dùng chung SD: một mic L/R thấp, một mic L/R cao | `source/inmp441-datasheet.pdf` tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bộ lọc số | Band-pass: high-pass −3 dB ở 3,7 Hz (tại fS = 48 kHz), low-pass dải thông 0,423 × fS (20,3 kHz ở 48 kHz), ripple ±0,04 dB, suy hao dải chặn 60 dB. Group delay 17,2/fS (359 µs ở 48 kHz, 1078 µs ở 16 kHz). High-pass −0,5 dB ở 10,4 Hz, −0,1 dB ở 21,6 Hz (fS = 48 kHz, tần số cắt tỉ lệ theo fS); thêm high-pass −3 dB ở 60 Hz của chính màng MEMS. Low-pass: nửa biên độ ở 24 kHz, −6 dB ở 0,5 × fS (tr.13) | `source/inmp441-datasheet.pdf` tr.4; tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Chế độ nguồn, khởi động

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Khởi động sau khi cấp VDD | Ngõ ra bằng 0 trong 2^18 chu kỳ SCK đầu (85 ms ở SCK = 3,072 MHz) | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khởi động lại sau khi cấp VDD | Luôn mất 2^17 chu kỳ SCK để chạy lại sau khi cấp VDD (43 ms ở 3,072 MHz); thêm 2^18 chu kỳ đầu ngõ ra bằng 0 như dòng trên | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Normal | SCK chạy và CHIPEN cao | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Standby | SCK dừng, CHIPEN cao. Chạy lại sau 2^14 chu kỳ SCK (5 ms ở 3,072 MHz). Chỉ vào standby từ normal, không chuyển thẳng giữa standby và power-down | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Power-down | CHIPEN thấp, bất kể SCK. Chạy lại sau 2^17 chu kỳ SCK (43 ms ở 3,072 MHz) khi CHIPEN lên cao mà SCK đang chạy | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Không cấp clock khi chưa có nguồn | Không nên cấp WS, SCK khi VDD chưa có điện: bật các diode bảo vệ ESD liên tục, ảnh hưởng độ bền | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đồng bộ nhiều mic | Hai mic bật riêng cần tới 0,35 ms sau khi enable để đồng bộ | `source/inmp441-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tụ nguồn | 0,1 µF X7R hoặc tốt hơn, sát chân VDD | `source/inmp441-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cách đặt tụ nguồn | Đặt sát chân 7 (VDD), nối ngắn hai đầu, nằm trên một lớp, không via; đặt cách đều chân nguồn và đất, hoặc hơi gần chân nguồn; nối xuống mặt phẳng đất ở phía xa của tụ (hình 13). Chân 7 cũng ghi tụ 0,1 µF nối với chân 6 | `source/inmp441-datasheet.pdf` tr.15; tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Gói và footprint

Gói LGA_CAV 9 chân (9-Terminal Chip Array Small Outline No Lead Cavity), lỗ âm ở đáy cùng mặt với chân.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thân | 4,72 mm (4,62–4,82) × 3,76 mm (3,66–3,86), cao 1,00 mm (outline ghi 0,88–1,05 mm, 0,98 nom) | `source/inmp441-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad | 8 pad 0,40 × 0,60 mm; bước ngang 1,05 mm; khoảng cách dọc giữa hai hàng 2,66 mm (tâm tới tâm); 4 pad mỗi hàng | `source/inmp441-datasheet.pdf` tr.19; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân 1 | Nhìn từ đáy (hình outline): chân 1 ở góc trên bên trái, 4 ở góc trên bên phải (cùng hàng với 2, 3); chân 9 ở góc dưới bên trái, 8, 7, 6 sang phải; chân 5 là pad GND vòng quanh lỗ âm, nằm giữa hai hàng, thẳng cột với chân 4 và 6. Mặt trên có chấm pin 1 (hình 17) | `source/inmp441-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Lỗ âm | Cổng âm Ø0,25 mm (0,225–0,275) trong vòng Ø0,96 mm, ngoài là vòng Ø1,56 mm; tâm nằm thẳng cột với chân 4 và 6, cách mép thân 1,07 mm theo chiều ngang, và cách mỗi hàng pad 1,33 mm (giữa hai hàng) | `source/inmp441-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern khuyến nghị | Pad PCB 0,40 × 0,60 mm (1:1 với pad gói); bước 1,05 mm (6 khoảng); hai hàng cách nhau 2,66 mm; tổng chiều rộng tâm hàng pad 3,16 mm; vòng Ø0,96 / Ø1,56 mm quanh lỗ khoan; lỗ khoan Ø0,25 mm là tối thiểu, khuyến nghị Ø0,5 đến Ø1 mm | `source/inmp441-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Stencil khuyến nghị | Pad 0,35 × 0,55 mm; vòng cổng âm đường kính trong Ø1,05 mm, ngoài Ø1,6 mm, có rãnh 0,20 mm; vùng 4,72 × 3,76 mm; không để thiếc phủ lỗ âm | `source/inmp441-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Căn lỗ | Lỗ PCB phải thẳng hàng với lỗ gói; mức lệch không ảnh hưởng chừng nào lỗ không bị che một phần hay toàn bộ. Độ dày PCB không ảnh hưởng hiệu năng; dùng được trên PCB cứng hoặc mềm | `source/inmp441-datasheet.pdf` tr.17; tr.18 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Marking | Mặt trên in `441`, mã ngày `YY`, mã lô `XXXX`, chấm đánh dấu chân 1 | `source/inmp441-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mã order | INMP441ACEZ-R0 (cuộn 13 inch, 4500 chiếc); INMP441ACEZ-R7 (cuộn 7 inch, 1000 chiếc, sắp ngừng); −40 đến +85 °C | `source/inmp441-datasheet.pdf` tr.20 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Hàn và lắp ráp

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Profile reflow Pb-free | Ramp TL đến TP tối đa 1,25 °C/s; preheat 100 đến 200 °C trong 60 đến 75 s; ramp từ TSMAX đến TL 1,25 °C/s; trên liquidus 217 °C khoảng 50 s; đỉnh TP 260 °C (+0/−5 °C), giữ trong 5 °C quanh đỉnh 20 đến 30 s; ramp xuống tối đa 3 °C/s; từ 25 °C tới đỉnh tối đa 5 phút. Bảng ghi hai dòng cùng nhãn "Minimum Temperature (TSMIN)" (100 °C và 200 °C); hiểu dòng sau là TSMAX | `source/inmp441-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Profile Sn63/Pb37 | Preheat 100 đến 150 °C trong 60 đến 75 s; trên liquidus 183 °C trong 45 đến 75 s; đỉnh 215 °C (+3/−3 °C); các thông số khác như Pb-free | `source/inmp441-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| J-STD-020 | Linh kiện tương thích profile J-STD-020 | `source/inmp441-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gắp, đặt | Không dùng chân không chạm mặt đáy, không hút hay thổi khí qua cổng âm, không ép mạnh khi đặt; dùng đầu gắp chạm mặt nắp | `source/inmp441-datasheet.pdf` tr.18 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Rửa bo | Không để nước chạm cổng âm; không thổi khí, không rửa siêu âm | `source/inmp441-datasheet.pdf` tr.18 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn tay, khò | Datasheet không ghi riêng cho hàn tay hoặc khò; chỉ có profile reflow ở trên | — | Datasheet không ghi |

## Breakout, không thuộc datasheet chip

Datasheet trên chỉ mô tả chip. Breakout GY-INMP441 hoặc tương đương: nhãn chân, chân CHIPEN có nối sẵn lên VDD hay không, điện trở kéo SD, tụ nguồn phải nhìn mạch thật. Datasheet chip chỉ có chân SCK, SD, WS, L/R, VDD, GND, CHIPEN; module có thể ghi nhãn khác hoặc bỏ bớt chân. Kiểm bằng mắt trước khi nối. Khi biết, ghi vào đây cùng ngày đo.

### Breakout INMP441 tròn 6 chân

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thứ tự chân | 2 cột × 3 lỗ. Cột 1: L/R, WS, SCK. Cột 2: GND, VDD, SD. Không đưa CHIPEN ra | Ảnh sản phẩm người làm gửi, 2026-12-21 | Xem trên ảnh shop, chưa đối chiếu board thật |
| Khoảng cách hai cột | Chưa đo. Bước lỗ trong một cột nhiều khả năng 2,54 mm | — | Chưa có |
