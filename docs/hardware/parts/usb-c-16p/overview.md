# USB-C 16P

Đầu cắm USB-C (receptacle) SMD 16 chân, cấp 5 V và đường USB D+/D− cho BB1. LCSC C165948 là `TYPE-C-31-M-12` của HRO (Korean Hroparts Elec).

Datasheet: `source/usb-c-16p-datasheet.pdf` (bản vẽ cơ khí một trang của HRO, vẽ 2020-12-08; không có bảng điện). Số trang `tr.N` là số trang in trên PDF. Mọi kích thước đọc từ bản vẽ, đơn vị mm, dung sai chung ghi trên bản vẽ: 0–5 mm ±0,10; 5–10 mm ±0,15; 10–30 mm ±0,20; góc ±2°. Đối chiếu trục (rộng, dài, cao) trên bản vẽ trước khi vẽ footprint.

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

### Bảng đủ 16 chân và cách nối

Connector có đúng 16 chân tín hiệu (A1, A4–A9, A12, B1, B4–B9, B12); không có chân A2, A3, A10, A11, B2, B3, B10, B11 (đây là các chân SuperSpeed của USB-C đầy đủ, bản 16P bỏ đi). Datasheet không có cột "cách nối khi không dùng"; cột đó dưới đây là kiến thức chung.

| Chân | Tín hiệu | Chức năng | Cách nối trên bo USB 2.0 | Nguồn | Trạng thái |
|---|---|---|---|---|---|
| A1, B12, A12, B1 | GND | Đất, bốn chân | Nối GND | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-21 |
| A4, B9, A9, B4 | VBUS | Nguồn 5 V, bốn chân | Nối chung một mạng VBUS | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-21 |
| A5 | CC1 | Cấu hình kênh | Mỗi chân CC cần một điện trở Rd 5,1 kΩ xuống GND để nguồn USB-C cấp 5 V; datasheet không ghi | Kiến thức chung (chuẩn USB-C), chưa đối chiếu datasheet | Kiến thức chung, chưa đối chiếu datasheet |
| B5 | CC2 | Cấu hình kênh | Như CC1 (Rd riêng cho từng chân) | Kiến thức chung (chuẩn USB-C), chưa đối chiếu datasheet | Kiến thức chung, chưa đối chiếu datasheet |
| A6 | DP1 | D+ | Nối chung với B6 (DP2) | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-21 |
| B6 | DP2 | D+ | Nối chung với A6 (DP1) | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-21 |
| A7 | DN1 | D− | Nối chung với B7 (DN2) | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-21 |
| B7 | DN2 | D− | Nối chung với A7 (DN1) | `source/usb-c-16p-datasheet.pdf` tr.1, bảng pin | Đọc từ datasheet, chưa đo, 2026-12-21 |
| A8 | SBU1 | Sideband | Không dùng ở USB 2.0, để hở | Kiến thức chung, chưa đối chiếu datasheet | Kiến thức chung, chưa đối chiếu datasheet |
| B8 | SBU2 | Sideband | Không dùng ở USB 2.0, để hở | Kiến thức chung, chưa đối chiếu datasheet | Kiến thức chung, chưa đối chiếu datasheet |
| Vỏ (shield) | 4 chân vỏ | Vỏ kim loại, xuyên lỗ | Nối GND (hoặc theo cách chống nhiễu của bo); datasheet không ghi | Kiến thức chung, chưa đối chiếu datasheet | Kiến thức chung, chưa đối chiếu datasheet |

### Thứ tự pad trên footprint (theo bản vẽ "Recommend P.C.B. layout", mặt linh kiện, trái sang phải)

Hàng pad chỉ có 12 vị trí: bốn chân ngoài mỗi bên ghép hai chân A/B thành một pad (A1/B12, A4/B9, B4/A9, B1/A12). Thứ tự và toạ độ tâm pad so với trục giữa:

| Vị trí | Pad | Toạ độ tâm (mm) | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | A1/B12 (GND) | −3,20 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout (khoảng 6,40 giữa hai pad GND) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 2 | A4/B9 (VBUS) | −2,40 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout (khoảng 4,80 giữa hai pad VBUS) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 3 | B8 (SBU2) | −1,75 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout (khoảng 3,50 từ B8 đến B5) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 4 | A5 (CC1) | −1,25 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout (khoảng 2,50 từ A5 đến A8) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 5 | B7 (DN2) | −0,75 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout (khoảng 1,50 từ B7 đến B6) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 6 | A6 (DP1) | −0,25 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout (pitch 0,50) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 7 | A7 (DN1) | +0,25 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 8 | B6 (DP2) | +0,75 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 9 | A8 (SBU1) | +1,25 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 10 | B5 (CC2) | +1,75 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 11 | B4/A9 (VBUS) | +2,40 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 12 | B1/A12 (GND) | +3,20 | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |

