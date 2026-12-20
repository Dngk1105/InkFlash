# TP4056

Bộ sạc tuyến tính (linear charger) pin Li-ion một cell, chạy CC/CV, nhận 5 V từ USB-C và sạc pin trên BB1. Gói ESOP-8 có đế tản nhiệt (EPAD).

Chân 1 nằm ở góc có chấm tròn trên thân; đánh số ngược chiều kim đồng hồ nhìn từ trên: chân 1–4 bên trái từ trên xuống (TEMP, PROG, GND, VCC), chân 5–8 bên phải từ dưới lên (BAT, STDBY, CHRG, CE) (`source/tp4056-datasheet.pdf` tr.4).

Datasheet: `source/tp4056-datasheet.pdf` (NanJing Top Power ASIC, REV_2.4, bản LCSC C16581 `TP4056-42-ESOP8`). Số trang `tr.N` là số trang in trên PDF. Shop Việt Nam bán biến thể "ASC4056" như bản TP4056: chưa tìm được datasheet chính thức của ASC4056, nên mọi số trong file này chỉ đúng cho TP4056 của Top Power.

## Chân (ESOP-8)

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | TEMP | Đầu vào cảm biến nhiệt NTC của pin. Không dùng NTC: nối GND để tắt chức năng | `source/tp4056-datasheet.pdf` tr.4, tr.7, tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 2 | PROG | Đặt dòng sạc bằng điện trở RPROG xuống GND; đo dòng sạc qua điện áp chân này (1 V ở CC, 0,1 V ở recharge). Hở chân PROG = shutdown (tr.11); có dòng kéo lên 2,0 µA typ (tr.5) | `source/tp4056-datasheet.pdf` tr.4, tr.7, tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 3 | GND | Đất | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 4 | VCC | Nguồn vào. Mạch mẫu đặt tụ 10 µF xuống GND sát chân (tr.3); VCC chênh VBAT trong 30 mV thì IC vào shutdown (tr.7) | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 5 | BAT | Cực dương pin; cấp dòng sạc, giữ 4,2 V. Mạch mẫu đặt tụ 10 µF xuống GND sát chân (tr.3) | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 6 | STDBY | Open-drain; kéo thấp khi sạc xong, ngoài ra high-impedance. Không dùng: nối GND (tr.10) | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 7 | CHRG | Open-drain; kéo thấp khi đang sạc, ngoài ra high-impedance. Không dùng: nối GND (tr.10) | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 8 | CE | Cao: chạy bình thường. Thấp: shutdown. Mức TTL hoặc CMOS. Mạch mẫu nối thẳng VCC (tr.3). Datasheet không ghi ngưỡng VIH/VIL của CE và không ghi pull-up/pull-down nội: không để hở | `source/tp4056-datasheet.pdf` tr.4, tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 9 (EPAD) | EPAD | Đế kim loại mặt dưới gói. Datasheet không gán tên chân hay nối nội bộ cho EPAD; yêu cầu hàn xuống đất (GND) của PCB để đạt dòng sạc tối đa (tr.13). Nối GND, đặt via nhiệt xuống mặt đồng GND | `source/tp4056-datasheet.pdf` tr.12, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Nguồn, điện áp, dòng

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VCC vận hành | Tối thiểu 4,0 V, typ 5 V, tối đa 8,0 V | `source/tp4056-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Tối đa tuyệt đối | VCC −0,3 đến 8 V. PROG −0,3 V đến VCC + 0,3 V. TEMP, CE −0,3 đến 10 V. BAT: datasheet in "−0,3 đến 0,7 V" (số in sai, nhiều khả năng là 7 V). Một dòng khác bị lỗi nhãn ("EMBED PBrush", −0,3 đến 10 V): nhiều khả năng là CHRG/STDBY (tên có gạch trên bị hỏng khi xuất PDF), suy luận chứ datasheet không xác nhận. Dòng BAT 1200 mA, dòng PROG 1200 µA, Tj 145 °C | `source/tp4056-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ | Môi trường −40 đến 85 °C; lưu trữ −65 đến 125 °C; hàn 260 °C trong 10 s | `source/tp4056-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp kết thúc sạc (float) | 4,2 V typ; 4,158–4,242 V (0–85 °C, IBAT = 40 mA); độ chính xác ±1 % | `source/tp4056-datasheet.pdf` tr.5 (`V_FLOAT`), tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng vào ICC | Đang sạc (RPROG = 1,1 kΩ): typ 150 µA, tối đa 500 µA. Standby (sạc xong): typ 55 µA, tối đa 100 µA. Shutdown (RPROG hở, VCC < VBAT hoặc VCC < VUV): typ 55 µA, tối đa 100 µA | `source/tp4056-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng rò từ pin (BAT) | Standby, VBAT = 4,2 V: typ −2,5 µA, tối đa −6 µA. Shutdown (RPROG hở): typ ±1 µA, tối đa ±2 µA. Sleep (VCC = 0 V): typ −1 µA, tối đa −2 µA. Văn bản mô tả: dưới 2 µA khi mất nguồn vào, dưới 3 µA ở một chỗ khác | `source/tp4056-datasheet.pdf` tr.5; tr.2; tr.9 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| UVLO | VCC tăng: typ 3,7 V (3,5–3,9 V); hysteresis typ 200 mV. Sau UVLO, sạc chỉ chạy khi VCC cao hơn VBAT khoảng 100 mV (VASD: 100 mV khi lên, 30 mV khi xuống) | `source/tp4056-datasheet.pdf` tr.5; tr.11 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện trở FET nguồn (RON) | typ 650 mΩ (VCC đến BAT) | `source/tp4056-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng kéo lên ở PROG (IPROG) | typ 2,0 µA | `source/tp4056-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ESD, ngưỡng CE | Datasheet không ghi ESD HBM, không ghi VIH/VIL của CE, không ghi dòng chìm tối đa của CHRG/STDBY (chỉ có VOL ở 5 mA) | `source/tp4056-datasheet.pdf` tr.2, tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## RPROG và dòng sạc

