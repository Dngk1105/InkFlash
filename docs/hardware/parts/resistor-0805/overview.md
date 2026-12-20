# Điện trở 0805

Điện trở màng dày (thick film chip resistor) gói 0805, sai số ±1 %, công suất 1/8 W. BB1 dùng tám giá trị (0 Ω đến 1 MΩ). Bảy giá trị đầu cùng một dòng UniOhm 0805W8F của Uniroyal (UNI-ROYAL), mã LCSC đều là `0805W8F....T5E`; 1 MΩ chưa có mã LCSC.

Datasheet: `source/resistor-0805-datasheet.pdf` (Uniroyal, "Thick Film Chip Resistors Data Sheet", V.3, 2019-02-12) và `source/resistor-0805-spec-approval.pdf` (Uniroyal Kunshan, "Specification for Approval", JL-01-002, 2014-02-11; link của C17407 trên LCSC). Số trang `tr.N` là số trang in trên PDF; hai file đều có số trang in trùng thứ tự trang PDF. Một datasheet chung cho cả dòng 01005 đến 2512, nên số 0805 phải đọc đúng dòng "0805".

Hàng mua ở Việt Nam từ LKCL (linhkienchatluong.vn), chưa rõ hãng. Mọi số trong file này chỉ chắc cho bản LCSC của UNI-ROYAL; hàng LKCL là điện trở 0805 ±1 % cùng giá trị nhưng có thể là hãng khác (xem mục cuối).

## Giá trị trên BB1

