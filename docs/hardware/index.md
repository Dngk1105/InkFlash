# Phần cứng

Mỗi linh kiện một thư mục trong `parts/`, mỗi board một file trong `boards/`. Chỉ mở file cần.

- `parts/<linh-kiện>/overview.md`: linh kiện là gì, thông số chính, đã chốt cho sản phẩm hay chỉ dùng trên breadboard.
- `parts/<linh-kiện>/<đặc-tính>.md`: từng đặc tính riêng (chân, lệnh, thời gian...), chỉ có khi cần.
- `boards/<mã-board>.md`: board dùng linh kiện nào, đấu chân nào, lưu ý riêng.

## Linh kiện

| Thư mục | Vai trò | File |
|---|---|---|
| `esp32-s3-wroom-1` | MCU | `overview` (CPU, PSRAM, RTC memory, nguồn), `pins` (ràng buộc chân, strapping); PDF trong `source/` |
| `weact-epaper-3.7` | Màn e-paper (controller UC8253; panel GDEY037T03) | Bắt đầu từ `index` (chỉ mục tra cứu). `overview`, `pins`, `electrical`, `mechanical`, `interface` (SPI, reset, BUSY), `image-memory`, `commands`, `waveform`, `sequences`, `refresh`, `glossary`, `sources`; PDF gốc trong `source/` |
| `bq25180` | Sạc pin, ship mode | `overview`; PDF trong `source/` |
| `rt9080` | LDO 3,3 V | `overview`; PDF trong `source/` |
| `tps22916` | Công tắc tải cho khối phụ (biến thể chưa chốt) | `overview`; PDF trong `source/` |
| `lipo-503450` | Pin sản phẩm | `overview` |
| `lipo-603450` | Pin 1200 mAh trên BB1 | `overview` (theo trang bán hàng) |
| `max98357a` | Amp loa | `overview`; PDF trong `source/` |
| `speaker-8ohm-1w` | Loa | `overview` |
| `bno055` | IMU, breakout trên BB0 và BB1 | `overview`; PDF trong `source/` |
| `inmp441` | Mic, breakout trên BB0 và BB1 | `overview`; PDF trong `source/` |
| `ws2812` | LED RGB trên DevKit và BB1 | `overview`; PDF trong `source/` |
| `tp4056` | Sạc pin trên BB1 | `overview`; PDF trong `source/` |
| `ao3401` | P-MOSFET power path, công tắc tải trên BB1 | `overview`; PDF trong `source/` |
| `ss34` | Diode Schottky power path trên BB1 | `overview`; PDF trong `source/` |
| `usblc6-2sc6` | Chống tĩnh điện USB trên BB1 | `overview`; PDF trong `source/` |
| `usb-c-16p` | Cổng USB-C 16P trên BB1 | `overview`; bản vẽ trong `source/` |
| `ss12d00g3` | Công tắc gạt nguồn SS-12D00-G3 trên BB1 | `overview`; PDF trong `source/` |
| `tact-switch-6x6` | Nút nhấn 6×6 trên BB1 | `overview`; bản vẽ trong `source/` |
| `resistor-0805` | Điện trở 0805 trên BB1 | `overview`; PDF trong `source/` |
| `capacitor-0805` | Tụ MLCC 0805 trên BB1 | `overview`; PDF trong `source/` |
| `led-0805` | LED đỏ, xanh lá báo sạc trên BB1 | `overview`; PDF trong `source/` |

Không dùng MPU6050 làm IMU.

## Board

| File | Board |
|---|---|
| `boards/bb0.md` | Breadboard: DevKitC-1 N16R8 + module rời |
| `boards/bb1.md` | Bo phát triển: WROOM-1 hàn thẳng, màn WeAct và breakout hàn chết, nguồn IC rời |
