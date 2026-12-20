# AO3401A

P-MOSFET (AOS, 30 V, gói SOT23) làm công tắc phía cao (high-side) trên BB1. LCSC C15127 là AO3401A; datasheet gọi linh kiện là AO3401A.

Datasheet: `source/ao3401a-datasheet.pdf` (Alpha & Omega Semiconductor, Rev 3.1, 2023-12, 5 trang). Số trang `tr.N` là số trang in trên PDF ("Page N of 5"). Datasheet không có bản vẽ cơ khí gói, land pattern hay điều kiện hàn.

## Chân và marking

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Chân | Gói SOT23 có ba chân G, S, D. Datasheet không đánh số chân. Hình 3D cho D là chân đứng riêng một cạnh, G và S là hai chân cùng cạnh còn lại | `source/ao3401a-datasheet.pdf` tr.1, hình Top View / Bottom View | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân 1 | Trên hình Top View, chấm đánh dấu trên mặt gói nằm cạnh chân G, suy ra chân 1 = G, chân 2 = S, chân 3 = D (D là chân đứng riêng). Đối chiếu lại với bản vẽ footprint của EDA trước khi nối | Suy ra từ `source/ao3401a-datasheet.pdf` tr.1 | Suy ra từ hình, chưa đo, 2026-12-21 |
| Ký hiệu mạch | P-channel: gate G, source S, drain D; diode thân có anode ở D, cathode ở S (dẫn từ D sang S khi gate không bật) | `source/ao3401a-datasheet.pdf` tr.1, ký hiệu MOSFET | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Marking | Datasheet không ghi mã marking (không có "A19T") | `source/ao3401a-datasheet.pdf` tr.1–5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước gói, land pattern | Datasheet không ghi (không có bản vẽ gói SOT23). Gói SOT23 chuẩn: pitch chân 0,95 mm, thân khoảng 2,9 × 1,3 mm; dùng footprint SOT-23 chuẩn của EDA | Kiến thức chung, chưa đối chiếu datasheet | Kiến thức chung, chưa đối chiếu datasheet |
| Nhiệt độ hàn / reflow | Datasheet không ghi | `source/ao3401a-datasheet.pdf` tr.1–5 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Giá trị tối đa tuyệt đối (TA = 25 °C)

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VDS | −30 V | `source/ao3401a-datasheet.pdf` tr.1, Absolute Maximum Ratings | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VGS | ±12 V | `source/ao3401a-datasheet.pdf` tr.1, Absolute Maximum Ratings | Đọc từ datasheet, chưa đo, 2026-12-09 |
| ID liên tục | −4 A (TA = 25 °C); −3,2 A (TA = 70 °C). Bảng Absolute Maximum không ghi VGS; Product Summary ghi ID −4,0 A ở VGS = −10 V | `source/ao3401a-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| ID xung | IDM −27 A (lặp lại, giới hạn bởi TJ tối đa 150 °C) | `source/ao3401a-datasheet.pdf` tr.1, chú thích C | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Công suất tản PD | 1,4 W (TA = 25 °C); 0,9 W (TA = 70 °C) (tính theo RθJA t ≤ 10 s, TJ(MAX) = 150 °C) | `source/ao3401a-datasheet.pdf` tr.1, chú thích B | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ | TJ và lưu trữ −55 đến 150 °C | `source/ao3401a-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt trở | RθJA 70 °C/W typ, 90 max (t ≤ 10 s); 100 typ, 125 max (steady-state, bo FR-4 1 in², đồng 2 oz, không khí tĩnh). RθJL 63 typ, 80 max | `source/ao3401a-datasheet.pdf` tr.1, chú thích A, D | Đọc từ datasheet, chưa đo, 2026-12-09 |

Datasheet không có bảng Recommended Operating Conditions riêng.

## Đặc tính tĩnh (TJ = 25 °C)

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| BVDSS | Tối thiểu −30 V (ID = −250 µA, VGS = 0) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VGS(th) | Min −0,5 V, typ −0,9 V, max −1,3 V (VDS = VGS, ID = −250 µA) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RDS(on), VGS = −10 V | Typ 41 mΩ, max 50 mΩ (ID = −4,0 A); ở TJ = 125 °C: typ 62 mΩ, max 75 mΩ | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RDS(on), VGS = −4,5 V | Typ 47 mΩ, max 60 mΩ (ID = −3,5 A) | `source/ao3401a-datasheet.pdf` tr.2; tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RDS(on), VGS = −2,5 V | Typ 60 mΩ, max 85 mΩ (ID = −2,5 A). Datasheet không ghi RDS(on) ở VGS thấp hơn −2,5 V trong bảng | `source/ao3401a-datasheet.pdf` tr.2; tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RDS(on) theo VGS (đồ thị) | ID = −4 A, 25 °C: khoảng 55 mΩ ở VGS = −3 V; tăng vọt khi VGS tiến về −2 V (vượt 150 mΩ gần −2 V). Đọc từ đồ thị, sai số cỡ ±5 mΩ | `source/ao3401a-datasheet.pdf` tr.3, hình 5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| RDS(on) theo nhiệt độ (đồ thị) | Chuẩn hoá về 25 °C: khoảng 1,5 lần ở 125 °C, khoảng 1,7 lần ở 150 °C, cùng đường cong cho cả ba mức VGS | `source/ao3401a-datasheet.pdf` tr.3, hình 4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sụt áp tính từ trên | 85 mΩ × 0,5 A = 42,5 mV (VGS = −2,5 V, mức max, 25 °C) | Tính từ `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| ID(on) | Tối thiểu −27 A (VGS = −10 V, VDS = −5 V) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| gFS | Typ 17 S (VDS = −5 V, ID = −4,0 A) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng rò | IDSS tối đa −1 µA (VDS = −30 V, VGS = 0), −5 µA ở TJ = 55 °C. IGSS tối đa ±100 nA (VDS = 0, VGS = ±12 V) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Diode thân | VSD typ −0,7 V, tối đa −1 V (IS = −1 A, VGS = 0); IS liên tục tối đa −2 A | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Đặc tính động

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Điện dung | Ciss 645 pF, Coss 80 pF, Crss 55 pF (VGS = 0, VDS = −15 V, 1 MHz) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện trở gate Rg | Min 4 Ω, typ 7,8 Ω, max 12 Ω (VGS = 0, VDS = 0, 1 MHz) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gate charge | Qg 14 nC (VGS = −10 V), 7 nC (VGS = −4,5 V); Qgs 1,5 nC; Qgd 2,5 nC (VDS = −15 V, ID = −4,0 A) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thời gian đóng ngắt | tD(on) 6,5 ns, tr 3,5 ns, tD(off) 41 ns, tf 9 ns (VGS = −10 V, VDS = −15 V, RL = 3,75 Ω, RGEN = 3 Ω) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Diode thân, hồi phục | trr 11 ns, Qrr 3,5 nC (IF = −4,0 A, dI/dt = 100 A/µs) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đặc tính ra, truyền | Ở VGS = −2,0 V dòng bão hoà khoảng 6 A; ở −2,5 V khoảng 15 A. Ở VDS = −5 V, ID bắt đầu tăng quanh VGS = −1,3 đến −1,5 V (25 °C) | `source/ao3401a-datasheet.pdf` tr.3, hình 1, hình 2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mục đích theo datasheet | Công tắc tải hoặc ứng dụng chung; điện áp gate thấp đến 2,5 V | `source/ao3401a-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Mạch ứng dụng khuyến nghị | Datasheet không ghi (chỉ có mạch thử) | `source/ao3401a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
