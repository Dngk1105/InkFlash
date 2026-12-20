# LED 0805 (đỏ, xanh lá)

Hai LED SMD gói 0805 làm đèn báo sạc trên BB1: LED đỏ (#22, đang sạc) và LED xanh lá (#23, sạc đầy), mỗi con nối tiếp điện trở 1 kΩ (#13). Cả hai chân do TP4056 kéo thấp qua CHRG và STDBY (open-drain).

Datasheet: `source/led-0805-red-datasheet.pdf` (Nationstar NCD0805R1, bản LCSC C84256) và `source/led-0805-green-datasheet.pdf` (KENTO KT-0805G, bản LCSC C2297, rev A.0, 2018-12-06). Số trang `tr.N` là số trang in trên PDF.

Lưu ý nguồn gốc: `docs/hardware/boards/bb1.md` ghi hàng mua là "chính hãng XINGLIGHT" (linh kiện Việt Nam, LKCL), nhưng mã LCSC C84256 là Nationstar NCD0805R1 và C2297 là KENTO KT-0805G. Datasheet trong thư mục này là của hai mã LCSC. Chưa có datasheet của XINGLIGHT. Hàng thật có thể lệch số, đặc biệt VF của LED xanh lá; cần đo VF trên hàng thật (xem phần "Tính dòng trên BB1").

## LED đỏ (NCD0805R1, C84256)

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Gói | 0805, 2,0 × 1,2 mm, cao 0,6 mm (hình cạnh ghi 0,5 và 0,6; dung sai ±0,1 mm), điện cực mỗi đầu rộng 0,4 mm. Footprint khuyến nghị: khe giữa hai pad 0,9 mm, tổng chiều dài 2,5 mm, pad cao 1,2 mm (suy ra pad rộng 0,8 mm = (2,5 − 0,9) / 2) | `source/led-0805-red-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VF | Min 1,5 V, typ 2,0 V, max 2,6 V (IF = 20 mA). Dung sai mỗi bin VF ±0,1 V | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| IF tối đa | 25 mA (DC) | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| IFP | 50 mA (xung rộng ≤ 0,1 ms, duty ≤ 1/10) | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VR tối đa | 5 V. Dòng rò IR tối đa 10 µA (VR = 5 V) | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bước sóng | Peak λP typ 630 nm; dominant λd min 615, typ 620, max 630 nm; bề rộng phổ Δλ typ 15 nm (IF = 20 mA) | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cường độ sáng (luminous intensity) | Min 50, typ 115, max 230 mcd (IF = 20 mA). Dung sai mỗi bin ±15 % | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Góc nhìn | 2θ1/2 typ 130° | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Công suất tản | 65 mW | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ | Hoạt động −30 đến +85 °C; lưu trữ −40 đến +100 °C | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cực | Bản vẽ tr.2 chỉ có ký hiệu diode, hai chấm xanh trên đỉnh thân và không ghi chữ chỉ cực. Datasheet không nêu rõ chân nào là cathode. Đo bằng chế độ diode của đồng hồ trước khi hàn | `source/led-0805-red-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn, ESD, độ ẩm | Datasheet 2 trang không ghi nhiệt độ hàn, đường cong reflow, MSL hay ESD. Chỉ có băng cuộn 3000 con/cuộn, băng rộng 8 mm | `source/led-0805-red-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dung sai tham số | Cường độ sáng ±15 % mỗi bin; VF ±0,1 V mỗi bin; bước sóng ±1 nm; tọa độ màu ±0,01. Số liệu chỉ để tham khảo, nhãn trên hàng thật mới là chuẩn | `source/led-0805-red-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## LED xanh lá (KT-0805G, C2297)

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Gói | 0805, 2,0 × 1,25 × 0,85 mm. Footprint khuyến nghị: mỗi pad 1,4 mm (ngang) × 1,0 mm (dọc theo thân), khe giữa 0,9 mm, tổng chiều dài hai pad 2,9 mm; cửa sổ điện cực 1,10 mm. Dung sai ±0,10 mm | `source/led-0805-green-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VF | Min 2,6 V, max 3,1 V (IF = 5 mA). Datasheet không ghi giá trị typ | `source/led-0805-green-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| IF tối đa | 30 mA (DC) | `source/led-0805-green-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| IFP | 60 mA (duty 1/10, xung 0,1 ms) | `source/led-0805-green-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VR tối đa | 5 V. Dòng rò IR tối đa 5 µA (VR = 5 V) | `source/led-0805-green-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bước sóng | Dominant λd 513–528 nm; peak λp 516–525 nm; bề rộng phổ Δλ typ 15 nm (IF = 5 mA) | `source/led-0805-green-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cường độ sáng (luminous intensity) | Min 175, max 430 mcd (IF = 5 mA); datasheet chia bin (ví dụ P23 = 175–210 mcd) | `source/led-0805-green-datasheet.pdf` tr.3; tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Góc nhìn | 2θ1/2 typ 120° | `source/led-0805-green-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Công suất tản | 100 mW | `source/led-0805-green-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ | Hoạt động và lưu trữ −40 đến +85 °C. Hàn reflow 260 °C, 10 s; hàn tay 300 °C, 3 s | `source/led-0805-green-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ESD | Ô giá trị để trống trên datasheet | `source/led-0805-green-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cực | Bản vẽ tr.2: chân ① là "+" (anode), chân ② là cathode; dấu xanh ở góc trên trái thân (phía chân ②). Đối chiếu lại bằng chế độ diode của đồng hồ trước khi hàn | `source/led-0805-green-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dung sai và bin VF | Tolerance VF ±0,05 V; bin VF (IF = 5 mA): VM 2,6–2,7 V; VN 2,7–2,8 V; VO 2,8–2,9 V; VP 2,9–3,0 V; VQ 3,0–3,1 V | `source/led-0805-green-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bin cường độ sáng | P23 175–210; P24 210–250; P25 250–300; P26 300–360; P27 360–430 mcd (IF = 5 mA), dung sai ±10 % | `source/led-0805-green-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bin bước sóng | G2 513–516; G3 516–519; G4 519–522; G5 522–525; G6 525–528 nm, dung sai ±1 nm | `source/led-0805-green-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đường cong reflow (không chì) | Tăng 1–5 °C/s; preheat 180–200 °C tối đa 120 s; trên 220 °C tối đa 60 s; đỉnh tối đa 260 °C, tối đa 10 s; làm nguội 1–5 °C/s. Reflow tối đa hai lần | `source/led-0805-green-datasheet.pdf` tr.2, tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn tay | Chỉ nên dùng để sửa: tối đa 300 °C, 3 s, mỏ hàn tối đa 25 W, hàn một lần. Không chạm thấu kính khi nóng | `source/led-0805-green-datasheet.pdf` tr.3, tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ ẩm, lưu trữ | Chưa mở túi: 30 °C trở xuống, RH 60 % trở xuống, dùng trong 1 năm. Sau khi mở túi: 30 °C / 60 % RH, dùng trong 7 ngày; hàng ẩm sấy 60 ±5 °C trong 24 giờ (cuộn) hoặc 105 ±5 °C trong 1 giờ (rời) | `source/led-0805-green-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vệ sinh, an toàn mạch | Không rửa siêu âm; cồn isopropyl dưới 1 phút. Luôn có điện trở hạn dòng; điện áp ngược đặt lên LED không quá 5 V; tránh xung khi bật tắt | `source/led-0805-green-datasheet.pdf` tr.8, tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Chọn footprint trên BB1

LED đỏ và xanh lá có land pattern khác nhau (đỏ: pad 0,8 × 1,2 mm, tổng 2,5 mm; xanh lá: pad 1,0 × 1,4 mm, tổng 2,9 mm). Một footprint 0805 duy nhất theo số của LED xanh lá (pad 1,0 × 1,4, khe 0,9) vẫn chạm đủ điện cực của LED đỏ (điện cực 0,4 mm, thân 2,0 mm), vì khe 0,9 mm nhỏ hơn khoảng 1,2 mm giữa hai điện cực; điều này là suy luận từ bản vẽ, chưa kiểm hàn thử.

## Tính dòng trên BB1

BB1 dùng điện trở 1 kΩ (`docs/hardware/boards/bb1.md` #13) nối tiếp mỗi LED. CHRG và STDBY của TP4056 là open-drain kéo thấp (`docs/hardware/parts/tp4056/overview.md`). Dòng = (VCC − VF − VOL) / R, bỏ VOL (CHRG thấp, tối đa 0,6 V, thường 0,3 V ở 5 mA) cho gọn nên số dưới đây hơi cao hơn thực tế vài chục µA.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| LED đỏ, VCC = 5 V, R = 1 kΩ | (5 − 2,0) / 1 kΩ ≈ 3,0 mA; khoảng 2,4 mA (VF 2,6 V) đến 3,5 mA (VF 1,5 V) | Tính từ `source/led-0805-red-datasheet.pdf` tr.1 | Tính từ datasheet, chưa đo, 2026-12-21 |
| LED đỏ, VCC = 3,3 V, R = 1 kΩ | (3,3 − 2,0) / 1 kΩ ≈ 1,3 mA; khoảng 0,7 mA đến 1,8 mA | Tính từ `source/led-0805-red-datasheet.pdf` tr.1 | Tính từ datasheet, chưa đo, 2026-12-21 |
| LED xanh lá, VCC = 5 V, R = 1 kΩ | (5 − 2,85) / 1 kΩ ≈ 2,15 mA (VF giữa 2,6 và 3,1 V); khoảng 1,9 đến 2,4 mA | Tính từ `source/led-0805-green-datasheet.pdf` tr.3 | Tính từ datasheet, chưa đo, 2026-12-21 |
| LED xanh lá, VCC = 3,3 V, R = 1 kΩ | (3,3 − 2,85) / 1 kΩ ≈ 0,45 mA; khoảng 0,2 đến 0,7 mA. Rất mờ, và có thể không sáng nếu VF của hàng thật gần 3,1 V; nên kéo lên 5 V | Tính từ `source/led-0805-green-datasheet.pdf` tr.3 | Tính từ datasheet, chưa đo, 2026-12-21 |
| Dòng so với giới hạn | Mọi trường hợp trên đều nhỏ hơn nhiều IF tối đa (25 mA đỏ, 30 mA xanh). Datasheet đo độ sáng ở 20 mA (đỏ) và 5 mA (xanh); ở 1–3 mA độ sáng thấp hơn con số datasheet, chưa có đường cong để tính | Tính từ `source/led-0805-red-datasheet.pdf` tr.1; `source/led-0805-green-datasheet.pdf` tr.3 | Tính từ datasheet, chưa đo, 2026-12-21 |
