# ESP32-S3-WROOM-1-N16R8

MCU chính. Anten PCB, flash 16 MB, PSRAM octal 8 MB. Trên BB1 module nhận 3,3 V từ RT9080 và chạy toàn bộ firmware.

Datasheet: `source/esp32-s3-wroom-1-datasheet.pdf` (Espressif, v1.8, 2026-03-02). Số trang `tr.N` là số trang in trên PDF. LCSC C2913202.

## Thông số chung

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| CPU | Tối đa 240 MHz; firmware chạy 240 MHz | Datasheet module; `sdkconfig.defaults` | Đã chạy trên BB0, 2026-11-03 |
| PSRAM octal | Firmware chạy 80 MHz (ESP-IDF có 40, 80, và 120 MHz thử nghiệm) | `sdkconfig.defaults` | Đã chạy trên BB0, 2026-11-03 |
| RTC memory | RTC fast 8 KB (`0x600FE000`–`0x60100000`), RTC slow 8 KB (`0x50000000`–`0x50002000`); cả hai giữ dữ liệu khi deep sleep. Firmware: `RTC_DATA_ATTR` nằm ở RTC slow (`CONFIG_ESP32S3_RTCDATA_IN_FAST_MEM` tắt), RTC fast làm heap (`CONFIG_ESP_SYSTEM_ALLOW_RTC_FAST_MEM_AS_HEAP`) | `components/soc/esp32s3/include/soc/soc.h` của ESP-IDF v6.1; `sdkconfig` | Đọc từ ESP-IDF, chưa đo, 2026-11-09 |
| Flash, PSRAM của biến thể N16R8 | Flash 16 MB Quad SPI; PSRAM 8 MB Octal SPI | `source/esp32-s3-wroom-1-datasheet.pdf` tr.3, bảng 1-1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ môi trường | −40 đến 65 °C. Bật ECC của PSRAM thì tối đa 85 °C, dung lượng PSRAM dùng được giảm 1/16 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước | 18,0 × 25,5 × 3,1 mm (bản anten PCB) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.3, tr.42 (hình 10-1) | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Gói | 41 chân: 40 chân hai cạnh + EPAD (chân 41, nối GND). Hàn EPAD không bắt buộc, nhưng cải thiện tản nhiệt; quá nhiều thiếc làm các chân khác tiếp xúc kém | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11 (bảng 3-1), tr.41 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Land pattern | Hình 11-1 (anten PCB) có đủ kích thước; vùng anten phải để trống | `source/esp32-s3-wroom-1-datasheet.pdf` tr.45 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Nguồn cấp

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Chân nguồn | Chân 2 `3V3`; chân 1, 40, 41 là GND | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11–12 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp VDD33 (khuyến nghị) | Min 3,0 V, typ 3,3 V, max 3,6 V | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Điện áp VDD33 (tối đa tuyệt đối) | −0,3 đến 3,6 V | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng nguồn ngoài phải cấp được | Tối thiểu 0,5 A | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-2 (`I_VDD`) | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng đỉnh Wi-Fi TX (3,3 V, 25 °C, duty 100 %) | 355 mA (802.11b 1 Mbps, 20,5 dBm); 297 mA (802.11g 54 Mbps, 18 dBm); 286 mA (HT20 MCS 7, 17,5 dBm); 285 mA (HT40 MCS 7, 17 dBm) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.28, bảng 6-4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng Wi-Fi RX | 95 mA (HT20); 97 mA (HT40); CPU idle, tắt peripheral | `source/esp32-s3-wroom-1-datasheet.pdf` tr.28, bảng 6-4 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng Bluetooth LE | TX 344 mA (20 dBm), 202 mA (9 dBm), 187 mA (0 dBm), 119 mA (−15 dBm); RX 93 mA | `source/esp32-s3-wroom-1-datasheet.pdf` tr.28, bảng 6-5 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng modem-sleep, 240 MHz | WAITI hai lõi 32,9 mA (tắt clock peripheral) hoặc 47,6 mA (bật hết); hai lõi chạy lệnh 32-bit 66,2 mA hoặc 81,3 mA. Đo trên chip, module có PSRAM trong gói có thể cao hơn | `source/esp32-s3-wroom-1-datasheet.pdf` tr.29, bảng 6-6 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng light-sleep | 240 µA (VDD_SPI và Wi-Fi tắt, GPIO ở high-impedance). Module PSRAM 8 MB octal 3,3 V cộng thêm 140 µA | `source/esp32-s3-wroom-1-datasheet.pdf` tr.30, bảng 6-7 và chú thích 1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng deep sleep | 8 µA (RTC memory và RTC peripherals bật); 7 µA (chỉ RTC memory bật); 170 µA (ULP-FSM bật); 190 µA (ULP-RISC-V bật); 18 µA (ULP theo dõi cảm biến, touch duty 1 %). Chú thích tr.29: chip có PSRAM trong gói thì dòng của module có thể cao hơn | `source/esp32-s3-wroom-1-datasheet.pdf` tr.30, bảng 6-7; tr.29 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng khi EN = thấp | 1 µA | `source/esp32-s3-wroom-1-datasheet.pdf` tr.30, bảng 6-7 | Đọc từ datasheet, chưa đo, 2026-12-09 |

## EN, reset và strapping

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Chân EN (chân 3) | Cao: chip bật. Thấp: chip tắt. Không để EN floating | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Ngưỡng EN | Nhả reset: tối thiểu 0,75 × VDD. Reset: tối đa 0,25 × VDD | `source/esp32-s3-wroom-1-datasheet.pdf` tr.28 (`V_IH_nRST`, `V_IL_nRST`) | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Mạch RC trên EN | Datasheet khuyên thêm RC delay để nguồn ổn định lúc bật; giá trị thường dùng R = 10 kΩ, C = 1 µF, chỉnh theo thời gian power-up của mạch. Sơ đồ mẫu có thêm C = 0,1 µF trên EN (C8) và nút reset SW1 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.41, hình 9-1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Strapping | GPIO0 (pull-up yếu, 1), GPIO3 (floating), GPIO45 (pull-down yếu, 0), GPIO46 (pull-down yếu, 0). Chip lấy mẫu lúc reset | `source/esp32-s3-wroom-1-datasheet.pdf` tr.13, bảng 4-1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Thời gian strapping | `tSU` tối thiểu 0 ms (nguồn ổn định trước khi EN lên); `tH` tối thiểu 3 ms (giữ mức strapping sau khi EN lên) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.14, bảng 4-2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Boot mode | GPIO0 = 1: SPI Boot. GPIO0 = 0 và GPIO46 = 0: Joint Download Boot | `source/esp32-s3-wroom-1-datasheet.pdf` tr.14, bảng 4-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| IO35, IO36, IO37 | Nối với PSRAM octal, không dùng được cho việc khác | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, chú thích b | Đọc từ datasheet, chưa đo, 2026-12-09 |

## GPIO

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Mức vào | VIH tối thiểu 0,75 × VDD; VIL tối đa 0,25 × VDD (VDD = 3,3 V, 25 °C) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Mức ra | VOH tối thiểu 0,8 × VDD; VOL tối đa 0,1 × VDD | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng chân | Source 40 mA, sink 28 mA (typ, `PAD_DRIVER` = 3) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Pull-up, pull-down nội | 45 kΩ (typ) mỗi loại | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| USB | IO19 = USB_D−, IO20 = USB_D+ | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11, bảng 3-1 | Đọc từ datasheet, chưa đo, 2026-12-09 |

Ràng buộc chân: `pins.md` cùng thư mục.
