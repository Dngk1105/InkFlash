# SS-12D00-G3

Công tắc gạt 1P2T (SPDT), xuyên lỗ 3 chân, bật tắt nguồn trên BB1. Hàng mua ở VN ghi tên SS12D00G3. Mã LCSC tương ứng là C22355741 (SOFNG SS-12D00-G3).

Datasheet: `source/ss-12d00-g3-datasheet.pdf` (SOFNG, dòng SS-12D00, 1 trang, tải từ LCSC C22355741). Hậu tố `G3` là cần gạt dài 3,0 mm. Datasheet có hai cột chất lượng, A (better product) và B (average product); hàng mua ở VN chưa rõ thuộc cột nào, nên bảng dưới ghi cột B khi hai cột khác nhau.

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Loại | Công tắc gạt 1 cực 2 vị trí: chân giữa là chân chung, nối sang một trong hai chân bên | `source/ss-12d00-g3-datasheet.pdf` tr.1, Circuit Diagram | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Định mức tiếp điểm | 0,5 A, 24 V DC | `source/ss-12d00-g3-datasheet.pdf` tr.1, Contact Rating | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Điện trở tiếp xúc ban đầu | Tối đa 50 mΩ | `source/ss-12d00-g3-datasheet.pdf` tr.1, Initial Contact Resistance | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Điện trở cách điện | Tối thiểu 100 MΩ ở 500 V DC (cột A); 100 MΩ ở 300 V DC (cột B) | `source/ss-12d00-g3-datasheet.pdf` tr.1, Insulation Resistance | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Chịu điện áp | 300 V AC trong 1 phút (cột A); 250 V AC trong 1 phút (cột B) | `source/ss-12d00-g3-datasheet.pdf` tr.1, Withstand Voltage | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Tuổi thọ | Không tải: 15000 lần (A), 10000 lần (B). Có tải định mức: 12000 lần (A), 8500 lần (B) | `source/ss-12d00-g3-datasheet.pdf` tr.1, Durable Performance | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Nhiệt độ bảo quản | −35 đến +75 °C | `source/ss-12d00-g3-datasheet.pdf` tr.1, Storage temp. | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Lực gạt | 3,5 N | `source/ss-12d00-g3-datasheet.pdf` tr.1, Operating Force | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Hàn | Reflow IR 255 °C, 5 s; hàn tay 350 °C, 3 s | `source/ss-12d00-g3-datasheet.pdf` tr.1, Heat Resistance | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Kích thước thân | Tiêu đề ghi L8,8 × W3,9 × H7,2 mm; hình nhìn từ trên: 8,8 × 3,9 mm. Hình nhìn bên: thân cao 3,5 mm, chân dài 3,0 mm dưới thân (tổng từ mặt trên thân đến đầu chân 6,5 mm). Datasheet không nêu H7,2 gồm phần nào | `source/ss-12d00-g3-datasheet.pdf` tr.1, tiêu đề và bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân | 3 chân xuyên lỗ dẹt, bước 2,5 mm (tổng 5 mm), rộng 0,5 mm, dày 0,3 mm (ghi "0.3 THK"), dài 3,0 mm dưới thân | `source/ss-12d00-g3-datasheet.pdf` tr.1, bản vẽ | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cần gạt | Rộng 1,5 mm, hành trình 2 mm, dài 3,0 mm (G3) | `source/ss-12d00-g3-datasheet.pdf` tr.1, bản vẽ và bảng hậu tố | Đọc từ datasheet, chưa đo, 2026-12-20 |
| Footprint | 3 lỗ thẳng hàng, bước 2,5 mm (tổng 5 mm giữa hai lỗ ngoài); datasheet không ghi đường kính lỗ, không ghi vòng đồng. Tiết diện chân 0,5 × 0,3 mm có đường chéo 0,58 mm (tính) | `source/ss-12d00-g3-datasheet.pdf` tr.1, P.C.B Layout | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân, vai trò | Datasheet không đánh số chân. Hình mạch: chân giữa (chấm đặc) là chân chung (COM); chân trái và chân phải là hai vị trí. Cần gạt về một phía nối COM với chân phía đó. Datasheet không ghi vị trí cần gạt ứng với chân nào | `source/ss-12d00-g3-datasheet.pdf` tr.1, Circuit Diagram | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mã hậu tố cần gạt | G2 = 2,0 mm; G3 = 3,0 mm; G4 = 4,0 mm; G10 = 10,0 mm (chiều dài cần gạt) | `source/ss-12d00-g3-datasheet.pdf` tr.1, bảng mã sản phẩm | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vật liệu | Cần gạt POM đen; nắp thép mạ niken dày 0,30 mm; đế nhựa phenolic; chân và tấm nối đồng thau (mạ bạc); lò xo dây thép không gỉ | `source/ss-12d00-g3-datasheet.pdf` tr.1, Material declaration | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mạch ứng dụng | Datasheet không ghi | `source/ss-12d00-g3-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Datasheet không ghi nhiệt độ hoạt động (ô "Operating Temp" để trống).
