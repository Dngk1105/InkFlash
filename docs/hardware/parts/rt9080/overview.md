# RT9080-33GJ5

LDO 3,3 V (Richtek RT9080, gói TSOT-23-5) cấp cho toàn mạch BB1. Đã chốt cho sản phẩm.

Không dùng TPS7A02 vì dòng ra không đủ cho ESP32-S3 khi bật WiFi.

Datasheet: `source/rt9080-datasheet.pdf` (Richtek DS9080-09, 2024-12). LCSC C841192. Số trang `tr.N` là số trang in trên PDF. Datasheet gọi gói là TSOT-23-5. Mã `-33GJ5`: `33` = 3,3 V, `G` = Green, `J5` = TSOT-23-5 (tr.1).

## Chân (TSOT-23-5)

TSOT-23-5 không có đế tản nhiệt. Nhìn từ trên: hàng dưới chân 1 (VIN), 2 (GND), 3 (EN) từ trái sang phải; hàng trên chân 5 (VOUT) bên trái, chân 4 (NC) bên phải (`source/rt9080-datasheet.pdf` tr.4). Chân 1 ở góc dưới trái.

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | VIN | Nguồn vào. Đặt tụ gốm 1 µF trở lên sát chân để lọc nhiễu | `source/rt9080-datasheet.pdf` tr.4, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 2 | GND | Đất. Mô tả chân ghi "exposed pad phải hàn xuống PCB lớn nối GND": câu này chung cho cả hai gói, TSOT-23-5 không có exposed pad (chỉ gói ZQFN-4L 1x1 có SGND) | `source/rt9080-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 3 | EN | Cao: bật. Dưới 0,4 V: tắt. Mức CMOS, không để floating. Nối thẳng VIN nếu luôn bật | `source/rt9080-datasheet.pdf` tr.4, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 4 | NC | Không nối bên trong (bản RT9080N dùng làm SNS). Để hở không ảnh hưởng chức năng; nối GND được để mở rộng đồng tản nhiệt lớp trên. Mã `RT9080-33GJ5` là bản không SNS | `source/rt9080-datasheet.pdf` tr.1, tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 5 | VOUT | Ngõ ra. Tụ gốm 1 µF trở lên (hiệu dụng ≥ 0,7 µF), đặt sát chân, đường tới tải trở kháng thấp | `source/rt9080-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Điện áp ra | 3,3 V, sai số ±2 % (ILOAD = 1 mA), tức 3,234–3,366 V | `source/rt9080-datasheet.pdf` tr.6, bảng 14 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VIN khuyến nghị | 1,2–5,5 V | `source/rt9080-datasheet.pdf` tr.5, mục 12 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp tối đa tuyệt đối | VIN, VOUT, EN so với GND: −0,3 đến 6,5 V. VOUT so với VIN: −6,5 đến 0,3 V. Tj 150 °C. Hàn chân 260 °C, 10 s. Lưu trữ −65 đến 150 °C | `source/rt9080-datasheet.pdf` tr.5, mục 10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ khuyến nghị | Tj −40 đến 125 °C; môi trường −40 đến 85 °C | `source/rt9080-datasheet.pdf` tr.5, mục 12 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng ra tối đa | 600 mA khi VIN ≥ 2,3 V | `source/rt9080-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Current limit | Tối thiểu 610 mA, typ 1100 mA (VOUT = 90 %). Khi VOUT tụt thấp hơn, giới hạn giảm còn khoảng 0,6 A (foldback), ngắn mạch kéo dài không hỏng | `source/rt9080-datasheet.pdf` tr.6; tr.14 mục 18.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng tĩnh (Iq) | Typ 2 µA, tối đa 4 µA (ILOAD = 0 mA, VIN ≥ VOUT + VDROP) | `source/rt9080-datasheet.pdf` tr.6, bảng 14 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng ground theo tải | Khoảng 60 µA ở 1 mA, khoảng 750 µA ở 600 mA (VIN = 4,3 V, VOUT = 3,3 V, đọc từ đồ thị) | `source/rt9080-datasheet.pdf` tr.8, hình "Ground Current vs. Load Current" | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng khi tắt (EN = 0 V) | Typ 0,1 µA, tối đa 0,5 µA | `source/rt9080-datasheet.pdf` tr.6, bảng 14 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dropout ở 600 mA (VOUT ≥ 3 V) | Typ 0,31 V, tối đa 0,53 V (VDROP = VIN − VOUT khi VOUT tụt còn 98 %) | `source/rt9080-datasheet.pdf` tr.6, bảng 14 và chú thích 7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dropout ở 500 mA (VOUT = 3,3 V) | Bảng không ghi riêng. Đồ thị: khoảng 0,26 V ở 25 °C, khoảng 0,31 V ở 125 °C; ở 600 mA cùng đồ thị: khoảng 0,30 V (25 °C) và 0,39 V (125 °C). Đọc từ đồ thị, sai số cỡ ±0,02 V | `source/rt9080-datasheet.pdf` tr.9, hình "Dropout Voltage vs. Temperature" | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VIN tối thiểu để VOUT giữ 3,3 V (tính từ trên) | 600 mA: 3,3 + 0,53 = 3,83 V (giới hạn đảm bảo), 3,61 V (typ). 500 mA: khoảng 3,56 V (typ, 25 °C) | Tính từ `source/rt9080-datasheet.pdf` tr.6, tr.9 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| EN: ngưỡng | Bật khi VEN ≥ 0,9 V (tối thiểu); tắt khi VEN ≤ 0,4 V (tối đa) (VIN = 5 V). Đồ thị typ: lên khoảng 0,67–0,70 V, xuống khoảng 0,62–0,64 V khi VIN ≥ 2 V | `source/rt9080-datasheet.pdf` tr.6; tr.12 mục 17.4; tr.9 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| EN: dòng vào | Tối đa 0,1 µA (VEN = 5,5 V). EN có thể nối thẳng VIN để luôn bật | `source/rt9080-datasheet.pdf` tr.6; tr.13 mục 18.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Cin | 1 µF trở lên, gốm, đặt sát VIN và GND | `source/rt9080-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Cout | Tối thiểu 1 µF, có tính cả hệ số nhiệt độ và điện áp của tụ (hiệu dụng ≥ 0,7 µF); ESR tối thiểu 1 mΩ. Ổn định với gốm hoặc tantalum, tải 0–600 mA | `source/rt9080-datasheet.pdf` tr.1, tr.4, tr.12, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Line, load regulation | Line: 0,13 % typ, 0,35 % max (1,8–5,5 V). Load (1–600 mA): 0,5 % typ, 1 % max | `source/rt9080-datasheet.pdf` tr.6, bảng 14 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| PSRR, noise | PSRR 75 dB (1 kHz, VIN = 3 V, 50 mA, VOUT = 2,5 V). Noise 42 µVRMS với VOUT = 3,3 V (10 Hz–100 kHz, 150 mA) | `source/rt9080-datasheet.pdf` tr.6, bảng 14 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Bảo vệ | Quá nhiệt: tắt ở 150 °C, nhả sau khi nguội khoảng 20 °C, chỉ khi dòng ra > 30 mA. Có active discharge khi tắt | `source/rt9080-datasheet.pdf` tr.6; tr.12 mục 17.6, 17.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Công suất tản tối đa (TSOT-23-5, 25 °C) | 0,99 W = (125 − 25) °C / 100,7 °C/W, bo test 4 lớp theo JEDEC 51-7; giảm khi nhiệt độ môi trường tăng (hình 5) | `source/rt9080-datasheet.pdf` tr.14, tr.15 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Công suất tản thực tế (tính từ trên) | (VIN − 3,3 V) × I: 4,2 V và 500 mA = 0,45 W; 5 V và 500 mA = 0,85 W | Tính từ `source/rt9080-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước gói, footprint | Xem mục "Gói TSOT-23-5 và footprint" bên dưới | `source/rt9080-datasheet.pdf` tr.17, tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Marking | Datasheet không ghi, hỏi sales Richtek | `source/rt9080-datasheet.pdf` tr.1, mục 5 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Nhiệt trở, ESD

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| θJA (JEDEC chuẩn), TSOT-23-5 | 189,4 °C/W | `source/rt9080-datasheet.pdf` tr.5, mục 13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| θJA(EVB), TSOT-23-5 | 100,7 °C/W (bo 4 lớp 70 × 50 mm, đồng 1 oz) | `source/rt9080-datasheet.pdf` tr.5, tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| θJC(Top), θJC(Bottom), ΨJC(Top), ΨJB | 75,9; 55,8; 21,6; 67,2 °C/W | `source/rt9080-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ESD (HBM) | 2 kV | `source/rt9080-datasheet.pdf` tr.5, mục 11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tj ở công suất tản thực tế (tính) | 500 mA, VIN 4,2 V: 0,45 W. Với θJA = 189,4 °C/W (bo kém): ΔT ≈ 85 °C. Với 100,7 °C/W: ΔT ≈ 45 °C | Tính từ `source/rt9080-datasheet.pdf` tr.5, tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Mạch ứng dụng khuyến nghị