Công thức: `IBAT = (VPROG / RPROG) × 1100`, với VPROG = 1 V ở chế độ CC (typ 1,0 V; 0,9–1,1 V). Ở chế độ recharge VPROG giữ 0,1 V.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Bảng RPROG → IBAT | 30 kΩ: 50 mA; 20 kΩ: 70 mA; 10 kΩ: 130 mA; 5 kΩ: 250 mA; 4 kΩ: 300 mA; 3 kΩ: 400 mA; 2 kΩ: 580 mA; 1,6 kΩ: 690 mA; 1,4 kΩ: 780 mA; 1,2 kΩ: 900 mA; 1,1 kΩ: 1000 mA | `source/tp4056-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RPROG = 2 kΩ | Bảng tr.9 ghi 580 mA. Công thức cho 1 V / 2 kΩ × 1100 = 550 mA. Hai số lệch 30 mA; datasheet không giải thích | `source/tp4056-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| RPROG = 2 kΩ, dải dung sai | VPROG 0,9–1,1 V (RPROG = 1,2 kΩ, CC) cho IBAT = VPROG / 2 kΩ × 1100 = 495–605 mA (công thức), tâm 550 mA; bảng tr.9 ghi 580 mA nằm trong dải này. Dòng 0,46–0,50 C trên pin 1200 mAh | Tính từ `source/tp4056-datasheet.pdf` tr.5, tr.7, tr.9 | Tính từ datasheet, chưa đo, 2026-12-21 |
| Dòng BAT đo ở RPROG cố định | RPROG = 2,2 kΩ: 425 mA (min), 500 mA (typ), 575 mA (max). RPROG = 1,1 kΩ: 850, 1000, 1150 mA. Dung sai khoảng ±15 % | `source/tp4056-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng tối đa | Lập trình đến 1000 mA | `source/tp4056-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện dung ở chân PROG | Thêm điện dung làm giảm RPROG tối đa cho ổn định; đặt RPROG sát IC, giữ điện dung ký sinh nhỏ. Lọc dòng trung bình: thêm 10 kΩ nối tiếp trước tụ lọc | `source/tp4056-datasheet.pdf` tr.11, tr.12, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Chu trình sạc, CHRG, STDBY

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Trickle charge | Khi VBAT dưới 2,9 V (typ; 2,8–3,0 V, hysteresis typ 80 mV, 60–100 mV): dòng sạc bằng 1/10 dòng đặt (ITRIKL 120/130/140 mA min/typ/max ở RPROG = 1,1 kΩ) | `source/tp4056-datasheet.pdf` tr.5; tr.10, hình 1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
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
| Kích thước gói | Xem mục "Gói ESOP-8 và footprint" bên dưới | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Marking | `TP4056` (cả ESOP8 lẫn EMSOP8) | `source/tp4056-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Mạch ứng dụng khuyến nghị

Mạch mẫu số 1 (có LED trạng thái, có NTC) và số 5 (LED đỏ/xanh) ở `source/tp4056-datasheet.pdf` tr.3. Các linh kiện ngoài:

| Linh kiện | Giá trị và cách nối | Nguồn | Trạng thái |
|---|---|---|---|
| Tụ VCC | 10 µF xuống GND, sát chân 4. Tụ gốm cắm vào nguồn đang sống có thể sinh xung điện áp cao: datasheet thêm 1,5 Ω nối tiếp với tụ gốm | `source/tp4056-datasheet.pdf` tr.3, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tụ BAT | 10 µF xuống GND, sát chân 5. Có tụ này mà không có pin thì CHRG nhấp nháy chu kỳ 1–4 s (TEMP nối GND) | `source/tp4056-datasheet.pdf` tr.3, tr.10, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| RPROG | Từ PROG xuống GND, đặt sát chân 2, ký sinh nhỏ. 2 kΩ cho khoảng 550–580 mA | `source/tp4056-datasheet.pdf` tr.9, tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| LED trạng thái | Mạch mẫu: LED đỏ ở CHRG, LED xanh ở STDBY; mỗi LED có điện trở 1 kΩ nối tiếp, anode phía VCC (5 V), cathode vào chân open-drain | `source/tp4056-datasheet.pdf` tr.3, tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng LED (tính) | (5 V − VF − VOL) / 1 kΩ cỡ 2–3 mA, nhỏ hơn 5 mA là dòng datasheet dùng để đo VOL (0,3 V typ, 0,6 V max) | Tính từ `source/tp4056-datasheet.pdf` tr.5 | Tính từ datasheet, chưa đo, 2026-12-21 |
| CE | Nối VCC | `source/tp4056-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TEMP | Nối GND (bỏ NTC); hoặc cầu chia R1/R2 với NTC, ngưỡng 45 % và 80 % VCC (công thức R1, R2 ở tr.10–11) | `source/tp4056-datasheet.pdf` tr.3, tr.10, tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện trở giảm nhiệt (tuỳ chọn) | 0,4 Ω nối tiếp VCC để chia bớt công suất tản (mạch mẫu 1 và 5) | `source/tp4056-datasheet.pdf` tr.3, tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đặt linh kiện | Tụ VCC, tụ BAT, RPROG đặt sát IC; EPAD hàn GND; đồng GND rộng, via xuống lớp dưới | `source/tp4056-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Gói ESOP-8 và footprint

Bản vẽ `source/tp4056-datasheet.pdf` tr.14 (ESOP8). Chữ cái theo bản vẽ; ý nghĩa của từng chữ suy từ hình.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thân, chiều dài (A) | 4,80–5,00 mm | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thân, chiều rộng (B) | 3,80–4,00 mm | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khoảng ngoài hai hàng chân (B1) | 5,80–6,20 mm | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bước chân (A2) | 1,27 mm typ | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bề rộng chân (A1) | 0,356–0,456 mm | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chiều cao tổng (C) | 1,30–1,60 mm | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khoảng cách đáy thân đến mặt PCB (C3) | 0,00–0,09 mm | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dày chân (C4) | 0,203–0,233 mm | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chiều dài phần chân tiếp xúc PCB (D1) | 0,40–0,80 mm | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| EPAD | Hình chữ nhật nét đứt dưới thân, ghi "5.502 × 2.415" (mm). Số 5,502 lớn hơn thân (A = 4,80–5,00 mm) nên in sai; theo tỉ lệ hình, EPAD cỡ 3,3 × 2,4 mm. Cần đo EPAD trên linh kiện thật hoặc hỏi shop trước khi vẽ pad | `source/tp4056-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern khuyến nghị | Datasheet không ghi. Dùng footprint ESOP-8 EP chuẩn (bước 1,27 mm) của KiCad và đối chiếu bản vẽ thân ở trên | Datasheet không ghi | Chưa đối chiếu |
| Hàn | Nhiệt độ chân 260 °C, 10 s. Datasheet không có đường cong reflow, không ghi MSL | `source/tp4056-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
