# TPS22916

Công tắc tải (load switch) P-FET một kênh của Texas Instruments, 1–5,5 V, tối đa 2 A, RON typ 60 mΩ ở 5 V, rò cực thấp. Cắt nguồn các khối phụ khi không dùng. Đã chốt cho sản phẩm; chưa ghi biến thể chính xác (B, BL, C, CN, CL, CNL), các dòng bên dưới ghi theo từng biến thể.

Datasheet: `source/tps22916-datasheet.pdf` (Texas Instruments, SLVSDO5F, rev tháng 12/2021). Số trang `tr.N` là số trang in trên PDF.

## Chân (WCSP 4 bump, YFP)

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| A1 | VOUT | Ngõ ra công tắc | `source/tps22916-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| A2 | VIN | Ngõ vào công tắc (nguồn) | `source/tps22916-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| B1 | GND | Đất | `source/tps22916-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| B2 | ON | Chân bật. Tương thích GPIO logic chuẩn, dùng được với MCU GPIO 1,2 / 1,8 / 2,5 / 3,3 / 5,5 V. VIH min 1 V, VIL max 0,35 V, không phụ thuộc VIN. Không để hở: có pull-down thông minh 750 kΩ giữ ON ở mức thấp khi chưa lái | `source/tps22916-datasheet.pdf` tr.3; tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Hình trên bản vẽ: nhìn từ mặt bump, hàng B là GND, ON; hàng A là VOUT, VIN; cột 1, 2. Nhìn từ mặt laser marking thì đảo cột và đảo hàng: hàng B là ON, GND; hàng A là VIN, VOUT; cột 2, 1. Cả bốn bump đều dùng, không có bump NC. `source/tps22916-datasheet.pdf` tr.3.

## Biến thể

| Biến thể | Timing | QOD | ON | Nguồn | Trạng thái |
|---|---|---|---|---|---|
| TPS22916B | Nhanh | Có | Active High | `source/tps22916-datasheet.pdf` tr.1; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TPS22916BL | Nhanh | Có | Active Low | `source/tps22916-datasheet.pdf` tr.1; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TPS22916C | Chậm | Có | Active High | `source/tps22916-datasheet.pdf` tr.1; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TPS22916CN | Chậm | Không | Active High | `source/tps22916-datasheet.pdf` tr.1; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TPS22916CL | Chậm | Có | Active Low | `source/tps22916-datasheet.pdf` tr.1; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TPS22916CNL | Chậm | Không | Active Low | `source/tps22916-datasheet.pdf` tr.1; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Bảng so sánh ở trang 1 bị lẫn dòng khi trích; bảng này đối chiếu thêm với Table 8-1 (tr.17), mục 8.3.2 (tr.16) và dòng "N version has no QOD" ở tr.1.

Bảng chức năng (Table 8-1, tr.17): bản active high (B, C, CN) bật khi ON ≥ VIH, tắt khi ON ≤ VIL. Bản active low (BL, CL, CNL) ngược lại: bật khi ON ≤ VIL, tắt khi ON ≥ VIH. Smart pull-down chỉ nối khi ON ≤ VIL (Table 8-3): ở bản active low, ON chưa được lái thì công tắc bật (suy ra từ Table 8-1 và 8-3).

## Điện áp, dòng, RON

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Tối đa tuyệt đối | VIN −0,3 đến 6 V; VOUT −0,3 đến 6 V; VON −0,3 đến 6 V; dòng liên tục 2 A; dòng xung (dưới 300 µs, duty 2 %) 2,5 A; TJ tối đa 125 °C; lưu trữ −65 đến 150 °C; hàn 300 °C trong 10 s | `source/tps22916-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ESD | HBM ±2000 V; CDM ±500 V | `source/tps22916-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vận hành | VIN 1–5,5 V; VOUT 0–VIN (tối đa 5,5 V); VON mức cao 1–5,5 V; mức thấp 0–0,35 V; TA −40 đến 85 °C | `source/tps22916-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| RON, VIN = 5 V | 25 °C: typ 60 mΩ, max 80 mΩ; −40 đến 85 °C: max 100 mΩ; đến 105 °C: max 120 mΩ (IOUT = 200 mA) | `source/tps22916-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| RON, VIN = 3,6 V | 25 °C: typ 70 mΩ, max 90 mΩ; đến 85 °C: max 120 mΩ; đến 105 °C: max 140 mΩ | `source/tps22916-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| RON, VIN = 1,8 V | 25 °C: typ 100 mΩ, max 125 mΩ; đến 85 °C: max 150 mΩ; đến 105 °C: max 175 mΩ | `source/tps22916-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| RON, VIN = 1,2 V | 25 °C: typ 150 mΩ, max 200 mΩ; đến 85 °C: max 250 mΩ; đến 105 °C: max 300 mΩ | `source/tps22916-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| RON, VIN = 1 V | 25 °C: typ 200 mΩ, max 275 mΩ; đến 85 °C: max 325 mΩ; đến 105 °C: max 375 mΩ | `source/tps22916-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sụt áp tính từ trên | 100 mΩ × 0,2 A = 20 mV (VIN = 3,6 V thì 120 mΩ × 0,2 A = 24 mV, mức max 85 °C) | `source/tps22916-datasheet.pdf` Tính từ tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng tĩnh (đang bật) | IQ typ 0,5 µA, max 1 µA (VOUT hở) | `source/tps22916-datasheet.pdf` tr.5; tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng shutdown | B, C, CN: typ 10 nA, max 100 nA. BL, CL, CNL (active low): typ 100 nA, max 300 nA (VOUT = GND, đang tắt) | `source/tps22916-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng rò chân ON | ION ±10 nA khi bật | `source/tps22916-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Smart pull-down chân ON | RPD typ 750 kΩ khi ON ở mức VIL (tắt); ngắt khi ON lên mức VIH (Table 8-3) | `source/tps22916-datasheet.pdf` tr.5; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Thời gian đóng ngắt

Điều kiện đo: 25 °C, CL = 0,1 µF, RL = 10 Ω.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Bản B / BL: tON | VIN 5 V: 115 µs; 3,6 V: 140 µs; 1,8 V: 250 µs; 1,2 V: 350 µs; 1 V: 510 µs (typ) | `source/tps22916-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bản B / BL: tRISE | 5 V: 70 µs; 3,6 V: 80 µs; 1,8 V: 130 µs; 1,2 V: 190 µs; 1 V: 240 µs | `source/tps22916-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bản B / BL: slew rate | 5 V: 57 mV/µs; 3,6 V: 36; 1,8 V: 12; 1,2 V: 5,1; 1 V: 3,3 | `source/tps22916-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bản B / BL: tOFF | 5 V: 5 µs; 3,6 V: 5 µs; 1,8 V: 10 µs; 1,2 V: 15 µs; 1 V: 25 µs | `source/tps22916-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bản B / BL: tFALL | CL = 0,1 µF, RL = 10 Ω: 2,3 µs; CL = 1 µF, RL hở: 315 µs | `source/tps22916-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bản C / CN / CL / CNL: tON | VIN 5 V: 1400 µs; 3,6 V: 1700 µs; 1,8 V: 3000 µs; 1,2 V: 5000 µs; 1 V: 6500 µs | `source/tps22916-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bản C…: tRISE | 5 V: 800 µs; 3,6 V: 900 µs; 1,8 V: 1400 µs; 1,2 V: 2300 µs; 1 V: 3000 µs | `source/tps22916-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bản C…: slew rate | 5 V: 5 mV/µs; 3,6 V: 3,2; 1,8 V: 1; 1,2 V: 0,4; 1 V: 0,3 | `source/tps22916-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bản C…: tOFF | 5 V: 5 µs; 3,6 V: 5 µs; 1,8 V: 10 µs; 1,2 V: 15 µs; 1 V: 25 µs | `source/tps22916-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bản C…: tFALL | CL = 0,1 µF, RL = 10 Ω: 2,3 µs; CL = 10 µF, RL hở: 3150 µs. Bản không có QOD (CN, CNL) có thể không xả hết | `source/tps22916-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Quick Output Discharge (QOD) và RCB

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| QOD | Khi tắt, nối điện trở xả từ VOUT xuống GND. RQOD typ 150 Ω. Không có ở bản CN, CNL. tFALL = −RDIS × CL × ln(V10% / V90%), RDIS = RQOD song song RL | `source/tps22916-datasheet.pdf` tr.5; tr.16; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Reverse Current Blocking (RCB) | Luôn bật khi công tắc đang bật: khi VOUT > VIN và dòng ngược vượt IRCB (typ −500 mA), tắt công tắc trong tRCB (10 µs). Thả khi VOUT dưới VIN + VRCB (typ 25 mV; điều kiện đo tRCB: VOUT > VIN + 200 mV). Dòng rò ngược vào VIN IIN,RCB: −300 nA (cột MIN; điều kiện 0 V ≤ VIN + VRCB ≤ VOUT ≤ 5,5 V) | `source/tps22916-datasheet.pdf` tr.5; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Gói, layout, nhiệt

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Gói | WCSP (DSBGA) 4 bump, mã YFP, 0,78 mm × 0,78 mm, bước 0,4 mm, cao 0,5 mm | `source/tps22916-datasheet.pdf` tr.1; tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt | RθJA 193 °C/W; RθJC(top) 2,3 °C/W; RθJB 36 °C/W; ψJT 12 °C/W; ψJB 36 °C/W (đã đối chiếu lại với hình bảng trong PDF, nhãn khớp). Giữ TJ ≤ 125 °C: PD(max) = (TJ(max) − TA) / RθJA | `source/tps22916-datasheet.pdf` tr.4; tr.20 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tụ vào | CIN 1 µF thường đủ để tránh sụt áp khi bật; thêm tụ bulk nếu nguồn đáp ứng chậm | `source/tps22916-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Layout | Đường VIN, VOUT, GND ngắn, rộng; tụ vào và ra sát IC; nối GND của tụ VOUT vào đất hệ thống tạo rào cản nhiễu đất | `source/tps22916-datasheet.pdf` tr.20 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Marking | Theo phụ lục đóng gói: B (BYFPR/BYFPT) `BA` hoặc `R`; BL `Q`; C `B7`; CN `B8`; CL `B9`; CNL `S`. Datasheet không vẽ vị trí marking, chỉ có hình Laser Marking View ở tr.3 | `source/tps22916-datasheet.pdf` tr.27; tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước thân, bump | D = E = 0,75–0,81 mm; cao tối đa 0,5 mm; bump cao 0,13–0,19 mm; bump Ø 0,21–0,25 mm; bước 0,4 mm; lưới 2 × 2. Bump A1 ở góc có dấu A1 trên bản vẽ | `source/tps22916-datasheet.pdf` tr.24 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern khuyến nghị | 4 pad tròn Ø 0,23 mm, bước 0,4 mm cả hai chiều; ưu tiên non-solder-mask-defined, mở mask lớn hơn pad tối đa 0,05 mm; dạng solder-mask-defined: mask mở Ø 0,23 mm, đồng lớn hơn mask tối thiểu 0,05 mm | `source/tps22916-datasheet.pdf` tr.25 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Stencil khuyến nghị | Lỗ vuông 0,25 mm, góc bo R0,05 mm, dày 0,1 mm; nên cắt laser vách hình thang | `source/tps22916-datasheet.pdf` tr.26 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| MSL, ball, hàn | MSL 1 (không giới hạn thời gian), nhiệt đỉnh reflow 260 °C; ball SnAgCu; hàn mỏ: tối đa 300 °C trong 10 s (mục Absolute Maximum) | `source/tps22916-datasheet.pdf` tr.27; tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Băng cuộn | Cuộn 180 mm, rộng 8,4 mm; túi A0 0,86 mm, B0 0,86 mm, K0 0,59 mm; P1 4,0 mm; W 8,0 mm; chân 1 ở góc phần tư Q1; SPQ 3000 (hậu tố R) hoặc 250 (hậu tố T) | `source/tps22916-datasheet.pdf` tr.22 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mạch ứng dụng | VIN → CIN 1 µF → GND, VOUT → tải RL, CL, ON từ GPIO. Ví dụ thiết kế: VIN 3,6 V, CL 47 µF, dòng inrush tối đa 300 mA; IRUSH = CL × SRON (47 µF × 3,2 mV/µs = 150 mA) nên chọn bản C. Datasheet không ghi tụ ra tối thiểu | `source/tps22916-datasheet.pdf` tr.18; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điều kiện đo tON, tFALL | 25 °C, CL = 0,1 µF, RL = 10 Ω, trừ khi ghi khác. Bản B giảm thời gian chờ khi tải điện dung nhỏ; bản C hạn chế dòng inrush khi tải điện dung lớn | `source/tps22916-datasheet.pdf` tr.6; tr.7; tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