Mạch mẫu (hình 1) ở `source/rt9080-datasheet.pdf` tr.7: VIN → CIN 1 µF → pin VIN; EN nối nguồn bật; VOUT → COUT (hiệu dụng ≥ 1 µF).

| Linh kiện, bố trí | Giá trị và cách nối | Nguồn | Trạng thái |
|---|---|---|---|
| CIN | 1 µF trở lên, gốm, sát chân VIN và GND | `source/rt9080-datasheet.pdf` tr.7, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| COUT | Từ 1 µF (hiệu dụng ≥ 1 µF theo mục 17.1 và hình 1; ≥ 0,7 µF theo mô tả chân), sát chân VOUT và GND. Tăng C hoặc giảm ESR thì PSRR và đáp ứng transient tốt hơn | `source/rt9080-datasheet.pdf` tr.4, tr.7, tr.12, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| EN | Nối nguồn điều khiển hoặc VIN. Không để hở | `source/rt9080-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| NC (chân 4) | Hở hoặc nối GND | `source/rt9080-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bố trí | Tụ vào và ra sát IC để vòng công suất nhỏ nhất; đường nguồn ngắn, không dùng via cho tụ vào/ra; thêm via nhiệt dưới đồng GND (hình 7) | `source/rt9080-datasheet.pdf` tr.15, tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Chỗ datasheet tự lệch: mô tả chân ghi tụ ra "0,7 µF hiệu dụng", mục 17.1 và hình 1 ghi "tối thiểu 1 µF kể cả hệ số nhiệt độ và điện áp" (`source/rt9080-datasheet.pdf` tr.4, tr.7, tr.12). Dùng 1 µF hiệu dụng cho an toàn.

