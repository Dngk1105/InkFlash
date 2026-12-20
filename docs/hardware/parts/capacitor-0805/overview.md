# Tụ gốm 0805 (MLCC)

Tụ gốm nhiều lớp (MLCC) gói 0805 (2,0 × 1,25 mm) trên BB1: bốn giá trị 100 nF, 1 µF, 10 µF, 22 µF. Ba giá trị đầu dùng chung catalog của Samsung hoặc datasheet của Yageo như dưới đây; mọi tụ đều là gốm loại 2 (Class II, X7R hoặc X5R), nên dung lượng thật phụ thuộc điện áp DC, nhiệt độ và thời gian.

Datasheet:
- `source/cap-0805-100nf-datasheet.pdf`: Yageo, "Surface-Mount Ceramic Multilayer Capacitors General Purpose & High Cap., X7R 6.3 V to 250 V", V.26, 2024-11-19 (cho C49678).
- `source/cap-0805-samsung-catalog.pdf`: catalog MLCC của Samsung Electro-Mechanics, bản 2015-11 (link chung của C28323, C15850, C45783 trên LCSC; file 7,8 MB). Có bảng lineup nhưng không có trang riêng cho từng part.
- `source/cap-0805-10uf-reference-sheet.pdf`: Samsung "Specification (Reference Sheet)" 2024-05-09 của **CL21A106KAFN3NE** (10 µF, 25 V, X5R, 0805, "DC-Bias Improved Product"), part gần của C15850 (CL21A106KAYNNNE) chứ không phải chính nó.

Số trang `tr.N` là thứ tự trang trong PDF (catalog Samsung không in số trang rõ ràng nên dùng thứ tự PDF). Hàng mua ở Việt Nam từ LKCL, chưa rõ hãng và có chỗ khác điện áp so với bản LCSC (xem mục cuối).

## Giá trị trên BB1

