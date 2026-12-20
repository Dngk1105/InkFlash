# Module e-paper WeAct 3.7": cơ khí và lắp ráp

Kích thước bo module, kích thước panel, đầu nối và các lưu ý khi lắp để không làm hỏng màn.

## Ví dụ

Để làm hộp, cần biết hai thứ: bo module là 105,79 × 53,80 mm với bốn lỗ Ø3,2 mm cho vít M3 (tâm cách cạnh 2,80 mm, lỗ cách nhau 100,19 × 48,20 mm), và vùng nhìn thấy của màn là 47,04 × 81,54 mm.

## Bo module

| Hạng mục | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Kích thước bo | 105,79 × 53,80 mm | Bản vẽ hình dạng | Đã xác nhận |
| Lỗ bắt vít | 4 lỗ Ø3,2 mm cho vít M3, ở bốn góc | Bản vẽ hình dạng; sơ đồ (X1–X4) | Đã xác nhận |
| Bán kính góc bo | R1,4 mm | Bản vẽ hình dạng | Đã xác nhận |
| Khoảng cách tâm lỗ đến cạnh bo | 2,80 mm tới cạnh trái, ghi trên bản vẽ; toạ độ vector của hình cho 2,8 mm tới cả cạnh trên, phải và dưới | Bản vẽ hình dạng | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khoảng cách tâm lỗ theo chiều rộng bo | 48,20 mm | Bản vẽ hình dạng | Đã xác nhận (số ghi trên bản vẽ, khớp toạ độ lỗ trong hình) |
| Khoảng cách tâm lỗ theo chiều dài bo | 100,19 mm (= 105,79 − 2 × 2,80); đo lại từ toạ độ vector của hình ra 100,2–100,3 mm | Bản vẽ hình dạng (suy ra) | Ước lượng đo trên hình, 2026-12-21 |
| Toạ độ tâm bốn lỗ M3 | (2,80; 2,80), (102,99; 2,80), (2,80; 51,00), (102,99; 51,00) mm, gốc ở góc trên trái bo nhìn mặt trên, X sang phải, Y xuống | Bản vẽ hình dạng (suy ra từ 2,80; 48,20; 53,80; 105,79) | Ước lượng đo trên hình, 2026-12-21 |
| Vòng đồng quanh lỗ | Đường tròn xanh quanh lỗ có đường kính khoảng 5,0 mm | Bản vẽ hình dạng | Ước lượng đo trên hình, 2026-12-21 |
| Số 92,99 mm | Chiều dài đo trong khoảng 6,4–99,4 mm từ cạnh trái; trùng chiều cao ngoài của panel (92,99 mm, Panel tr.5), nên nhiều khả năng là bao panel | Bản vẽ hình dạng | Ước lượng đo trên hình, 2026-12-21 |
| Đầu 8 chân | Hàng 2 × 4 bước 2,54 mm (`P1`) và đầu Wafer 1,25 mm 8 chân (`J2`), đặt gần góc trên phải | Bản vẽ hình dạng | Đã xác nhận |
| Vị trí cột chân `P1` | Cột chân lẻ (1, 3, 5, 7) cách cạnh phải 1,93 mm; cột chân chẵn (2, 4, 6, 8) cách cạnh phải 4,47 mm | Bản vẽ hình dạng | Đã xác nhận (1,93 ghi trên bản vẽ); 4,47 = 1,93 + 2,54 |
| Vị trí hàng chân `P1` | Hàng chân 7–8 cách cạnh trên 8,30 mm; các hàng kế tiếp cách nhau 2,54 mm, hàng chân 1–2 cách cạnh trên 15,92 mm | Bản vẽ hình dạng | Đã xác nhận (8,30 ghi trên bản vẽ); 15,92 = 8,30 + 3 × 2,54 |
| Chân 7 của `P1` so với lỗ M3 góc trên phải | Lệch 0,87 mm theo X (chân nằm sát cạnh phải hơn tâm lỗ) và 5,50 mm theo Y | Bản vẽ hình dạng (suy ra) | Ước lượng đo trên hình, 2026-12-21 |
| Thân header 2 × 4 | Thân nhựa ở mặt trên bo, mỗi cột rộng 2,54 mm; cạnh ngoài của thân cách cạnh phải khoảng 0,7–0,9 mm | Hình 3D tr.2; bản vẽ tr.1 | Ước lượng đo trên hình, 2026-12-21 |
| Chiều cao header, độ dày bo, đường kính chân/lỗ `P1` | Datasheet không ghi (hình chỉ vẽ lỗ khoan khoảng 0,8 mm, ước lượng) | Bản vẽ hình dạng | Datasheet không ghi |
| Khe dài trên bo | Có một khe bầu dục đứng bên dưới `P1`, thấy trên hình 3D tr.2–3; không có kích thước | Hình 3D tr.2–3 | Datasheet không ghi |

