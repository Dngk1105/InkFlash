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
| 1 µF | C28323 | CL21B105KBFNNNE | Samsung | X7R (`B`) | 50 V | ±10 % | RC chân EN, LDO | `source/cap-0805-samsung-catalog.pdf` tr.27 (bảng X7R, dòng CL21B105KBFNNN); `docs/hardware/boards/bb1.md` #19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 10 µF | C15850 | CL21A106KAYNNNE | Samsung | X5R (`A`) | 25 V | ±10 % | Vào/ra TP4056, LDO | `source/cap-0805-samsung-catalog.pdf` tr.21 (bảng X5R, dòng CL21A106KAYNNN); `docs/hardware/boards/bb1.md` #20 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 22 µF | C45783 | CL21A226MAQNNNE | Samsung | X5R (`A`) | 25 V | ±20 % | Tụ lớn cạnh ESP32 | `source/cap-0805-samsung-catalog.pdf` tr.21 (dòng CL21A226MAQNNN); `docs/hardware/boards/bb1.md` #21 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Điện môi `A` = X5R, `B` = X7R suy từ tiêu đề bảng lineup của catalog ("Standard & High Capacitors-X5R" ở tr.21, "-X7R" ở tr.27). Ký tự điện áp của part number (`A` = 25 V, `B` = 50 V) khớp cột "Rated Voltage" của hai bảng ấy.

## Thông số theo từng giá trị

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Kích thước 0805 | Samsung: L 2,00 ±0,10 mm, W 1,25 ±0,10 mm | `source/cap-0805-10uf-reference-sheet.pdf` tr.1 (bản của CL21A106KAFN3NE) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ dày tối đa, 100 nF Yageo | Datasheet Yageo dùng mã độ dày (cột `G0` cho 100 nF 50 V 0805) thay vì số mm; không đọc ra số từ bản trích chữ | `source/cap-0805-100nf-datasheet.pdf` tr.8 | Chưa đối chiếu, cần đọc lại bảng độ dày |
| Độ dày tối đa, 1 µF Samsung | 1,00 mm | `source/cap-0805-samsung-catalog.pdf` tr.27 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ dày tối đa, 10 µF Samsung | 1,35 mm | `source/cap-0805-samsung-catalog.pdf` tr.21 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ dày tối đa, 22 µF Samsung | 1,80 mm. Cao hơn hẳn ba tụ còn lại; kiểm tra khoảng hở với các linh kiện lân cận và mặt dưới module | `source/cap-0805-samsung-catalog.pdf` tr.21 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dải nhiệt độ và độ lệch theo nhiệt, X7R | −55 đến 125 °C, độ lệch dung lượng tối đa ±15 % | `source/cap-0805-100nf-datasheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dải nhiệt độ và độ lệch theo nhiệt, X5R | −55 đến 85 °C, độ lệch tối đa ±15 % (số của CL21A106KAFN3NE, dùng cho 10 µF và 22 µF Samsung X5R) | `source/cap-0805-10uf-reference-sheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dải nhiệt độ, X7R Samsung (1 µF) | −55 đến 125 °C, ±15 % theo quy ước X7R | Kiến thức chung, chưa đối chiếu datasheet | Chưa đối chiếu |
| Dissipation factor (DF), 100 nF Yageo | Bảng DF chia theo điện áp và dải dung lượng; 100 nF 50 V 0805 rơi vào hàng ≤ 2,5 % (hoặc 3,5 %), chưa chắc hàng nào khi trích chữ | `source/cap-0805-100nf-datasheet.pdf` tr.14 | Chưa đối chiếu, cần đọc lại bảng |
| Dissipation factor (DF), Samsung | Tối đa 0,1 (10 %) ở 1 kHz, 1,0 Vrms (số của CL21A106KAFN3NE) | `source/cap-0805-10uf-reference-sheet.pdf` tr.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện trở cách điện (Insulation Resistance), 100 nF Yageo | Rins ≥ 10 GΩ hoặc Rins × Cr ≥ 500 s (dải 100 pF đến 1 µF ở 50 V) | `source/cap-0805-100nf-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn | Yageo ghi 0805 hàn reflow/wave cho tụ đến 2,2 µF; trên 2,2 µF chỉ reflow | `source/cap-0805-100nf-datasheet.pdf` tr.15, bảng 13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng ripple và điện trở nối tiếp (ESR) | Datasheet dùng ở đây không ghi ESR/ESL cho từng part. Không có số | | Chưa có số |

## Lão hóa và độ lệch theo điện áp (Class II)

Dung lượng của tụ gốm X7R và X5R giảm khi đặt điện áp DC, lệch theo nhiệt độ và giảm chậm theo thời gian (lão hóa). Số "10 µF" hay "22 µF" ghi trên linh kiện chỉ đúng ở 0 V DC, 1 kHz, 25 °C.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Lão hóa (aging) | Dung lượng giảm gần tuyến tính theo log thời gian; sấy 150 °C trong 1 giờ phục hồi lại. Datasheet chỉ có đồ thị mẫu, không có số cho từng part | `source/cap-0805-10uf-reference-sheet.pdf` tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp DC làm đổi dung lượng | Datasheet Samsung nói rõ dung lượng Class II đổi theo điện áp DC và AC, phải tính khi thiết kế. Đồ thị mẫu trong datasheet là tụ 10 µF 6,3 V, không phải tụ 25 V của BB1, và không đọc ra số từ bản trích chữ | `source/cap-0805-10uf-reference-sheet.pdf` tr.13, tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |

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