## Gói TSOT-23-5 và footprint

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Chiều cao tổng (A) | 0,700–1,000 mm | `source/rt9080-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khoảng cách đáy thân đến PCB (A1) | 0,000–0,100 mm | `source/rt9080-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bề rộng thân (B) | 1,397–1,803 mm | `source/rt9080-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bề rộng chân (b) | 0,300–0,559 mm | `source/rt9080-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khoảng ngoài hai hàng chân (C) | 2,591–3,000 mm | `source/rt9080-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thân, chiều dài (D) | 2,692–3,099 mm | `source/rt9080-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bước chân (e) | 0,838–1,041 mm (danh định 0,95 mm theo bảng footprint) | `source/rt9080-datasheet.pdf` tr.17, tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dày chân (H), dài chân (L) | 0,080–0,254 mm; 0,300–0,610 mm | `source/rt9080-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern, bước chân P1 | 0,95 mm (giữa các pad cùng hàng) | `source/rt9080-datasheet.pdf` tr.19, mục 20.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern, hai pad hàng trên P2 | 1,90 mm (giữa tâm hai pad VOUT và NC) | `source/rt9080-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern, khoảng ngoài hai hàng pad (A) | 3,60 mm | `source/rt9080-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern, khe giữa hai hàng pad (B) | 1,60 mm | `source/rt9080-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern, pad dài (C) | 1,00 mm (theo trục giữa hai hàng) | `source/rt9080-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern, pad rộng (D) | 0,70 mm | `source/rt9080-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern, bề ngang ngoài (M) | 2,60 mm, dung sai ±0,10 mm | `source/rt9080-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn | Chân 260 °C, 10 s (mục 10). Datasheet chỉ ghi gói tương thích IPC/JEDEC J-STD-020 (tr.1), không có đường cong reflow, không ghi MSL | `source/rt9080-datasheet.pdf` tr.1, tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
