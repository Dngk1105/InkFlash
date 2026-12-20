# USB-C 16P

Đầu cắm USB-C (receptacle) SMD 16 chân, cấp 5 V và đường USB D+/D− cho BB1. LCSC C165948 là `TYPE-C-31-M-12` của HRO (Korean Hroparts Elec).

Datasheet: `source/usb-c-16p-datasheet.pdf` (bản vẽ cơ khí một trang của HRO, vẽ 2020-12-08; không có bảng điện). Số trang `tr.N` là số trang in trên PDF. Mọi kích thước đọc từ bản vẽ: đối chiếu trục (rộng, dài, cao) trên bản vẽ trước khi vẽ footprint.

## Chân

| Chân A | Tín hiệu | Chân B | Tín hiệu | Nguồn | Trạng thái |
|---|---|---|---|---|---|
| A1 | GND | B12 | GND | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-09 |
| A4 | VBUS | B9 | VBUS | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-09 |
| A5 | CC1 | B8 | SBU2 | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-09 |
| A6 | DP1 | B7 | DN2 | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-09 |
| A7 | DN1 | B6 | DP2 | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-09 |
| A8 | SBU1 | B5 | CC2 | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-09 |
| A9 | VBUS | B4 | VBUS | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-09 |
| A12 | GND | B1 | GND | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-09 |

Bảng chân của datasheet ghép hai chân A và B trên cùng một hàng như trên (không phải vị trí vật lý đối diện).

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Dòng định mức | 5 A | `source/usb-c-16p-datasheet.pdf` tr.1, ghi chú 4-1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp định mức | 20 V | `source/usb-c-16p-datasheet.pdf` tr.1, ghi chú 4-1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện trở cách điện | Tối thiểu 100 MΩ | `source/usb-c-16p-datasheet.pdf` tr.1, ghi chú 4-2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Chịu điện áp | AC 100 V trong 1 phút | `source/usb-c-16p-datasheet.pdf` tr.1, ghi chú 4-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ hoạt động | −30 đến +80 °C | `source/usb-c-16p-datasheet.pdf` tr.1, ghi chú 5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Lực cắm, rút, tuổi thọ | Cắm 0,5–2,0 kgf; rút 0,8–2,0 kgf; 10000 chu kỳ | `source/usb-c-16p-datasheet.pdf` tr.1, ghi chú 3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Reflow | Nhiệt độ đỉnh trên bo 260 °C, giữ 10 giây | `source/usb-c-16p-datasheet.pdf` tr.1, ghi chú 6 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Vật liệu | Thân nhựa chịu nhiệt UL94 V-0; chân đồng; tấm giữa inox; mạ Ni 50 µ" tối thiểu, Au ở vùng tiếp xúc; vỏ trước mạ Ni 30 µ" tối thiểu | `source/usb-c-16p-datasheet.pdf` tr.1, ghi chú 1, 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước thân | 8,94 mm (rộng, mặt trước), 7,35 mm (dài, mặt bên), 3,26 mm (mặt cắt); vỏ 8,34 mm (+0,06/−0,02) | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Chân tín hiệu | 16 chân, rộng 0,20 ±0,05 mm; vị trí chân A1 đến B12 ghi trên bản vẽ | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Footprint | Bản vẽ "Recommend P.C.B. layout (component side)", dung sai ±0,05 mm | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện trở CC, ESD | Datasheet không ghi | `source/usb-c-16p-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
