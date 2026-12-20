# Điện trở 0805

Điện trở màng dày (thick film chip resistor) gói 0805, sai số ±1 %, công suất 1/8 W. BB1 dùng bảy giá trị (0 Ω đến 100 kΩ), tất cả cùng một dòng UniOhm 0805W8F của Uniroyal (UNI-ROYAL). Cả bảy mã LCSC đều là `0805W8F....T5E`.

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
| 10 kΩ | C17414 | 0805W8F1002T5E | Kéo lên chân EN của ESP32; nhánh trên cầu chia dò VBUS | `docs/hardware/boards/bb1.md` #16; trang LCSC C17414 | Theo trang LCSC, chưa đo, 2026-12-21 |
| 15 kΩ | C17475 | 0805W8F1502T5E | Nhánh dưới cầu chia dò VBUS | `docs/hardware/boards/bb1.md` #35; trang LCSC C17475 | Theo trang LCSC, chưa đo, 2026-12-21 |
| 100 kΩ | C17407 | 0805W8F1003T5E (SMT) | Cổng AO3401 | `docs/hardware/boards/bb1.md` #17; trang LCSC C17407 | Theo trang LCSC, chưa đo, 2026-12-21 |

Datasheet gắn trên trang LCSC: C17477, C17513, C27834, C17475 gắn `resistor-0805-datasheet.pdf` (V.3). C17407 gắn `resistor-0805-spec-approval.pdf` (bản 2014). Trang C17604 và C17414 khi tải chỉ thấy file chứng nhận RoHS, không thấy link datasheet riêng; coi như cùng dòng với `resistor-0805-datasheet.pdf` (cùng tiền tố 0805W8F).

## Thông số chung của dòng 0805W8F

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Công suất định mức | 1/8 W ở 70 °C. Quy tắc đặt tên: `W8` = 1/8 W. Trên 70 °C phải giảm công suất theo đường derating (hình 1) | `source/resistor-0805-datasheet.pdf` tr.2 (quy tắc tên); tr.5 (derating); `source/resistor-0805-spec-approval.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sai số | ±1 % (ký tự `F` trong part number) | `source/resistor-0805-datasheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dải giá trị ±1 % | 0,1 Ω đến 33 MΩ (bản 2014) | `source/resistor-0805-spec-approval.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp làm việc tối đa | 150 V (DC hoặc RMS AC) | `source/resistor-0805-spec-approval.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp quá tải tối đa | 300 V. Quá tải = 2,5 × RCWV hoặc giá trị tối đa, lấy số nhỏ hơn | `source/resistor-0805-spec-approval.pdf` tr.5, tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp chịu đựng cách điện | 500 V | `source/resistor-0805-spec-approval.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp làm việc theo công suất | RCWV = √(P × R). Tính cho P = 1/8 W: 1 kΩ → 11,2 V; 2 kΩ → 15,8 V; 5,1 kΩ → 25,2 V; 10 kΩ → 35,4 V; 15 kΩ → 43,3 V; 100 kΩ → 111,8 V. Tất cả nhỏ hơn 150 V nên giới hạn 1/8 W quyết định | Công thức `source/resistor-0805-datasheet.pdf` tr.5; số tính từ công thức | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TCR | Trên 10 Ω đến 10 MΩ: ±100 ppm/°C (bản V.3). 1 Ω đến 10 Ω: ±200 ppm/°C. Dưới 1 Ω: ±800 ppm/°C. Bản 2014 ghi dải 10 Ω đến 100 Ω là ±200 ppm/°C; cả hai bản cùng ghi ±100 ppm/°C cho 1 kΩ, 10 kΩ, 100 kΩ | `source/resistor-0805-datasheet.pdf` tr.6; `source/resistor-0805-spec-approval.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ làm việc | −55 đến 155 °C | `source/resistor-0805-spec-approval.pdf` tr.5; `source/resistor-0805-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước | L 2,00 ±0,15 mm, W 1,25 mm (+0,15/−0,10), H 0,55 ±0,10 mm, A và B (đầu kim loại) 0,40 ±0,20 mm | `source/resistor-0805-spec-approval.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad hàn khuyến nghị | Có bảng kích thước pad ở mục 8. Bảng trong PDF bị lệch hàng khi trích chữ nên chưa ghi số; dùng footprint 0805 chuẩn của KiCad và đối chiếu lại bằng mắt với trang PDF | `source/resistor-0805-datasheet.pdf` tr.5, mục 8 | Chưa đối chiếu, cần đọc lại ảnh trang PDF |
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