Bản vẽ ghi số 48,20 mm là khoảng cách hai lỗ theo chiều rộng và 8,30 mm, 1,93 mm là vị trí `P1` (khớp toạ độ vector của hình); khoảng cách hai lỗ theo chiều dài không có số riêng, giá trị 100,19 mm là suy ra, đừng dùng để gia công khi chưa đo bo thật.

## Panel

| Hạng mục | Giá trị | Nguồn |
|---|---|---|
| Kích thước ngoài | 53 (rộng) × 92,99 (cao) × 0,95 (dày) mm, chưa tính lớp phim che | Panel tr.5 |
| Độ dày tổng có FPC, không phim bảo vệ | 0,90 ± 0,10 mm | Panel tr.6 |
| Vùng hiển thị | 47,04 × 81,54 mm | Panel tr.5 |
| Khối lượng | 8,5 ± 0,2 g | Panel tr.5 |
| FPC | 24 chân, bước 0,5 mm; đầu nối J1 `FPC0.5-SMT-24P` | Panel tr.6; sơ đồ |

## Đầu nối Wafer 1,25 mm (J2)

Mã bản vẽ `WAFER-125W-NA`, thân LCP, chân đồng thau H65 mạ niken-thiếc, loại gắn nằm (right-angle) hàn bề mặt.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Bước chân | 1,25 mm, 8 chân, hàn bề mặt | Connector tr.1 | Đã xác nhận |
| Điện áp / dòng định mức | 125 V AC/DC, 1 A | Connector tr.1 | Đã xác nhận |
| Điện trở tiếp xúc | Tối đa 50 mΩ | Connector tr.1 | Đã xác nhận |
| Nhiệt độ hoạt động | −25–70 °C | Connector tr.1 | Đã xác nhận |
| Điện áp chịu đựng; điện trở cách điện | 200 V AC/phút; tối thiểu 100 MΩ | Connector tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ lưu kho | −40–85 °C | Connector tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước bản 8 chân | Bảng dòng 8A: A 14,70; B 11,65; C 10,65; D 8,75 mm, sai số ±0,1; cao 3,40–3,60 mm, sâu 5,40 mm | Connector tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern khuyến nghị (hình vẽ 10 chân) | Pad chân bước 1,25 mm, rộng 0,60 mm, dài 1,60 mm; hai pad vỏ 2,00 × 3,00 mm; chiều dài hàng chân D = 8,75 mm cho 8 chân | Connector tr.1 | Ước lượng đọc từ hình, 2026-12-21 |
| Vị trí trên module | Chân 8 ở trên, chân 1 ở dưới, tâm chân 8 cách cạnh trên khoảng 7,7 mm, tâm chân 1 khoảng 16,5 mm | Bản vẽ hình dạng | Ước lượng đo trên hình, 2026-12-21 |

## Lưu ý khi lắp (từ tài liệu hãng)

- Gắn module phẳng hoặc trên đế cứng; không để chịu lực xoắn hoặc uốn liên tục. Panel là kính nên có thể vỡ.
- Nên đặt tấm bảo vệ trong suốt phía trước màn, đủ cứng để chịu lực ngoài.
- Không chạm, miết bề mặt phim phân cực bằng vật cứng hơn ruột chì HB; không dùng aceton, toluen, cồn để lau.
- Không dùng vỏ làm bằng vật liệu loại axit axetic hoặc clo (ăn mòn linh kiện).
- Chỉ dùng IPA trên vùng hiển thị và mặt sau kính; không tháo panel.
- Màn nhạy với tĩnh điện.
- Nếu vỡ, không chạm vào chất rò ra; dính thì rửa bằng xà phòng và nước.

Bản mô hình 3D `WeAct-EpaperModule-3.7 Board 3D.step` (khoảng 3,5 MB) không copy vào repo; nằm trong thư mục gốc (`sources.md`).

Đối chiếu gốc: `source/module-board-shape-3.7.pdf` tr.1–3 (tr.1 là bản vẽ có kích thước, tr.2–3 là hình 3D mặt trên và mặt dưới); `source/panel-e037a75-a0-spec.pdf` tr.5–6, 14–15; `source/connector-wafer-125w-8p-datasheet.pdf` tr.1 (1 trang).
