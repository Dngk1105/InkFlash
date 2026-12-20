# Pin LiPo 503450

Pin chính, ~1000 mAh, 3,7 V. Đã chốt cho sản phẩm.

Datasheet: chưa có. Chưa chọn nhà cung cấp cụ thể nên chưa có datasheet hay link bán. Khi có, lưu vào `source/` và điền lại bảng dưới. Pin dùng trên BB1 là LiPo 603450 (1200 mAh), xem `docs/hardware/parts/lipo-603450/overview.md`.

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Dung lượng | ~1000 mAh (giá trị chốt cho sản phẩm; mỗi nhà sản xuất có thể ghi 900–1000 mAh) | Quyết định thiết kế, dòng đầu file này | Chưa có datasheet, chưa đo, 2026-12-21 |
| Điện áp danh định | 3,7 V | Quyết định thiết kế, dòng đầu file này | Chưa có datasheet, chưa đo, 2026-12-21 |
| Kích thước | Mã 503450 theo quy ước: dày ≈ 5 mm, rộng ≈ 34 mm, dài ≈ 50 mm. Kích thước thật phụ thuộc nhà sản xuất | Kiến thức chung (quy ước đặt mã pin) | Kiến thức chung, chưa đối chiếu datasheet |
| Điện áp sạc đầy | 4,2 V | Kiến thức chung; `docs/hardware/parts/tp4056/overview.md` | Kiến thức chung, chưa đối chiếu datasheet |
| Ngưỡng cắt xả | Thường khoảng 2,5–3,0 V tùy IC bảo vệ; cần đọc datasheet của pin chọn mua | Kiến thức chung | Kiến thức chung, chưa đối chiếu datasheet |
| Mạch bảo vệ | Cần chọn bản có mạch bảo vệ (protection circuit); chưa chốt | Kiến thức chung; `docs/hardware/boards/bb1.md` #33 | Kiến thức chung, chưa đối chiếu datasheet |
| Dòng sạc so với dung lượng | Nếu dùng TP4056 với PROG 2 kΩ (~580 mA) thì ≈ 0,58C với pin 1000 mAh. Giới hạn dòng sạc của pin thật cần kiểm tra; có thể phải tăng PROG | Tính từ `docs/hardware/boards/bb1.md` #14; kiến thức chung | Kiến thức chung, chưa đối chiếu datasheet |
