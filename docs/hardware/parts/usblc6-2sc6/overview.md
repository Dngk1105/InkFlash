# USBLC6-2SC6

Diode bảo vệ ESD (ST) cho hai đường D+/D− và VBUS của cổng USB-C trên BB1. Gói SOT23-6L.

Datasheet: `source/usblc6-2sc6-datasheet.pdf` (ST DS4260, Rev 7, 2021-12; tài liệu chung cho USBLC6-2SC6 và USBLC6-2P6). LCSC C7519. Số trang `tr.N` là số trang in trên PDF ("page N/20"; trang 1 là trang bìa không in số).

## Chân (SOT23-6L, nhìn từ trên)

Chân 1 ở góc trên trái, đánh số ngược chiều kim đồng hồ: 1, 2, 3 đi xuống cột trái; 4, 5, 6 đi lên cột phải (6 đối diện 1, 5 đối diện 2, 4 đối diện 3).

| Chân | Tên | Nối với | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | I/O1 | Đường dữ liệu 1 (cùng mạng với chân 6) | `source/usblc6-2sc6-datasheet.pdf` tr.1, sơ đồ chức năng | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 2 | GND | Đất | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 3 | I/O2 | Đường dữ liệu 2 (cùng mạng với chân 4) | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 4 | I/O2 | Đường dữ liệu 2 (cùng mạng với chân 3) | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 5 | VBUS | Rail được bảo vệ (VBUS) | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 6 | I/O1 | Đường dữ liệu 1 (cùng mạng với chân 1) | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |

