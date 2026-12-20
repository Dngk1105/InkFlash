# SS34

Diode Schottky 3 A, 40 V, gói SMA (DO-214AC) trên BB1. LCSC C8678 là SS34 của MDD (Microdiode Semiconductor).

Datasheet: `source/ss34-datasheet.pdf` (MDD, dòng SS32 đến SS3200, Rev 2024A5, 3 trang; SS34 là cột 40 V). Số trang `tr.N` là số trang in trên PDF ("Page :N"). Giá trị trong bảng thông số là mức tối đa, trừ khi ghi typ. Datasheet không ghi thông số riêng cho SS34 ngoài các cột của bảng chung.

## Chân và gói

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Cực | 2 chân. Vạch màu trên thân là cathode (K), đầu còn lại là anode (A). Gói JEDEC DO-214AC (SMA), nhựa UL 94V-0 | `source/ss34-datasheet.pdf` tr.1, Mechanical Data | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Vị trí vạch cực | Bản vẽ nhìn từ trên: vạch cathode nằm sát đầu bên trái | `source/ss34-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước SMA | Thân dài 3,80–4,50 mm; thân rộng 2,30–2,80 mm; dài tổng gồm lead 4,70–5,30 mm; chiều cao 1,85–2,45 mm | `source/ss34-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Lead | Rộng 1,30–1,70 mm; dài (phần chạm pad) 0,75–1,55 mm; dày 0,152–0,305 mm; khe hở thân với bo (stand-off) 0,05–0,20 mm | `source/ss34-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad layout đề nghị | A 1,68 mm (chiều cao pad, theo bề rộng thân); B 1,52 mm (chiều rộng pad, theo chiều dài thân); C 3,93 mm (tâm hai pad); D 2,41 mm (khe giữa hai pad); E 5,45 mm (ngoài cùng) | `source/ss34-datasheet.pdf` tr.3, "Suggested Pad Layout" | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn | Đảm bảo 250 °C trong 10 giây tại chân. Datasheet không ghi profile reflow | `source/ss34-datasheet.pdf` tr.1, Features | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khối lượng | 0,064 g (0,0018 oz) | `source/ss34-datasheet.pdf` tr.1, Mechanical Data | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Marking | Ô "Marking Code" trong bảng để trống | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Giá trị tối đa tuyệt đối

Datasheet gộp bảng "Maximum Ratings And Electrical Characteristics" ở 25 °C, tải trở hoặc cảm, 60 Hz nửa sóng. Không có bảng Recommended Operating Conditions riêng.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Điện áp ngược | VRRM 40 V; VRMS 28 V; VDC 40 V | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng thuận trung bình I(AV) | 3,0 A (tại nhiệt độ chân TL; giữ 3,0 A đến 100 °C, giảm tuyến tính về 0 tại 125 °C) | `source/ss34-datasheet.pdf` tr.1; tr.2, hình 1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng xung IFSM | 80 A (nửa sóng sin 8,3 ms, trên tải định mức, JEDEC). Đồ thị: còn khoảng 45 A ở 10 chu kỳ, khoảng 28 A ở 100 chu kỳ (60 Hz) | `source/ss34-datasheet.pdf` tr.1; tr.2, hình 5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ | Tj −55 đến +125 °C; lưu trữ −55 đến +150 °C | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt trở RθJA | 70 °C/W (PCB, pad đồng 5,0 × 5,0 mm) | `source/ss34-datasheet.pdf` tr.1, chú thích 2 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Đặc tính điện

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VF ở 3 A | Tối đa 0,55 V (cột SS32–SS34); datasheet không ghi nhiệt độ đo | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VF ở 0,5 A và 1 A | Bảng không ghi. Đồ thị typical (nhóm SS32–SS35): khoảng 0,40 V ở 0,5 A, khoảng 0,47 V ở 1 A; đọc từ đồ thị log, sai số cỡ ±0,05 V. Nhiệt độ của đồ thị không được ghi | `source/ss34-datasheet.pdf` tr.2, hình 3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng ngược IR, 25 °C | Tối đa 0,5 mA ở điện áp ngược định mức (40 V) | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng ngược IR, 125 °C | Tối đa 5 mA ở 40 V | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng ngược điển hình theo áp ngược (hình 2) | Đường SS32–SS36, đọc từ đồ thị log. Ở 10 % VRRM (4 V với SS34): khoảng 1,4 µA ở TJ = 25 °C, khoảng 80 µA ở 75 °C, khoảng 550 µA ở 100 °C. Ở 100 % VRRM (40 V): khoảng 4 µA ở 25 °C, khoảng 350 µA ở 75 °C, khoảng 3 mA ở 100 °C. Dòng ngược tăng khoảng 10 lần mỗi 25 °C | `source/ss34-datasheet.pdf` tr.2, hình 2 | Đọc từ đồ thị datasheet, ước lượng, chưa đo, 2026-12-21 |
| Điện dung tiếp giáp CJ | Typ 250 pF (1 MHz, 4 V DC ngược); đồ thị hình 4 giảm dần khi điện áp ngược tăng | `source/ss34-datasheet.pdf` tr.1; tr.2, hình 4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Trở kháng nhiệt quá độ | Tăng từ khoảng 4 °C/W ở 0,01 s lên khoảng 70 °C/W ở 100 s (đọc từ đồ thị log) | `source/ss34-datasheet.pdf` tr.2, hình 5 thứ hai | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mạch ứng dụng khuyến nghị | Datasheet không ghi | `source/ss34-datasheet.pdf` tr.1–3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