Toạ độ tâm suy ra từ các kích thước tổng ghi trên bản vẽ (6,40; 4,80; 3,50; 2,50; 1,50; pitch 0,50), đối xứng qua trục giữa. Vì vậy D+ (A6, B6) và D− (A7, B7) xen kẽ nhau: DN2, DP1, DN1, DP2 (từ trái sang phải), pitch 0,50 mm. Hai chân D+ phải nối chung trên bo, hai chân D− cũng vậy.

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
| Hàn tay | Datasheet không ghi | `source/usb-c-16p-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vật liệu | Thân nhựa chịu nhiệt UL94 V-0; chân đồng; tấm giữa inox; mạ Ni 50 µ" tối thiểu, Au ở vùng tiếp xúc, flash Au ở vùng hàn; vỏ trước mạ Ni 30 µ" tối thiểu | `source/usb-c-16p-datasheet.pdf` tr.1, ghi chú 1, 2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện trở CC, ESD | Datasheet không ghi | `source/usb-c-16p-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện trở tiếp xúc | Datasheet không ghi | `source/usb-c-16p-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Kích thước (từ bản vẽ)

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thân, nhìn từ trên | 8,94 mm (rộng) × 7,35 mm (sâu); đuôi chân tín hiệu thò ra phía sau thân 0,40 ±0,10 mm | `source/usb-c-16p-datasheet.pdf` tr.1, hình nhìn từ trên | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cao | 3,26 mm (nhìn bên) | `source/usb-c-16p-datasheet.pdf` tr.1, hình nhìn bên | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vỏ mặt cắm (nhìn từ phía cắm) | Rộng 8,34 (+0,06/−0,02) mm; cao 2,56 ±0,04 mm; khe lưỡi 0,70 ±0,05 mm; khoảng ngoài hai chân vỏ 8,64 mm | `source/usb-c-16p-datasheet.pdf` tr.1, hình nhìn trước | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân định vị | 2 chốt ø0,50 mm cách nhau 5,78 mm | `source/usb-c-16p-datasheet.pdf` tr.1, hình nhìn trước | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân tín hiệu | 16 chân, rộng 0,20 ±0,05 mm; vị trí chân A1 đến B12 ghi trên bản vẽ | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Chân tín hiệu (nhìn dưới) | Các kích thước tổng ngoài ghi trên bản vẽ nhìn dưới: 2,50; 3,50; 4,55; 5,05; 6,15; 6,65 mm (khoảng cách giữa các chân đuôi), 0,50; 1,50 mm (nhóm chân giữa) và 6,28 mm (kích thước dọc của hình) | `source/usb-c-16p-datasheet.pdf` tr.1, hình nhìn dưới | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân vỏ (nhìn bên) | Chiều dài chân 2,60 / 6,77 mm; 2 chân rộng 0,80 mm và 2 chân rộng 1,10 mm; ghi chú "4−1,01" (không rõ đối tượng); độ phẳng 0,10 | `source/usb-c-16p-datasheet.pdf` tr.1, hình nhìn bên | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Footprint (bản vẽ "Recommend P.C.B. layout (component side)", dung sai ±0,05 mm)

Gốc toạ độ Y đặt ở hàng hai lỗ ø0,60. "Về phía cạnh bo" là phía mặt cắm.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Pad ngoài (4 pad: A1/B12, A4/B9, B4/A9, B1/A12) | Rộng 0,60 mm ("4−0,60") | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad trong (8 pad tín hiệu) | Rộng 0,30 mm ("8−0,30"), pitch 0,50 mm | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chiều dài pad | Mép xa của pad cách hàng lỗ ø0,60 là 1,64 mm; mép gần của pad cách hàng lỗ 0,50 mm, tức pad dài khoảng 1,14 mm (suy ra từ hai kích thước này) | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Suy ra từ bản vẽ, chưa đo, 2026-12-21 |
| Lỗ định vị | 2 lỗ ø0,60 mm, cách nhau 5,78 mm, nằm cách mép gần của hàng pad 0,50 mm | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khe vỏ phía sau (2 khe, ngang hàng pad) | Bản vẽ ghi hai kích thước dài 2,00 và 1,70 mm, hai kích thước rộng 0,60 và 0,90 mm; khoảng 8,65 mm giữa hai khe nên tâm cách trục giữa 4,325 mm (suy ra) | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Suy ra từ bản vẽ, chưa đo, 2026-12-21 |
| Khe vỏ phía trước (2 khe, gần cạnh bo) | Bản vẽ ghi hai kích thước dài 1,40 và 1,70 mm, cùng rộng 0,60/0,90 mm, cùng tâm X với khe phía sau; kích thước "4,18" và "5,79" ghi từ hàng pad/hàng lỗ đến khe trước và đến cạnh bo | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cạnh bo (PCB edge) | Đường "PCB EDGE" cách hàng lỗ ø0,60 là 5,79 mm về phía mặt cắm | `source/usb-c-16p-datasheet.pdf` tr.1, bản vẽ layout | Đọc từ datasheet, chưa đo, 2026-12-21 |

Bản vẽ không ghi rõ cặp số nào là kích thước lỗ khoan, cặp nào là cỡ pad đồng (2,00/1,70 cho khe sau; 1,70/1,40 cho khe trước; 0,60/0,90 cho bề rộng). Nhiều khả năng số nhỏ là lỗ và số lớn là pad, cần so lại với bản vẽ gốc hoặc footprint của nhà sản xuất khi vẽ footprint.
