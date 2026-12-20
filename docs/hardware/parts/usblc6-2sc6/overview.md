# USBLC6-2SC6

Diode bảo vệ ESD (ST) cho hai đường D+/D− và VBUS của cổng USB-C trên BB1. Gói SOT23-6L.

Datasheet: `source/usblc6-2sc6-datasheet.pdf` (ST DS4260, Rev 7, 2021-12; tài liệu chung cho USBLC6-2SC6 và USBLC6-2P6). LCSC C7519. Số trang `tr.N` là số trang in trên PDF.

## Chân (SOT23-6L, nhìn từ trên)

| Chân | Tên | Nối với | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | I/O1 | Đường dữ liệu 1 (cùng mạng với chân 6) | `source/usblc6-2sc6-datasheet.pdf` tr.1, sơ đồ chức năng | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 2 | GND | Đất | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 3 | I/O2 | Đường dữ liệu 2 (cùng mạng với chân 4) | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 4 | I/O2 | Đường dữ liệu 2 (cùng mạng với chân 3) | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 5 | VBUS | Rail được bảo vệ (VBUS) | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| 6 | I/O1 | Đường dữ liệu 1 (cùng mạng với chân 1) | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |

Mỗi đường dữ liệu có hai chân cùng tên (1 và 6, 3 và 4). Sơ đồ layout tối ưu ở `source/usblc6-2sc6-datasheet.pdf` tr.6, hình 6.

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Chức năng | Bảo vệ 2 đường dữ liệu và VBUS; tương thích USB 2.0 tới 480 Mb/s | `source/usblc6-2sc6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VBUS lớn nhất | Datasheet không ghi tối đa tuyệt đối riêng cho VBUS. Dòng rò được đo ở VRM = 5,25 V; điện áp đánh thủng VBR giữa VBUS và GND tối thiểu 6 V (IR = 1 mA) | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng rò IRM | Typ 10 nA, tối đa 150 nA (VRM = 5,25 V). Tăng theo nhiệt độ (hình 3, VBUS = 5 V) | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2; tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp kẹp VCL | Tối đa 12 V ở IPP = 1 A; tối đa 17 V ở IPP = 5 A (xung 8/20 µs, chân I/O bất kỳ với GND) | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp thuận VF | Tối đa 1,1 V ở IF = 10 mA | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện dung I/O với GND | Typ 2,5 pF, tối đa 3,5 pF (VR = 1,65 V); lệch giữa hai đường 0,015 pF typ | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2; tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện dung giữa hai I/O | Typ 1,2 pF, tối đa 1,7 pF (VR = 1,65 V); lệch 0,04 pF typ | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Chịu ESD | IEC 61000-4-2 mức 4: 15 kV air, 8 kV contact (tr.1); bảng 1 ghi VPP 15 kV air, 15 kV contact, 25 kV theo MIL STD883G Method 3015-7 | `source/usblc6-2sc6-datasheet.pdf` tr.1; tr.2, bảng 1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ | Tj vận hành −40 đến 150 °C; lưu trữ −55 đến 150 °C; hàn 260 °C trong 10 s | `source/usblc6-2sc6-datasheet.pdf` tr.2, bảng 1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Layout | Đặt sát connector. Đường từ data line đến chân I/O, từ VBUS đến chân VBUS, từ mặt phẳng GND đến chân GND phải ngắn nhất. Ví dụ datasheet: đường dài 10 mm (khoảng 6 nH) cộng điện cảm làm điện áp kẹp tăng từ 31,2 V lên 319,2 V với xung 8 kV contact | `source/usblc6-2sc6-datasheet.pdf` tr.4, tr.5, tr.6 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước SOT23-6L | D 2,8–3,05 mm; E 1,5–1,75 mm; H 2,6–3,0 mm; pitch (e) 0,95 mm; A tối đa 1,45 mm | `source/usblc6-2sc6-datasheet.pdf` tr.12, bảng 3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Footprint khuyến nghị | Hình 19 | `source/usblc6-2sc6-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Marking, khối lượng | `UL26`, 16,7 mg (có thể xoay 90° để phân biệt nơi lắp ráp) | `source/usblc6-2sc6-datasheet.pdf` tr.18 | Đọc từ datasheet, chưa đo, 2026-12-09 |