Mã LCSC lấy từ `docs/hardware/boards/bb1.md` (mục #18–21).

| Giá trị | Mã LCSC | Part number | Hãng | Điện môi | Điện áp định mức | Sai số | Vai trò trên BB1 | Nguồn | Trạng thái |
|---|---|---|---|---|---|---|---|---|---|
| 100 nF | C49678 | CC0805KRX7R9BB104 | Yageo | X7R | 50 V | ±10 % | Lọc nguồn | `source/cap-0805-100nf-datasheet.pdf` tr.2 (quy tắc tên: `K` ±10 %, `X7R`, `9` = 50 V, `104` = 100 nF); `docs/hardware/boards/bb1.md` #18 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 1 µF | C28323 | CL21B105KBFNNNE | Samsung | X7R (`B`) | 50 V | ±10 % | RC chân EN của ESP32 | `source/cap-0805-samsung-catalog.pdf` tr.27 (bảng X7R, dòng CL21B105KBFNNN); `docs/hardware/boards/bb1.md` #19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 10 µF | C15850 | CL21A106KAYNNNE | Samsung | X5R (`A`) | 25 V | ±10 % | Vào/ra TP4056, LDO | `source/cap-0805-samsung-catalog.pdf` tr.21 (bảng X5R, dòng CL21A106KAYNNN); `docs/hardware/boards/bb1.md` #20 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 22 µF | C45783 | CL21A226MAQNNNE | Samsung | X5R (`A`) | 25 V | ±20 % | Tụ lớn cạnh ESP32 | `source/cap-0805-samsung-catalog.pdf` tr.21 (dòng CL21A226MAQNNN); `docs/hardware/boards/bb1.md` #21 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 47 nF | chưa có | chưa chọn | — | — | — | — | Giữa gate và source AO3401 load switch, soft-start (`docs/hardware/boards/bb1.md` #37) | — | Chưa chọn linh kiện, chưa có datasheet, 2026-12-21 |

Điện môi `A` = X5R, `B` = X7R suy từ tiêu đề bảng lineup của catalog ("Standard & High Capacitors-X5R" ở tr.21, "-X7R" ở tr.27). Ký tự điện áp của part number (`A` = 25 V, `B` = 50 V) khớp cột "Rated Voltage" của hai bảng ấy.

## Thông số theo từng giá trị

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Kích thước 0805, Samsung | L 2,00 ±0,10 mm, W 1,25 ±0,10 mm, điện cực BW 0,50 +0,20/−0,30 mm (số của CL21A106KAFN3NE). Bảng mã độ dày: 0805 có F = 1,25 ±0,10; Q = 1,25 ±0,15; Y = 1,25 ±0,20 mm | `source/cap-0805-10uf-reference-sheet.pdf` tr.1; `source/cap-0805-samsung-catalog.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước 0805, Yageo | Mã EA: L 2,0 ±0,2 mm, W 1,25 ±0,2 mm, T 0,85 ±0,1 mm; điện cực L2/L3 0,25–0,75 mm; khoảng giữa hai điện cực L4 tối thiểu 0,7 mm | `source/cap-0805-100nf-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ dày, 100 nF Yageo | Mã EA: T = 0,85 ±0,1 mm (tối đa 0,95 mm). Bảng dung lượng 0805 tr.6, hàng 100 nF 50 V; mã EA ghi trong bảng "Dimension code" cùng trang. | `source/cap-0805-100nf-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ dày tối đa, 1 µF Samsung | 1,35 mm (CL21B105KBFNNN, hàng số 45 của bảng X7R; mã độ dày F = 1,25 ±0,10 mm). | `source/cap-0805-samsung-catalog.pdf` tr.27; tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ dày tối đa, 10 µF Samsung | 1,45 mm (CL21A106KAYNNN, hàng số 26 của bảng X5R; mã Y = 1,25 ±0,20 mm). (1,35 mm là của bản 16 V và 10 V, không dùng cho C15850). Bản 10 µF gần tương đương CL21A106KAFN3NE trong reference sheet có T = 1,25 ±0,10 mm, khác mã Y | `source/cap-0805-samsung-catalog.pdf` tr.21; tr.5; `source/cap-0805-10uf-reference-sheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ dày tối đa, 22 µF Samsung | 1,40 mm (CL21A226MAQNNN, hàng số 39 của bảng X5R; mã Q = 1,25 ±0,15 mm). (1,80 mm thuộc cỡ 1206, không phải 0805). Kiểm tra khoảng hở với linh kiện lân cận và mặt dưới module theo 1,40 mm | `source/cap-0805-samsung-catalog.pdf` tr.21; tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dải nhiệt độ và độ lệch theo nhiệt, X7R | −55 đến 125 °C, độ lệch dung lượng tối đa ±15 % | `source/cap-0805-100nf-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dải nhiệt độ và độ lệch theo nhiệt, X5R | −55 đến 85 °C, độ lệch tối đa ±15 % (số của CL21A106KAFN3NE, dùng cho 10 µF và 22 µF Samsung X5R) | `source/cap-0805-10uf-reference-sheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dải nhiệt độ, X7R Samsung (1 µF) | −55 đến 125 °C, ±15 % (không áp DC) | `source/cap-0805-samsung-catalog.pdf` tr.5, tr.54 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dissipation factor (DF), 100 nF Yageo | ≤ 2,5 % (0805, 50 V, dải 100 pF đến 180 nF). Đo ở 1 kHz, 1 Vrms, 20 °C, sau 24 giờ ủ | `source/cap-0805-100nf-datasheet.pdf` tr.14, tr.20 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dissipation factor (DF), Samsung | Tối đa 0,1 (10 %) ở 1 kHz, 1,0 ±0,2 Vrms (số của CL21A106KAFN3NE). Catalog chung cho X5R 25 V / X7R 50 V: 0,025 tối đa; một số part được ghi 0,05 hoặc 0,10 (dấu *), catalog không nói part nào | `source/cap-0805-10uf-reference-sheet.pdf` tr.2; `source/cap-0805-samsung-catalog.pdf` tr.53 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện trở cách điện (Insulation Resistance), 100 nF Yageo | Rins ≥ 10 GΩ hoặc Rins × Cr ≥ 500 s (dải 100 pF đến 1 µF ở 50 V) | `source/cap-0805-100nf-datasheet.pdf` tr.14, tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện trở cách điện, Samsung | CL21A106KAFN3NE: 10 000 MΩ hoặc 100 MΩ·µF, số nhỏ hơn (điện áp định mức, 60–120 s). Catalog: 10 000 MΩ hoặc 500 MΩ·µF (từ 25 V trở lên) hoặc 100 MΩ·µF (dưới 16 V) | `source/cap-0805-10uf-reference-sheet.pdf` tr.2; `source/cap-0805-samsung-catalog.pdf` tr.53 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn | Yageo ghi 0805 hàn reflow/wave cho tụ đến 2,2 µF; trên 2,2 µF chỉ reflow | `source/cap-0805-100nf-datasheet.pdf` tr.15, bảng 13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn, Samsung | Reflow đỉnh 260 ±5 °C, tối đa 30 s; preheat 150 → 200 °C trong 60–120 s; trên 217 °C trong 60–150 s; không quá 3 lần reflow. Mỏ hàn: 300 ±10 °C, tối đa 4 s, tối đa 20 W, đầu mỏ ≤ 3 mm, preheat ≥ 60 s, chênh nhiệt ΔT ≤ 130 °C, không chạm thân gốm. Hàn hơi nóng: nozzle ≤ 400 °C, cách ≥ 5 mm, nghiêng 45°, ≤ 10 s | `source/cap-0805-10uf-reference-sheet.pdf` tr.2, tr.23, tr.26, tr.27 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn, Yageo | Chịu nhiệt hàn: nhúng bể thiếc 260 ±5 °C, 10 ±0,5 s (ΔC tối đa ±10 %). MSL level 1 | `source/cap-0805-100nf-datasheet.pdf` tr.2, tr.22 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng ripple, ESR, ESL | Datasheet không ghi ESR/ESL/dòng ripple từng part. Yageo chỉ có đồ thị trở kháng và ESR theo tần số của part mẫu 0805 1 µF 16 V (tr.18); Samsung có giải thích trở kháng (tr.17), không có số cho part này | `source/cap-0805-100nf-datasheet.pdf` tr.18; `source/cap-0805-10uf-reference-sheet.pdf` tr.17 | Datasheet không ghi số |

## Footprint, lưu trữ

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Land pattern, chip dung sai ±0,10 mm (a = khe giữa hai pad, b = chiều dài pad, c = chiều rộng pad) | Reflow, cỡ 2012 (0805): a 0,79–0,89 mm; b 0,88–0,98 mm; c 1,25–1,35 mm; tổng a + 2b 2,55–2,85 mm. Áp cho CL21A106KAFN3NE (dung sai ±0,10) | `source/cap-0805-10uf-reference-sheet.pdf` tr.34 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern, chip dung sai ±0,20 mm | a 0,83–0,93 mm; b 0,91–1,01 mm; c 1,35–1,45 mm; a + 2b 2,65–2,95 mm. Áp cho chip L/W ±0,2 như Yageo mã EA và Samsung mã Y | `source/cap-0805-10uf-reference-sheet.pdf` tr.34 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hình dạng pad | Lượng thiếc nhiều thì ứng suất lớn, dễ nứt chip. Hình hướng dẫn ghi 2/3 W < b < W và 2/3 T < a < T (W, T: rộng và dày chip; a, b theo hình, không có số mm); có solder resist quanh pad | `source/cap-0805-samsung-catalog.pdf` tr.76 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern của Yageo | Datasheet Yageo không có land pattern khuyến nghị (chỉ có bo thử uốn: a 1,2, b 4,0, c 1,65 mm cho 0805) | `source/cap-0805-100nf-datasheet.pdf` tr.22 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cực tính | Tụ gốm không phân cực; không có dấu chân 1 | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |
| Lưu trữ | Reference sheet: 0–40 °C, 0–70 % RH, tối đa 6 tháng kể từ ngày giao. Catalog: 5–40 °C, 20–70 % RH, tối đa 6 tháng | `source/cap-0805-10uf-reference-sheet.pdf` tr.36; `source/cap-0805-samsung-catalog.pdf` tr.76 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Giải mã part number Samsung | Ví dụ `CL21A106KAYNNNE`: CL = MLCC; 21 = 0805 (2012); A = X5R, B = X7R; 106 = 10 × 10⁶ pF = 10 µF; K = ±10 %, M = ±20 %; A = 25 V, B = 50 V; ký tự kế tiếp là mã độ dày (F, Q, Y: 1,25 mm với dung sai khác nhau) | `source/cap-0805-samsung-catalog.pdf` tr.4, tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Lão hóa và độ lệch theo điện áp (Class II)

Dung lượng của tụ gốm X7R và X5R giảm khi đặt điện áp DC, lệch theo nhiệt độ và giảm chậm theo thời gian (lão hóa). Số "10 µF" hay "22 µF" ghi trên linh kiện chỉ đúng ở 0 V DC, 1 kHz, 25 °C.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Lão hóa (aging) | Dung lượng giảm gần tuyến tính theo log thời gian; sấy 150 °C trong 1 giờ phục hồi lại. Datasheet chỉ có đồ thị mẫu, không có số cho từng part | `source/cap-0805-10uf-reference-sheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp DC làm đổi dung lượng | Samsung nói rõ dung lượng Class II đổi theo điện áp DC và AC. Đồ thị mẫu là tụ X5R 10 µF **6,3 V**, không phải tụ 25 V của BB1: khoảng −13 % ở 1 V, −38 % ở 2 V, −56 % ở 3 V, −75 % ở 5 V, −81 % ở 6,3 V (đọc từ đồ thị, sai số cỡ ±3 %). Đồ thị AC mẫu: khoảng −18 % gần 0 Vrms, khoảng 0 ở 0,5–1,5 Vrms | `source/cap-0805-10uf-reference-sheet.pdf` tr.13, tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## DC-bias derating của 10 µF và 22 µF

Hai tụ X5R 25 V (C15850, C45783) đứng cạnh mạch 3,3 V và 5 V. Con số dưới đây là ước lượng chung, **không có đường cong số của part này trong datasheet nào đã tải**. Cần đối chiếu bằng công cụ SimSurfing của Samsung hoặc đo LCR trước khi dựa vào để chọn tụ.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Quy tắc chung | Dung lượng hiệu dụng giảm mạnh khi điện áp đặt vào đạt 40 đến 60 % điện áp định mức. Tụ X5R 0805 có định mức 25 V giảm ít hơn hẳn tụ cùng dung lượng định mức 6,3 V hoặc 10 V | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |
| 10 µF 25 V X5R, ở 3,3 V | Còn khoảng 70 đến 85 % (khoảng 7 đến 8,5 µF) | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |
| 10 µF 25 V X5R, ở 5 V | Còn khoảng 55 đến 75 % (khoảng 5,5 đến 7,5 µF) | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |
| 22 µF 25 V X5R, ở 3,3 V | Còn khoảng 65 đến 85 % (khoảng 14 đến 19 µF) | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |
| 22 µF 25 V X5R, ở 5 V | Còn khoảng 50 đến 70 % (khoảng 11 đến 15 µF) | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |
| 1 µF 50 V X7R, ở 3,3 V và 5 V | Giảm ít, khoảng vài đến 15 % | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |
| 100 nF 50 V X7R, ở 3,3 V và 5 V | Giảm không đáng kể | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |
| Hệ quả thiết kế | Tụ lọc cần C hiệu dụng bao nhiêu thì tính theo số đã trừ derating, rồi cộng thêm biên cho sai số (±10 % hoặc ±20 %), nhiệt độ và lão hóa. Với tụ vào/ra TP4056 và LDO, đặt C tối thiểu theo datasheet của chip nên kiểm lại C hiệu dụng ở 4,2 V (pin) và 5 V (VBUS) | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |

Ghi chú: Samsung chỉ ghi "DC-Bias Improved Product" trong tên đặc tả của CL21A106KAFN3NE (`source/cap-0805-10uf-reference-sheet.pdf` tr.1). C15850 là CL21A106KAYNNNE, một part khác: đừng cho nó cùng độ giảm DC bias.

## Hàng mua ở LKCL

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Hãng | Trang LKCL không ghi hãng cho tụ 0805. Chưa có datasheet của hàng thực tế | `docs/hardware/boards/bb1.md` #18–21 (link LKCL) | Chưa xác minh |
| Điện áp và sai số khác bản LCSC | Link LKCL ghi 100 nF 50 V ±10 % (khớp C49678), 1 µF **25 V** ±10 % (C28323 là 50 V), 10 µF 25 V ±10 % (khớp C15850), 22 µF 25 V ±20 % (khớp C45783). 1 µF LKCL 25 V có thể là X5R hoặc X7R: chưa rõ | `docs/hardware/boards/bb1.md` #18–21 (đọc từ chữ trong URL LKCL: `104 100nf 50v`, `105 1uf 25v`, `106 10uf 25v`, `226 22uf 25v`) | Theo trang LKCL, chưa xác minh |
| Cách dùng | Với hàng LKCL, DC-bias derating của 1 µF 25 V có thể lớn hơn bản 50 V; đo LCR ở 0 V trước khi lắp. Khi nhận hàng, đọc mã in trên tụ nếu có (tụ 0805 thường không in) | Kiến thức chung, chưa đối chiếu datasheet | Chưa đo |
