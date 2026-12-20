# RT9080-33GJ5

LDO 3,3 V (Richtek RT9080, gói TSOT-23-5) cấp cho toàn mạch BB1. Đã chốt cho sản phẩm.

Không dùng TPS7A02 vì dòng ra không đủ cho ESP32-S3 khi bật WiFi.

Datasheet: `source/rt9080-datasheet.pdf` (Richtek DS9080-09, 2024-12). LCSC C841192. Số trang `tr.N` là số trang in trên PDF. Datasheet gọi gói là TSOT-23-5. Mã `-33GJ5`: `33` = 3,3 V, `G` = Green, `J5` = TSOT-23-5 (tr.1).

## Chân (TSOT-23-5)

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | VIN | Nguồn vào. Đặt tụ 1 µF gần chân | `source/rt9080-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 2 | GND | Đất | `source/rt9080-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 3 | EN | Cao: bật. Dưới 0,4 V: tắt. Mức CMOS, không để floating | `source/rt9080-datasheet.pdf` tr.4, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 4 | NC | Không nối bên trong (bản RT9080N dùng làm SNS). Nối GND được để mở rộng đồng tản nhiệt | `source/rt9080-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 5 | VOUT | Ngõ ra. Tụ 1 µF trở lên (hiệu dụng ≥ 0,7 µF) | `source/rt9080-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Điện áp ra | 3,3 V, sai số ±2 % (ILOAD = 1 mA), tức 3,234–3,366 V | `source/rt9080-datasheet.pdf` tr.6, bảng 14 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VIN khuyến nghị | 1,2–5,5 V | `source/rt9080-datasheet.pdf` tr.5, mục 12 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp tối đa tuyệt đối | VIN, VOUT, EN so với GND: −0,3 đến 6,5 V. VOUT so với VIN: −6,5 đến 0,3 V. Tj 150 °C | `source/rt9080-datasheet.pdf` tr.5, mục 10 | Đọc từ datasheet, chưa đo, 2026-12-09 |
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
| Công suất tản tối đa (TSOT-23-5, 25 °C) | 0,99 W trên bo test 4 lớp theo JEDEC 51-7; giảm khi nhiệt độ môi trường tăng (hình 5) | `source/rt9080-datasheet.pdf` tr.14, tr.15 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Công suất tản thực tế (tính từ trên) | (VIN − 3,3 V) × I: 4,2 V và 500 mA = 0,45 W; 5 V và 500 mA = 0,85 W | Tính từ `source/rt9080-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước gói, footprint | Mục 19.1 (outline TSOT-23-5) và 20.1 (footprint) | `source/rt9080-datasheet.pdf` tr.17, tr.19 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Marking | Datasheet không ghi, hỏi sales Richtek | `source/rt9080-datasheet.pdf` tr.1, mục 5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