Mỗi đường dữ liệu có hai chân cùng tên (1 và 6, 3 và 4): đường dữ liệu đi vào chân 1 (hoặc 3) và đi ra chân 6 (hoặc 4), hai chân là hai pad của cùng một mạng. Chân 2 là chân GND duy nhất, chân 5 là VBUS duy nhất. Datasheet không ghi cách nối khi một đường I/O không dùng và không có chân NC. Sơ đồ layout tối ưu ở `source/usblc6-2sc6-datasheet.pdf` tr.6, hình 6; hình 17 tr.11 vẽ đường D+ vào chân 1, ra chân 6; D− vào chân 3, ra chân 4; VBUS chân 5 có tụ CBUS 100 nF xuống GND.

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Chức năng | Bảo vệ 2 đường dữ liệu và VBUS; tương thích USB 2.0 tới 480 Mb/s | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VBUS lớn nhất | Datasheet không ghi tối đa tuyệt đối riêng cho VBUS. Dòng rò được đo ở VRM = 5,25 V; điện áp đánh thủng VBR giữa VBUS và GND tối thiểu 6 V (IR = 1 mA) | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng rò IRM | Typ 10 nA, tối đa 150 nA (VRM = 5,25 V). Tăng theo nhiệt độ (hình 3, VBUS = 5 V) | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2; tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp kẹp VCL | Tối đa 12 V ở IPP = 1 A; tối đa 17 V ở IPP = 5 A (xung 8/20 µs, chân I/O bất kỳ với GND) | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp thuận VF | Tối đa 1,1 V ở IF = 10 mA | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện dung I/O với GND | Typ 2,5 pF, tối đa 3,5 pF (VR = 1,65 V); lệch giữa hai đường ΔC typ 0,015 pF; đồ thị điện dung theo điện áp tr.3, hình 1 | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2; tr.1; tr.3, hình 1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện dung giữa hai I/O | Typ 1,2 pF, tối đa 1,7 pF (VR = 1,65 V); lệch 0,04 pF typ | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Chịu ESD | IEC 61000-4-2 mức 4: 15 kV air, 8 kV contact (tr.1); bảng 1 ghi VPP 15 kV air, 15 kV contact, 25 kV theo MIL STD883G Method 3015-7 | `source/usblc6-2sc6-datasheet.pdf` tr.1; tr.2, bảng 1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ | Tj vận hành −40 đến 150 °C; lưu trữ −55 đến 150 °C; hàn: nhiệt độ chân tối đa 260 °C trong 10 s, đo cách thân 5 mm | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Layout | Đặt sát connector. Đường từ data line đến chân I/O, từ VBUS đến chân VBUS, từ mặt phẳng GND đến chân GND phải ngắn nhất. Ví dụ datasheet: đường dài 10 mm (khoảng 6 nH) cộng điện cảm làm điện áp kẹp tăng từ 31,2 V lên 319,2 V với xung 8 kV contact | `source/usblc6-2sc6-datasheet.pdf` tr.4, tr.5, tr.6 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước SOT23-6L | D 2,8–3,05 mm; E 1,5–1,75 mm; H 2,6–3,0 mm; pitch (e) 0,95 mm; A tối đa 1,45 mm | `source/usblc6-2sc6-datasheet.pdf` tr.12, bảng 3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Footprint khuyến nghị | Hình 19 | `source/usblc6-2sc6-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Marking, khối lượng | `UL26`, 16,7 mg (có thể xoay 90° để phân biệt nơi lắp ráp) | `source/usblc6-2sc6-datasheet.pdf` tr.18 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Tụ VBUS | Hình 17 (PCB layout considerations) vẽ tụ CBUS = 100 nF nối VBUS (chân 5) xuống GND; hình 14 vẽ tụ 100 nF ở chân VBUS khi dùng cho Ethernet. Datasheet không viết tụ này thành yêu cầu bắt buộc | `source/usblc6-2sc6-datasheet.pdf` tr.11, hình 17; tr.10, hình 14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mạch ứng dụng USB 2.0 | Hình 13: D+, D−, VBUS của đầu cắm USB đi qua chân I/O và VBUS của USBLC6-2SC6, chân GND nối GND; USBLC6-2SC6 đặt giữa connector và transceiver | `source/usblc6-2sc6-datasheet.pdf` tr.9, hình 13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Layout tối ưu | Đường tín hiệu đi xuyên qua pad I/O (vào chân 1, ra chân 6) thay vì rẽ nhánh vào chân; đường GND ngắn, thẳng xuống mặt phẳng GND; hình 6 so sánh hai cách | `source/usblc6-2sc6-datasheet.pdf` tr.6, hình 6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp thuận, kẹp (công thức) | VCL+ = VTRANSIL + VF với xung dương; VCL− = −VF với xung âm; ví dụ datasheet Rd ≈ 0,5 Ω, VT = 1,1 V, VBR = 6,1 V, VBUS = 5 V, xung 8 kV contact: VCL+ ≈ 31,2 V, VCL− ≈ −13 V (chưa tính điện cảm đường dẫn) | `source/usblc6-2sc6-datasheet.pdf` tr.4, mục 2.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đáp ứng tần số, nhiễu chéo | Dùng được cho USB 2.0 480 Mb/s; nhiễu chéo giữa hai đường dưới −55 dB đến 240 MHz | `source/usblc6-2sc6-datasheet.pdf` tr.8; tr.3, hình 4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thông số PSpice | Diode Dlow, Dhigh, Dzener (BV 50/50/7,3 V; CJ0 0,9/2,0/40 pF); LI/O 750 pH, LGND 550 pH, RI/O 110 mΩ, RGND 60 mΩ | `source/usblc6-2sc6-datasheet.pdf` tr.11, hình 16 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern SOT23-6L | Sáu pad, mỗi pad 0,60 mm (rộng) × 1,20 mm (dài), pitch 0,95 mm; hai hàng cách nhau: tâm hàng trên đến tâm hàng dưới 2,30 mm, khe giữa hai hàng 1,10 mm, tổng chiều dài ngoài 3,50 mm | `source/usblc6-2sc6-datasheet.pdf` tr.13, hình 19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước SOT23-6L bổ sung | A 0,9–1,45 mm; A1 0–0,15 mm; A2 0,9–1,3 mm; b 0,30–0,5 mm; c 0,09–0,2 mm; L 0,3–0,6 mm; góc θ 0–10° | `source/usblc6-2sc6-datasheet.pdf` tr.12, bảng 3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đóng gói | Tape and reel 3000 chiếc/cuộn, băng rộng 8 mm | `source/usblc6-2sc6-datasheet.pdf` tr.17, bảng 5; tr.18, bảng 6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Reflow | Datasheet chỉ ghi nhiệt độ chân hàn tối đa 260 °C trong 10 s; không ghi profile reflow | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
