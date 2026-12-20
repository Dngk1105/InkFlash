# Tact switch 6×6 mm, SMD 4 chân

Nút bấm tactile 6 × 6 mm SMD, làm hai nút trên BB1. LCSC C127509 là `K2-1102SP-C4SC-04` của HRO (Korean Hroparts Elec).

Datasheet: `source/tact-switch-6x6-datasheet.pdf` (bản vẽ cơ khí một trang của HRO, vẽ 2013-05-30, cho cả dòng `K2-1102SP`; không có bảng điện). Số trang `tr.N` là số trang in trên PDF. Bản vẽ không ghi dòng, điện áp định mức, điện trở tiếp xúc hay tuổi thọ.

## Giải mã mã `K2-1102SP-C4SC-04`

Giải mã bằng các bảng NO.1 đến NO.6 trên bản vẽ (suy ra từ cách ghép bảng, datasheet không viết rõ).

| Phần mã | Bảng | Giá trị |
|---|---|---|
| `C` | NO.1 | H = 5,0 mm (chiều cao tổng) |
| `4` | NO.2 | Lực nhấn 250 ±30 gf |
| `S` | NO.3 | Contact SUS, 1 chiếc |
| `C` (thứ hai) | NO.4 | L = 9 mm, L1 = 11 mm |
| `04` | NO.5–NO.6 | Số thứ tự (01–99) |

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thân | Vuông 6,00 mm; nút (keystroke) đường kính 3,40 mm | `source/tact-switch-6x6-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Hành trình | 0,25 mm | `source/tact-switch-6x6-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Lực nhấn (mã `-C4SC-`) | 250 ±30 gf | `source/tact-switch-6x6-datasheet.pdf` tr.1, bảng NO.2; LCSC ghi "250gf" | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Chiều cao H (mã `-C4SC-`) | 5,0 mm | `source/tact-switch-6x6-datasheet.pdf` tr.1, bảng NO.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Chân | 4 chân SMD; cặp chân nối với nhau theo mạch trên bản vẽ (SPST) | `source/tact-switch-6x6-datasheet.pdf` tr.1, hình mạch | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Footprint | Pitch pad 4,50 mm (hai hàng), 7,20 mm giữa hai cột pad trong hình "PCB Layout (Pattern side)", bản vẽ còn ghi "4−1,00" cạnh các pad | `source/tact-switch-6x6-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Vật liệu | Terminal đồng thau 0,30 mm mạ bạc; contact F.Ag/SUS; thân và nút nylon đen; nắp SPCC mạ niken | `source/tact-switch-6x6-datasheet.pdf` tr.1, bảng linh kiện | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp, dòng, tuổi thọ | Datasheet không ghi | `source/tact-switch-6x6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
