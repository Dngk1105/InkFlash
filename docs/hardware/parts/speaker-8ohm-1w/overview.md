# Loa 8 Ω 1 W

Loa đi với amp MAX98357A. Đã chốt cho sản phẩm.

Datasheet: không có. Loa không rõ hãng nên chưa có datasheet. Thông số dưới đây là nhãn loa (8 Ω, 1 W) và số tính từ datasheet MAX98357A; cần đo trên loa thật.

## Thông số

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Trở kháng danh định | 8 Ω | Quyết định thiết kế (tên linh kiện `docs/hardware/boards/bb1.md` #32) | Kiến thức chung, chưa đối chiếu datasheet |
| Công suất danh định | 1 W | Quyết định thiết kế (tên linh kiện `docs/hardware/boards/bb1.md` #32) | Kiến thức chung, chưa đối chiếu datasheet |
| Điện trở một chiều (DCR) | Thường thấp hơn trở kháng danh định (khoảng 6–7 Ω với loa 8 Ω); chưa đo | Kiến thức chung | Kiến thức chung, chưa đối chiếu datasheet |
| Công suất MAX98357A cấp cho loa 8 Ω | THD+N 10 %: 0,93 W ở VDD = 3,7 V, 1,8 W ở 5 V. THD+N 1 %: 0,77 W ở 3,7 V, 1,4 W ở 5 V. Ở 5 V amp vượt 1 W định mức của loa: giới hạn gain hoặc mức tín hiệu | `docs/hardware/parts/max98357a/source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước, tần số cộng hưởng, SPL | Chưa có thông tin | — | Chưa có |