Mã LCSC lấy từ `docs/hardware/boards/bb1.md` (mục #12–17, #35). Mã part number đọc theo quy tắc đặt tên ở datasheet: `0805` + `W8` (1/8 W) + `F` (±1 %) + 4 ký tự giá trị + `T5E` (băng cuộn 5000 con, không chì).

| Giá trị | Mã LCSC | Part number (trang LCSC) | Vai trò trên BB1 | Nguồn | Trạng thái |
|---|---|---|---|---|---|
| 0 Ω | C17477 | 0805W8F0000T5E | Điểm đo dòng | `docs/hardware/boards/bb1.md` #12; trang LCSC C17477 | Theo trang LCSC, chưa đo, 2026-12-21 |
| 1 kΩ | C17513 | 0805W8F1001T5E | LED báo sạc; nối tiếp dây data WS2812B | `docs/hardware/boards/bb1.md` #13; trang LCSC C17513 | Theo trang LCSC, chưa đo, 2026-12-21 |
| 2 kΩ | C17604 | 0805W8F2001T5E | PROG của TP4056 | `docs/hardware/boards/bb1.md` #14; trang LCSC C17604 | Theo trang LCSC, chưa đo, 2026-12-21 |
| 5,1 kΩ | C27834 | 0805W8F5101T5E | CC1, CC2 của USB-C, mỗi chân một con | `docs/hardware/boards/bb1.md` #15; trang LCSC C27834 | Theo trang LCSC, chưa đo, 2026-12-21 |
| 10 kΩ | C17414 | 0805W8F1002T5E | Kéo lên chân EN và GPIO0 của ESP32; kéo gate AO3401 power path xuống GND; nối tiếp GPIO14 (soft-start load switch) | `docs/hardware/boards/bb1.md` #16; trang LCSC C17414 | Theo trang LCSC, chưa đo, 2026-12-21 |
| 150 kΩ | chưa có | `0805W8F1503T5E` (suy từ quy tắc đặt tên, chưa có trang LCSC) | Nhánh dưới cầu chia dò VBUS | `docs/hardware/boards/bb1.md` #35 | Chưa có datasheet riêng, 2026-12-21 |
| 100 kΩ | C17407 | 0805W8F1003T5E (SMT) | Kéo gate AO3401 load switch lên 3V3; kéo EN của RT9080 xuống GND; nhánh trên cầu chia dò VBUS | `docs/hardware/boards/bb1.md` #17; trang LCSC C17407 | Theo trang LCSC, chưa đo, 2026-12-21 |
| 1 MΩ | chưa có | `0805W8F1004T5E` (suy từ quy tắc đặt tên, chưa có trang LCSC) | Cầu chia đo pin BAT/2 vào ADC1 (2 con), cộng 100 nF | `docs/hardware/boards/bb1.md` #36 | Chưa có mã LCSC, chưa có datasheet của hàng thực tế |

Datasheet gắn trên trang LCSC: C17477, C17513, C27834, C17475 gắn `resistor-0805-datasheet.pdf` (V.3). C17407 gắn `resistor-0805-spec-approval.pdf` (bản 2014). Trang C17604 và C17414 khi tải chỉ thấy file chứng nhận RoHS, không thấy link datasheet riêng; coi như cùng dòng với `resistor-0805-datasheet.pdf` (cùng tiền tố 0805W8F).

## Thông số chung của dòng 0805W8F

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Công suất định mức | 1/8 W ở 70 °C. Quy tắc đặt tên: `W8` = 1/8 W. Trên 70 °C phải giảm công suất theo đường derating (hình 1) | `source/resistor-0805-datasheet.pdf` tr.2 (quy tắc tên); tr.5 (derating); `source/resistor-0805-spec-approval.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sai số | ±1 % (ký tự `F` trong part number) | `source/resistor-0805-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dải giá trị ±1 % | V.3 (2019), dòng 0805 1/8 W: 0,1 Ω ≤ R < 10 MΩ (hoặc 0,5 %: 1 Ω–10 MΩ). Bản 2014: 0,1 Ω đến 33 MΩ. Hai bản lệch nhau ở cận trên; 1 MΩ nằm trong cả hai | `source/resistor-0805-datasheet.pdf` tr.4; `source/resistor-0805-spec-approval.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp làm việc tối đa | 150 V (DC hoặc RMS AC) | `source/resistor-0805-spec-approval.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp quá tải tối đa | 300 V. Quá tải = 2,5 × RCWV hoặc giá trị tối đa, lấy số nhỏ hơn | `source/resistor-0805-spec-approval.pdf` tr.5, tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp chịu đựng cách điện | 500 V | `source/resistor-0805-spec-approval.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp làm việc theo công suất | RCWV = √(P × R). Tính cho P = 1/8 W: 1 kΩ → 11,2 V; 2 kΩ → 15,8 V; 5,1 kΩ → 25,2 V; 10 kΩ → 35,4 V; 15 kΩ → 43,3 V; 100 kΩ → 111,8 V; 1 MΩ → 353,6 V nhưng bị chặn ở 150 V. Từ 1 kΩ đến 100 kΩ giới hạn 1/8 W quyết định; từ khoảng 180 kΩ trở lên giới hạn 150 V quyết định (√(0,125 × 180 kΩ) = 150 V) | Công thức `source/resistor-0805-datasheet.pdf` tr.5; số tính từ công thức | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TCR (V.3, mục 11) | Dòng 0805/1206/1210/2010/1812/2512: 0,01–0,015 Ω ±1500; 0,015–0,03 Ω ±1000; 0,03–1 Ω ±800; 1–10 Ω ±200; trên 10 Ω ±100 ppm/°C. Cả 1 kΩ, 2 kΩ, 5,1 kΩ, 10 kΩ, 15 kΩ, 100 kΩ, 1 MΩ nằm trong dải trên 10 Ω: ±100 ppm/°C. Bản 2014 chia khác: dưới 1 Ω ±800; 1–10 Ω ±400; 10–100 Ω ±200; 100 Ω–10 MΩ ±100 ppm/°C (cả hai bản đều ±100 ppm/°C cho mọi giá trị BB1 ở 1 kΩ trở lên) | `source/resistor-0805-datasheet.pdf` tr.6; `source/resistor-0805-spec-approval.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn | Soldering heat: thả vào bể thiếc 260 ±5 °C, 10 ±1 s, thay đổi R trong ±(1,0 % + 0,05 Ω). Solderability: bể thiếc sóng 245 ±3 °C, 2–3 s; reflow đỉnh 245–250 °C theo đồ thị. Datasheet không ghi hàn tay, không ghi MSL | `source/resistor-0805-datasheet.pdf` tr.6, tr.7; `source/resistor-0805-spec-approval.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Short-time overload | 2,5 × RCWV hoặc 300 V (số nhỏ hơn) trong 5 s: ΔR tối đa ±(1 % + 0,05 Ω) ở dòng V.3 (±(1 % + 0,1 Ω) ở bản 2014); 0 Ω: dùng dòng quá tải tối đa 5 A | `source/resistor-0805-datasheet.pdf` tr.6; `source/resistor-0805-spec-approval.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ ổn định | Load life 1000 giờ ở RCWV, 70 °C: ΔR tối đa ±(1 % + 0,05 Ω). Điện trở cách điện ≥ 1000 MΩ | `source/resistor-0805-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cấu trúc đầu cực | Đầu cực ba lớp: Ni/Cr (trong), Ni (rào), Sn (ngoài) | `source/resistor-0805-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ làm việc | −55 đến 155 °C | `source/resistor-0805-spec-approval.pdf` tr.5; `source/resistor-0805-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước | L 2,00 ±0,15 mm, W 1,25 mm (+0,15/−0,10), H 0,55 ±0,10 mm, A và B (đầu kim loại) 0,40 ±0,20 mm | `source/resistor-0805-spec-approval.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad hàn khuyến nghị | Mục 8, hình "welding plate": mỗi pad rộng B = 1,0 ±0,1 mm (theo trục thân), cao C = 1,3 ±0,1 mm; khe giữa hai pad A = 1,0 ±0,1 mm; tổng chiều dài D = 3,0 ±0,1 mm (D = 2B + A) | `source/resistor-0805-datasheet.pdf` tr.5, mục 8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Marking | Sai số ±1 % dùng 4 chữ số: ba số đầu là trị, số thứ tư là số mũ 10. Ví dụ 1 kΩ in `1001`, 10 kΩ in `1002`, 100 kΩ in `1003`. 0 Ω in `0` | `source/resistor-0805-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Điện trở 0 Ω (jumper)

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Điện trở | Dưới 50 mΩ | `source/resistor-0805-spec-approval.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng định mức | 2 A (liên tục) | `source/resistor-0805-spec-approval.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng quá tải tối đa | 5 A | `source/resistor-0805-spec-approval.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dùng làm điểm đo dòng | Sụt áp trên 0 Ω ở 0,5 A tối đa 25 mV (50 mΩ × 0,5 A). Đây là số tối đa trong datasheet, điện trở thật thường nhỏ hơn; dùng multimeter đo dòng bằng cách tháo con 0 Ω ra và nối ampe kế vào hai pad | Tính từ `source/resistor-0805-spec-approval.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Bản V.3 (2019) ghi cột dòng của 0805 bị lệch hàng khi trích chữ, nhưng nhìn cùng cột thì khớp với bản 2014 (2 A / 5 A). Dùng số của bản 2014.

## Hàng mua ở LKCL

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Hãng và datasheet | Trang LKCL ghi "điện trở dán 0805, sai số 1 %" theo từng giá trị, không ghi hãng. Chưa tìm được datasheet của hàng LKCL. Hàng mua ở VN có thể không phải UniOhm | `docs/hardware/boards/bb1.md` #12–17 (link LKCL) | Chưa xác minh, chưa có datasheet của hàng thực tế |
| Cách dùng số của file này | Số ở trên là thông số của UniOhm 0805W8F. Hàng LKCL cùng gói 0805 ±1 % thường cùng cỡ 1/8 W, nhưng điện áp tối đa, TCR và dòng jumper có thể khác. Khi nhận hàng, đo điện trở từng giá trị bằng multimeter, nhất là 5,1 kΩ cho CC1, CC2 và 15 kΩ/10 kΩ của cầu chia dò VBUS | Kiến thức chung, chưa đối chiếu datasheet | Chưa đo |
