# SS34

Diode Schottky 3 A, 40 V, gói SMA (DO-214AC) trên BB1. LCSC C8678 là SS34 của MDD (Microdiode Semiconductor).

Datasheet: `source/ss34-datasheet.pdf` (MDD, dòng SS32 đến SS3200, Rev 2024A5; SS34 là cột 40 V). Số trang `tr.N` là số trang in trên PDF.

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Cực | Vạch màu trên thân là cathode. Gói JEDEC DO-214AC (SMA) | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp ngược | VRRM 40 V; VRMS 28 V; VDC 40 V | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng thuận trung bình I(AV) | 3,0 A (đo ở chân, giảm dần về 0 từ 100 °C đến 125 °C nhiệt độ chân; hình 1) | `source/ss34-datasheet.pdf` tr.1; tr.2, hình 1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng xung IFSM | 80 A (nửa sóng sin 8,3 ms) | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VF ở 3 A | Tối đa 0,55 V (cột SS32–SS34) | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| VF ở 0,5 A và 1 A | Bảng không ghi. Đồ thị typical (nhóm SS32–SS35): khoảng 0,40 V ở 0,5 A, khoảng 0,47 V ở 1 A; đọc từ đồ thị log, sai số cỡ ±0,05 V. Nhiệt độ của đồ thị không được ghi | `source/ss34-datasheet.pdf` tr.2, hình 3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng ngược IR, 25 °C | Tối đa 0,5 mA ở điện áp ngược định mức (40 V) | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng ngược IR, 125 °C | Tối đa 5 mA ở 40 V | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng ngược typical theo đồ thị | Ở 25 °C khoảng 1–4 µA trên toàn thang 0–100 % điện áp định mức, tức khoảng 1–2 µA ở khoảng 4 V (10 % của 40 V). Ở 75 °C khoảng 70–350 µA, ở 100 °C khoảng 400–3000 µA. Đọc từ đồ thị log, nhóm SS32–SS36 | `source/ss34-datasheet.pdf` tr.2, hình 2 ("The curve above is for reference only") | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện dung tiếp giáp CJ | Typ 250 pF (1 MHz, 4 V DC ngược) | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt trở RθJA | 70 °C/W (PCB, pad đồng 5,0 × 5,0 mm) | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ | Tj −55 đến +125 °C; lưu trữ −55 đến +150 °C | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước SMA | Thân 3,80–4,50 mm × 2,30–2,80 mm; dài tổng 4,70–5,30 mm; lead 0,75–1,55 mm | `source/ss34-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Pad layout đề nghị | A 1,68 mm; B 1,52 mm; C 3,93 mm; D 2,41 mm; E 5,45 mm | `source/ss34-datasheet.pdf` tr.3, "Suggested Pad Layout" | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Marking | Ô "Marking Code" trong bảng để trống | `source/ss34-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
