# Pin LiPo 603450

Pin dùng trên bo phát triển BB1: 1200 mAh, 3,7 V, có mạch bảo vệ (protection circuit) sẵn, mua trên Shopee. Pin sản phẩm là LiPo 503450, xem `docs/hardware/parts/lipo-503450/overview.md`.

Datasheet: không có. Hàng Shopee không kèm datasheet chính thức. Trang bán hàng không đọc được tự động (Shopee chặn truy cập không đăng nhập, 2026-12-21), nên bảng dưới chỉ ghi những gì `docs/hardware/boards/bb1.md` (#11) đã chép từ trang bán, cộng vài số kiến thức chung đánh dấu rõ. Mọi số cần đối chiếu lại với nhãn trên pin và đo trước khi dùng làm căn cứ thiết kế.

Link trang bán: https://shopee.vn/M%E1%BA%A1ch-Pin-3.7v-ch%C3%ADnh-h%C3%A3ng-d%C3%B9ng-c%C3%B3-b%E1%BA%A3o-v%E1%BB%87-d%C3%B9ng-cho-tai-nghe-loa-bluetooth-%C4%91%E1%BB%93ng-h%E1%BB%93-%C4%91i%E1%BB%81u-khi%E1%BB%83n-b%C3%A0n-ph%C3%ADm-chu%E1%BB%99t-Mp3-MP4-GPS-i.1191630361.29039263661

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Mã | 603450 (6 × 34 × 50 mm theo quy ước mã pin: dày 6 mm, rộng 34 mm, dài 50 mm) | `docs/hardware/boards/bb1.md` #11 | Theo trang bán hàng, chưa đo, 2026-12-21 |
| Kích thước | 6 × 34 × 50 mm | `docs/hardware/boards/bb1.md` #11 | Theo trang bán hàng, chưa đo, 2026-12-21 |
| Dung lượng | 1200 mAh | `docs/hardware/boards/bb1.md` #11 | Theo trang bán hàng, chưa đo, 2026-12-21 |
| Điện áp danh định | 3,7 V | `docs/hardware/boards/bb1.md` #11 (tên sản phẩm "pin 3.7v") | Theo trang bán hàng, chưa đo, 2026-12-21 |
| Mạch bảo vệ | Có sẵn trên pin. Chưa biết IC cụ thể (DW01A hoặc tương đương), ngưỡng cắt, dòng tối đa. BB1 không dùng DW01A + FS8205A riêng | `docs/hardware/boards/bb1.md` #11, #33 | Theo trang bán hàng, chưa đo, 2026-12-21 |
| Dây ra | Cắt giắc, hàn dây vào pad BAT± của BB1. Cần kiểm tra cực tính đỏ/đen trên pin thật trước khi hàn | `docs/hardware/boards/bb1.md` #11 | Theo trang bán hàng, chưa đo, 2026-12-21 |
| Giá | 66.000 đồng (1 cell) | `docs/hardware/boards/bb1.md` #11 | Theo trang bán hàng, chưa đo, 2026-12-21 |
| Điện áp sạc đầy | 4,2 V (Li-ion/LiPo cobalt thông thường). TP4056 sạc tới 4,2 V | Kiến thức chung; `docs/hardware/parts/tp4056/overview.md` | Kiến thức chung, chưa đối chiếu datasheet |
| Ngưỡng cắt xả (bảo vệ quá xả) | Thường khoảng 2,5–3,0 V tùy IC bảo vệ. Giá trị thật của pin này chưa biết | Kiến thức chung | Kiến thức chung, chưa đối chiếu datasheet |
| Dòng sạc so với dung lượng | TP4056 trên BB1 sạc khoảng 580 mA (PROG 2 kΩ) ≈ 0,48C với pin 1200 mAh. Giới hạn dòng sạc khuyến nghị của pin này chưa biết (pin LiPo phổ thông thường là 0,5C đến 1C) | Tính từ `docs/hardware/boards/bb1.md` #14; kiến thức chung | Kiến thức chung, chưa đối chiếu datasheet |
| Dung lượng thực | Hàng Shopee không rõ nguồn gốc có thể thấp hơn nhãn. Nên đo bằng xả dòng không đổi trước khi tin con số 1200 mAh | Kiến thức chung | Kiến thức chung, chưa đối chiếu datasheet |
