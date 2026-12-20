# AO3401A

P-MOSFET (AOS, 30 V, gói SOT23) làm công tắc phía cao (high-side) trên BB1. LCSC C15127 là AO3401A; datasheet gọi linh kiện là AO3401A.

Datasheet: `source/ao3401a-datasheet.pdf` (Alpha & Omega Semiconductor, Rev 3.1, 2023-12). Số trang `tr.N` là số trang in trên PDF.

## Chân và marking

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Chân | Gói SOT23 có ba chân G, S, D. Datasheet không đánh số chân; hình trên bản vẽ cho D một chân riêng một cạnh, G và S hai chân còn lại. Đối chiếu bản vẽ footprint của EDA trước khi nối | `source/ao3401a-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Marking | Datasheet không ghi mã marking (không có "A19T") | `source/ao3401a-datasheet.pdf` tr.1–5 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VDS | −30 V (tối đa); BVDSS tối thiểu −30 V (ID = −250 µA, VGS = 0) | `source/ao3401a-datasheet.pdf` tr.1; tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VGS tối đa | ±12 V | `source/ao3401a-datasheet.pdf` tr.1, bảng Absolute Maximum Ratings | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VGS(th) | Min −0,5 V, typ −0,9 V, max −1,3 V (VDS = VGS, ID = −250 µA) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RDS(on), VGS = −4,5 V | Typ 47 mΩ, max 60 mΩ (ID = −3,5 A) | `source/ao3401a-datasheet.pdf` tr.2; tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RDS(on), VGS = −2,5 V | Typ 60 mΩ, max 85 mΩ (ID = −2,5 A). Datasheet không ghi RDS(on) ở VGS thấp hơn −2,5 V | `source/ao3401a-datasheet.pdf` tr.2; tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RDS(on), VGS = −10 V | Typ 41 mΩ, max 50 mΩ (ID = −4,0 A); ở TJ = 125 °C: typ 62 mΩ, max 75 mΩ | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Sụt áp tính từ trên | 85 mΩ × 0,5 A = 42,5 mV (VGS = −2,5 V, mức max, 25 °C) | Tính từ `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| ID liên tục | −4 A (TA = 25 °C); −3,2 A (TA = 70 °C). Giá trị ở VGS = −10 V | `source/ao3401a-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| ID xung | −27 A (IDM, lặp lại, giới hạn bởi TJ tối đa 150 °C) | `source/ao3401a-datasheet.pdf` tr.1, chú thích C | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Công suất tản | 1,4 W (TA = 25 °C); 0,9 W (TA = 70 °C) | `source/ao3401a-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ | TJ và lưu trữ −55 đến 150 °C | `source/ao3401a-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt trở | RθJA 70 °C/W typ, 90 max (t ≤ 10 s); 100 typ, 125 max (steady-state, bo FR-4 1 in², đồng 2 oz). RθJL 63 typ, 80 max | `source/ao3401a-datasheet.pdf` tr.1, chú thích A, D | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng rò | IDSS tối đa −1 µA (VDS = −30 V, VGS = 0), −5 µA ở TJ = 55 °C. IGSS tối đa ±100 nA (VGS = ±12 V) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Diode thân | VSD typ −0,7 V, tối đa −1 V (IS = −1 A); IS liên tục tối đa −2 A | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện dung, gate charge | Ciss 645 pF, Coss 80 pF, Crss 55 pF; Qg 14 nC (VGS = −10 V), 7 nC (VGS = −4,5 V) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Thời gian đóng ngắt | tD(on) 6,5 ns, tr 3,5 ns, tD(off) 41 ns, tf 9 ns (VGS = −10 V, VDS = −15 V, RL = 3,75 Ω) | `source/ao3401a-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Mục đích theo datasheet | Công tắc tải hoặc ứng dụng chung; điện áp gate thấp đến 2,5 V | `source/ao3401a-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
