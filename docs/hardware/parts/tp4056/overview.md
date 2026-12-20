# TP4056

Bộ sạc tuyến tính (linear charger) pin Li-ion một cell, chạy CC/CV, nhận 5 V từ USB-C và sạc pin trên BB1. Gói ESOP-8 có đế tản nhiệt (EPAD).

Datasheet: `source/tp4056-datasheet.pdf` (NanJing Top Power ASIC, REV_2.4, bản LCSC C16581 `TP4056-42-ESOP8`). Số trang `tr.N` là số trang in trên PDF. Shop Việt Nam bán biến thể "ASC4056" như bản TP4056: chưa tìm được datasheet chính thức của ASC4056, nên mọi số trong file này chỉ đúng cho TP4056 của Top Power.

## Chân (ESOP-8)

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | TEMP | Đầu vào cảm biến nhiệt NTC của pin. Nối GND để tắt chức năng | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 2 | PROG | Đặt dòng sạc bằng điện trở xuống GND; đo dòng sạc qua điện áp chân này | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 3 | GND | Đất | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 4 | VCC | Nguồn vào | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 5 | BAT | Cực dương pin; cấp dòng sạc, giữ 4,2 V | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 6 | STDBY | Open-drain; kéo thấp khi sạc xong, ngoài ra high-impedance | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 7 | CHRG | Open-drain; kéo thấp khi đang sạc, ngoài ra high-impedance | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 8 | CE | Cao: chạy bình thường. Thấp: shutdown. Mức TTL hoặc CMOS | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Nguồn, điện áp, dòng

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VCC vận hành | Tối thiểu 4,0 V, typ 5 V, tối đa 8,0 V | `source/tp4056-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Tối đa tuyệt đối | VCC −0,3 đến 8 V. PROG −0,3 V đến VCC + 0,3 V. TEMP, CE −0,3 đến 10 V. BAT: datasheet in "−0,3 đến 0,7 V" (số in sai, nhiều khả năng là 7 V). Một dòng khác bị lỗi nhãn ("EMBED PBrush", −0,3 đến 10 V). Dòng BAT 1200 mA, dòng PROG 1200 µA, Tj 145 °C | `source/tp4056-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ | Môi trường −40 đến 85 °C; lưu trữ −65 đến 125 °C; hàn 260 °C trong 10 s | `source/tp4056-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp kết thúc sạc (float) | 4,2 V typ; 4,158–4,242 V (0–85 °C, IBAT = 40 mA); độ chính xác ±1 % | `source/tp4056-datasheet.pdf` tr.5 (`V_FLOAT`), tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng vào ICC | Đang sạc (RPROG = 1,1 kΩ): typ 150 µA, tối đa 500 µA. Standby (sạc xong): typ 55 µA, tối đa 100 µA. Shutdown (RPROG hở, VCC < VBAT hoặc VCC < VUV): typ 55 µA, tối đa 100 µA | `source/tp4056-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng rò từ pin (BAT) | Standby, VBAT = 4,2 V: typ −2,5 µA, tối đa −6 µA. Shutdown (RPROG hở): typ ±1 µA, tối đa ±2 µA. Sleep (VCC = 0 V): typ −1 µA, tối đa −2 µA. Văn bản mô tả: dưới 2 µA khi mất nguồn vào, dưới 3 µA ở một chỗ khác | `source/tp4056-datasheet.pdf` tr.5; tr.2; tr.9 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| UVLO | VCC tăng: typ 3,7 V (3,5–3,9 V); hysteresis typ 200 mV. Sau UVLO, sạc chỉ chạy khi VCC cao hơn VBAT khoảng 100 mV (VASD: 100 mV khi lên, 30 mV khi xuống) | `source/tp4056-datasheet.pdf` tr.5; tr.11 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện trở FET nguồn (RON) | typ 650 mΩ (VCC đến BAT) | `source/tp4056-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## RPROG và dòng sạc

Công thức: `IBAT = (VPROG / RPROG) × 1100`, với VPROG = 1 V ở chế độ CC (typ 1,0 V; 0,9–1,1 V). Ở chế độ recharge VPROG giữ 0,1 V.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Bảng RPROG → IBAT | 30 kΩ: 50 mA; 20 kΩ: 70 mA; 10 kΩ: 130 mA; 5 kΩ: 250 mA; 4 kΩ: 300 mA; 3 kΩ: 400 mA; 2 kΩ: 580 mA; 1,6 kΩ: 690 mA; 1,4 kΩ: 780 mA; 1,2 kΩ: 900 mA; 1,1 kΩ: 1000 mA | `source/tp4056-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RPROG = 2 kΩ | Bảng tr.9 ghi 580 mA. Công thức cho 1 V / 2 kΩ × 1100 = 550 mA. Hai số lệch 30 mA; datasheet không giải thích | `source/tp4056-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng BAT đo ở RPROG cố định | RPROG = 2,2 kΩ: 425 mA (min), 500 mA (typ), 575 mA (max). RPROG = 1,1 kΩ: 850, 1000, 1150 mA. Dung sai khoảng ±15 % | `source/tp4056-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng tối đa | Lập trình đến 1000 mA | `source/tp4056-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện dung ở chân PROG | Thêm điện dung làm giảm RPROG tối đa cho ổn định; đặt RPROG sát IC, giữ điện dung ký sinh nhỏ. Lọc dòng trung bình: thêm 10 kΩ nối tiếp trước tụ lọc | `source/tp4056-datasheet.pdf` tr.11, tr.12, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Chu trình sạc, CHRG, STDBY

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Trickle charge | Khi VBAT dưới 2,9 V (typ; 2,8–3,0 V, hysteresis 80 mV): dòng sạc bằng 1/10 dòng đặt (130 mA ở RPROG = 1,1 kΩ) | `source/tp4056-datasheet.pdf` tr.5; tr.10, hình 1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| CC rồi CV | VBAT trên 2,9 V: CC theo RPROG. Gần 4,2 V: dòng giảm dần (CV) | `source/tp4056-datasheet.pdf` tr.9, tr.10 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kết thúc sạc (C/10) | Khi dòng sạc xuống 1/10 dòng đặt: 70 mA typ (60–80 mA) ở RPROG = 2,2 kΩ; 130 mA typ (120–140 mA) ở 1,1 kΩ. Bộ lọc comparator 1,8 ms (0,8–4 ms). Tắt C/10 khi đang trickle hoặc thermal limiting | `source/tp4056-datasheet.pdf` tr.5; tr.9 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Recharge | VBAT tụt dưới 4,05 V (VFLOAT − 150 mV typ, 100–200 mV): bắt đầu chu trình mới, bộ lọc 1,8 ms | `source/tp4056-datasheet.pdf` tr.5; tr.9, tr.11 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Soft-start | Dòng sạc tăng từ 0 đến giá trị đặt trong 20 µs | `source/tp4056-datasheet.pdf` tr.5; tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| CHRG | Kéo thấp trong lúc sạc (kể cả recharge), ngoài ra high-impedance. VOL tối đa 0,6 V (typ 0,3 V) ở 5 mA | `source/tp4056-datasheet.pdf` tr.5; tr.7, tr.10, tr.11 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| STDBY | Kéo thấp khi sạc xong, ngoài ra high-impedance. VOL tối đa 0,6 V (typ 0,3 V) ở 5 mA | `source/tp4056-datasheet.pdf` tr.5; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Khi cả hai pin ở high-impedance | Hai trường hợp: UVLO (VCC chưa cao hơn VBAT 100 mV hoặc quá thấp); hoặc pin ngoài khoảng nhiệt độ cho phép khi dùng TEMP | `source/tp4056-datasheet.pdf` tr.10, tr.11 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Không có pin, TEMP nối GND | CHRG xuất PWM (báo lỗi); nối BAT với tụ 10 µF thì CHRG nhấp nháy chu kỳ 1–4 s | `source/tp4056-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| STDBY, CHRG khi không dùng | Datasheet khuyên nối GND. Datasheet không ghi mức pull-up cho hai chân open-drain | `source/tp4056-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| TEMP | Ngưỡng dưới 45 % VCC (min 43 %), ngưỡng trên 80 % VCC (max 82 %): ngoài khoảng này tạm dừng sạc. Nối TEMP GND để tắt | `source/tp4056-datasheet.pdf` tr.5; tr.7, tr.10 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Shutdown thủ công | Kéo CE xuống GND hoặc bỏ RPROG (PROG hở): dòng pin dưới 2 µA, dòng nguồn dưới 55 µA | `source/tp4056-datasheet.pdf` tr.11 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Nhiệt và đế tản nhiệt

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thermal regulation | Giảm dòng sạc khi nhiệt độ die tiến gần 145 °C (TLIM typ 145 °C; một đoạn khác in 140 °C, dòng về 0 ở 150 °C) | `source/tp4056-datasheet.pdf` tr.5; tr.8; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Công suất tản | `PD = (VCC − VBAT) × IBAT`, gần hết ở FET bên trong | `source/tp4056-datasheet.pdf` tr.12 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Công suất tản thực tế (tính từ trên) | VCC = 5 V, VBAT = 3,6 V, 550 mA: 0,77 W. Với θJA = 125 °C/W (giá trị ví dụ của datasheet, phụ thuộc PCB): Tj ≈ 25 + 96 = 121 °C. VBAT = 3,0 V, 550 mA: 1,10 W, Tj ≈ 25 + 138 = 163 °C, vượt 145 °C nên dòng sạc bị giảm | Tính từ `source/tp4056-datasheet.pdf` tr.12 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Đế kim loại (EPAD) | Phải hàn xuống đất của PCB để đạt dòng sạc tối đa; không tiếp xúc nhiệt thì nhiệt trở tăng. Đồng PCB là tản nhiệt: pad rộng, thêm via xuống lớp trong hoặc lớp dưới | `source/tp4056-datasheet.pdf` tr.12, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Tụ VCC | Tụ gốm đa lớp có thể sinh xung điện áp cao khi cắm vào nguồn đang sống; thêm điện trở 1,5 Ω nối tiếp với tụ gốm để giảm. Tụ VCC và BAT đặt sát IC | `source/tp4056-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước gói | Bản vẽ ESOP8 (mục "Package description") | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Marking | `TP4056` (cả ESOP8 lẫn EMSOP8) | `source/tp4056-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
