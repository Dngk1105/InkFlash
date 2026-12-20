# Pin LiPo 503450

Pin chính, ~1000 mAh, 3,7 V. Đã chốt cho sản phẩm.

Datasheet: chưa có. Chưa chọn nhà cung cấp cụ thể nên chưa có datasheet hay link bán. Khi có, lưu vào `source/` và điền lại bảng dưới. Pin dùng trên BB1 là LiPo 603450 (1200 mAh), xem `docs/hardware/parts/lipo-603450/overview.md`.

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Dung lượng | ~1000 mAh (giá trị chốt cho sản phẩm; mỗi nhà sản xuất có thể ghi 900–1000 mAh) | Quyết định thiết kế, dòng đầu file này | Chưa có datasheet, chưa đo, 2026-12-21 |
| Điện áp danh định | 3,7 V | Quyết định thiết kế, dòng đầu file này | Chưa có datasheet, chưa đo, 2026-12-21 |
| Kích thước | Mã 503450 theo quy ước: dày ≈ 5 mm, rộng ≈ 34 mm, dài ≈ 50 mm. Kích thước thật phụ thuộc nhà sản xuất | Kiến thức chung (quy ước đặt mã pin) | Kiến thức chung, chưa đối chiếu datasheet |
| Điện áp sạc đầy | 4,2 V. Sạc pin sản phẩm bằng bq25180 (`docs/hardware/parts/bq25180/overview.md`) | Kiến thức chung | Kiến thức chung, chưa đối chiếu datasheet |
| Ngưỡng cắt xả | Thường khoảng 2,5–3,0 V tùy IC bảo vệ; cần đọc datasheet của pin chọn mua | Kiến thức chung | Kiến thức chung, chưa đối chiếu datasheet |
| Mạch bảo vệ | Chưa chốt có hay không có mạch bảo vệ (protection circuit) | Kiến thức chung | Kiến thức chung, chưa đối chiếu datasheet |
