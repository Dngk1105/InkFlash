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
| Chân | 4 chân SMD kiểu cánh chim (gull-wing), rộng 0,70 mm ("4−0,70"), terminal đồng thau dày 0,30 mm; bước 4,50 mm giữa hai chân cùng cột, chiều dài tổng chân L = 9 mm với mã `-C4SC-` | `source/tact-switch-6x6-datasheet.pdf` tr.1, bản vẽ và bảng NO.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Footprint, vị trí pad | 4 pad. Khoảng giữa mép trong hai cột pad 7,20 mm; khoảng giữa tâm hai hàng pad 4,50 mm; chiều cao pad theo trục 4,50 mm là 1,00 mm ("4−1,00"). Với mã `-C4SC-`: L = 9 mm (ngoài-ngoài của chân) và L1 = 11 mm (ngoài-ngoài của pad), nên mỗi pad rộng (11 − 7,20) / 2 = 1,90 mm (suy ra); hình vẽ pad minh hoạ L1 chung, trông rộng khoảng 1,5 mm | `source/tact-switch-6x6-datasheet.pdf` tr.1, hình PCB Layout (Pattern side), bảng NO.4 | Suy ra từ bản vẽ, chưa đo, 2026-12-21 |
| Mạch (SPST) | Hình mạch: bốn chân chia hai cặp, mỗi cặp nối thông bằng một dây; nhấn nút thì nối hai cặp với nhau. Datasheet không gán chân vật lý (góc nào) cho từng cặp; đo thông mạch trên linh kiện thật trước khi chốt cách nối | `source/tact-switch-6x6-datasheet.pdf` tr.1, Circuit Diagram | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chiều cao thân đế | 3,50 mm (đáy đến mặt trên đế; nút nhô lên thêm đến H = 5,0 mm với mã `-C`) | `source/tact-switch-6x6-datasheet.pdf` tr.1, hình nhìn bên | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dung sai chung | 0–5 mm ±0,10; 5–10 mm ±0,15; 10–30 mm ±0,20; 30 mm trở lên ±0,30; góc ±2° | `source/tact-switch-6x6-datasheet.pdf` tr.1, bảng Tolerances | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Reflow, hàn tay | Datasheet không ghi | `source/tact-switch-6x6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ hoạt động | Datasheet không ghi | `source/tact-switch-6x6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mạch ứng dụng | Datasheet không ghi | `source/tact-switch-6x6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vật liệu | Terminal đồng thau 0,30 mm mạ bạc; contact F.Ag/SUS; thân và nút nylon đen; nắp SPCC mạ niken | `source/tact-switch-6x6-datasheet.pdf` tr.1, bảng linh kiện | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp, dòng, tuổi thọ | Datasheet không ghi | `source/tact-switch-6x6-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
