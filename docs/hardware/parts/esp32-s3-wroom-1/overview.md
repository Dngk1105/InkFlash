# ESP32-S3-WROOM-1-N16R8

MCU chính. Anten PCB, flash 16 MB, PSRAM octal 8 MB. Trên BB1 module nhận 3,3 V từ RT9080 và chạy toàn bộ firmware.

Datasheet: `source/esp32-s3-wroom-1-datasheet.pdf` (Espressif, v1.8, 2026-03-02). Số trang `tr.N` là số trang in trên PDF. LCSC C2913202.

## Thông số chung

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| CPU | Tối đa 240 MHz (Xtensa LX7 32 bit); firmware chạy 240 MHz | `source/esp32-s3-wroom-1-datasheet.pdf` tr.4; `sdkconfig.defaults` | Đã chạy trên BB0, 2026-11-03 |
| PSRAM octal | Firmware chạy 80 MHz (ESP-IDF có 40, 80, và 120 MHz thử nghiệm) | `sdkconfig.defaults` | Đã chạy trên BB0, 2026-11-03 |
| RTC memory | RTC fast 8 KB (`0x600FE000`–`0x60100000`), RTC slow 8 KB (`0x50000000`–`0x50002000`); cả hai giữ dữ liệu khi deep sleep. Firmware: `RTC_DATA_ATTR` nằm ở RTC slow (`CONFIG_ESP32S3_RTCDATA_IN_FAST_MEM` tắt), RTC fast làm heap (`CONFIG_ESP_SYSTEM_ALLOW_RTC_FAST_MEM_AS_HEAP`) | `components/soc/esp32s3/include/soc/soc.h` của ESP-IDF v6.1; `sdkconfig` | Đọc từ ESP-IDF, chưa đo, 2026-11-09 |
| Flash, PSRAM của biến thể N16R8 | Flash 16 MB Quad SPI; PSRAM 8 MB Octal SPI | `source/esp32-s3-wroom-1-datasheet.pdf` tr.3, bảng 1-1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Nhiệt độ môi trường | −40 đến 65 °C. Bật ECC của PSRAM thì tối đa 85 °C, dung lượng PSRAM dùng được giảm 1/16 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Kích thước | 18,0 × 25,5 × 3,1 mm (bản anten PCB) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.3, tr.42 (hình 10-1) | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Gói | 41 chân: 40 chân trên ba cạnh (14 cạnh trái, 12 cạnh dưới, 14 cạnh phải; pad ở mép module, hình 10-1 ghi 40 × Ø0,55) + EPAD (chân 41, nối GND). Hàn EPAD không bắt buộc, nhưng cải thiện tản nhiệt; quá nhiều thiếc làm các chân khác tiếp xúc kém | `source/esp32-s3-wroom-1-datasheet.pdf` tr.10 (hình 3-1); tr.11 (bảng 3-1); tr.41 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern | Xem mục "Kích thước và land pattern" bên dưới | `source/esp32-s3-wroom-1-datasheet.pdf` tr.45 (hình 11-1) | Đọc từ datasheet, chưa đo, 2026-12-21 |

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
| Mạch RC trên EN | Datasheet khuyên thêm RC delay ở chân EN để nguồn ổn định lúc bật; giá trị thường dùng R = 10 kΩ, C = 1 µF, chỉnh theo thời gian power-up của mạch | `source/esp32-s3-wroom-1-datasheet.pdf` tr.41 (đoạn chữ dưới hình 9-1) | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Sơ đồ mẫu quanh EN | R1 (TBD) kéo EN lên VDD33 và C2 (TBD) từ EN xuống GND tạo RC; nút SW1 nối EN xuống GND qua R7 (0 Ω), C8 (0,1 µF) song song nút (chống nhiễu). Datasheet không ghi giá trị R1, C2 trên sơ đồ (chỉ nêu 10 kΩ và 1 µF ở đoạn chữ) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.41, hình 9-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| EN trong module | Sơ đồ module (hình 8-1) nối EN (CHIP_PU) thẳng ra chân 3, không thấy điện trở kéo lên trên đường EN (R1 10 kΩ ghi NC, không lắp, nằm ở đường GPIO46): EN cần mạch ngoài | `source/esp32-s3-wroom-1-datasheet.pdf` tr.39, hình 8-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Timing nguồn và reset | tSTBL min 50 µs: nguồn VDDA, VDD3P3, VDD3P3_RTC, VDD3P3_CPU phải ổn định (lên tới 2,8 V) trước khi EN lên cao. tRST min 50 µs: EN giữ dưới VIL_nRST để reset | `source/esp32-s3-wroom-1-datasheet.pdf` tr.16 (bảng 4-6, hình 4-2) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Strapping | GPIO0 (pull-up yếu, 1), GPIO3 (floating), GPIO45 (pull-down yếu, 0), GPIO46 (pull-down yếu, 0). Chip lấy mẫu lúc reset; sau reset các chân thành IO thường | `source/esp32-s3-wroom-1-datasheet.pdf` tr.13, bảng 4-1 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Thời gian strapping | `tSU` tối thiểu 0 ms (nguồn ổn định trước khi EN lên); `tH` tối thiểu 3 ms (giữ mức strapping sau khi EN lên) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.14, bảng 4-2 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Boot mode | GPIO0 = 1: SPI Boot. GPIO0 = 0 và GPIO46 = 0: Joint Download Boot | `source/esp32-s3-wroom-1-datasheet.pdf` tr.14, bảng 4-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| IO35, IO36, IO37 | Nối với PSRAM octal, không dùng được cho việc khác | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, chú thích b | Đọc từ datasheet, chưa đo, 2026-12-09 |

## Giới hạn tuyệt đối và điều kiện vận hành

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Nhiệt độ bảo quản | −40 đến 105 °C | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ môi trường vận hành | Bản 65 °C (R8, R16V): −40 đến 65 °C. Bản 85 °C: đến 85 °C. Bản 105 °C: đến 105 °C | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ESD | HBM ±2000 V; CDM ±500 V | `source/esp32-s3-wroom-1-datasheet.pdf` tr.47, mục 12.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện dung chân | CIN typ 2 pF | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng vào | IIH, IIL tối đa 50 nA | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp chân vào tối đa | VDD + 0,3 V (VIH max); VIL min −0,3 V | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp chân IO47, IO48 | 3,3 V với N16R8 (chỉ bản R16V chạy 1,8 V ở hai chân này) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, chú thích c; tr.4, chú thích 7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VDD_SPI | 3,3 V trên module có PSRAM 3,3 V; mức cố định bằng eFuse, không phụ thuộc GPIO45 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.15, bảng 4-4; tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Flash và PSRAM trong module

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Flash, nguồn | VCC 2,7 đến 3,6 V (bản 3,3 V), typ 3,3 V | `source/esp32-s3-wroom-1-datasheet.pdf` tr.30, bảng 6-8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Flash, clock | FC (clock tối đa) ghi ở cột Min: 80 MHz (mặc định 80 MHz, không hỗ trợ auto suspend; 120 MHz hoặc auto suspend phải liên hệ Espressif) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.30, bảng 6-8; tr.4, chú thích 3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Flash, độ bền | 100 000 chu kỳ xóa/ghi; giữ dữ liệu tối thiểu 20 năm | `source/esp32-s3-wroom-1-datasheet.pdf` tr.30, bảng 6-8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Flash, thời gian | Ghi trang 0,8 ms typ (5 ms max); xóa sector 4 KB 70 ms typ (500 ms max); xóa khối 64 KB 0,3 s typ (3 s max); xóa chip 128 Mb 60 s typ (200 s max) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.30, bảng 6-8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| PSRAM, nguồn | VCC 2,7 đến 3,6 V (bản 3,3 V), typ 3,3 V | `source/esp32-s3-wroom-1-datasheet.pdf` tr.31, bảng 6-9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| PSRAM, clock | FC (clock tối đa) ghi ở cột Min: 80 MHz | `source/esp32-s3-wroom-1-datasheet.pdf` tr.31, bảng 6-9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| PSRAM, ECC | Bật ECC: nhiệt độ môi trường đến 85 °C, dung lượng dùng được giảm 1/16 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân PSRAM octal | IO35, IO36, IO37 nối PSRAM; các chân phụ của SPI cho flash không ra module (xem `pins.md`) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, chú thích b | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Mạch ngoài khuyến nghị

Hình 9-1 là mạch ứng dụng điển hình của datasheet. Các linh kiện dưới đây nằm ngoài module.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Tụ nguồn 3V3 | C1 = 22 µF và C3 = 0,1 µF từ VDD33 xuống GND, đặt ở nhánh cấp chân 3V3 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.41, hình 9-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng nguồn | Nguồn ngoài cấp tối thiểu 0,5 A | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Boot option | JP4 nối IO0 xuống GND để vào download mode | `source/esp32-s3-wroom-1-datasheet.pdf` tr.41, hình 9-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| USB | IO19 (D−) và IO20 (D+) nối ra đầu USB qua R6, R4 = 0 Ω; C5, C6 = TBD (tụ xuống GND, không có giá trị) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.41, hình 9-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| JTAG | IO39 (TCK), IO40 (TDO), IO41 (TDI), IO42 (TMS) ra JP2 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.41, hình 9-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| UART | TXD0, RXD0 ra JP1 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.41, hình 9-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thạch anh 32,768 kHz | X1 trên IO15, IO16, không lắp (NC), kèm C4, C7 = 12 pF (NC), ESR tối đa 70 kΩ | `source/esp32-s3-wroom-1-datasheet.pdf` tr.41, hình 9-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mạch RF, thạch anh 40 MHz, flash | Nằm trong module, không cần linh kiện ngoài | `source/esp32-s3-wroom-1-datasheet.pdf` tr.39, hình 8-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Kích thước và land pattern

Tất cả theo hình 10-1 (tr.42) và hình 11-1 (tr.45). Đơn vị mm. Gốc đo ghi rõ khi hình cho phép suy ra.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thân module | 18,0 ± 0,2 × 25,5 ± 0,2 mm, cao 3,1 ± 0,15 mm (PCB dày 0,8 mm) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.42, hình 10-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vỏ che (shield) | 15,8 × 17,6 mm, cách mép dưới 1,05 mm | `source/esp32-s3-wroom-1-datasheet.pdf` tr.42, hình 10-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vùng anten | Phần trên của module, 18 × 6 mm (6 mm tính từ mép trên module). Land pattern đánh dấu "Antenna Area", không có pad | `source/esp32-s3-wroom-1-datasheet.pdf` tr.45, hình 11-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bước chân | 1,27 mm | `source/esp32-s3-wroom-1-datasheet.pdf` tr.45, hình 11-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad cạnh trái và phải | 40 pad 1,5 × 0,9 mm (dài 1,5 mm vuông góc mép module, rộng 0,9 mm); tâm pad cách mép module 0,25 mm vào trong (pad nhô ra ngoài mép 0,5 mm) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.45, hình 11-1 (suy từ các kích thước 40 × 1,5; 40 × 0,9; 17,5; 0,5) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khoảng cách hai cột pad | 17,5 mm giữa tâm cột trái và tâm cột phải | `source/esp32-s3-wroom-1-datasheet.pdf` tr.45, hình 11-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vị trí pad cạnh trái | Chân 1 đến 14, tâm chân 1 cách mép trên module 7,49 mm, tâm chân 14 cách mép dưới 1,5 mm, 13 bước × 1,27 = 16,51 mm giữa tâm chân 1 và chân 14 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.45, hình 11-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad cạnh dưới | Chân 15 đến 26, 12 pad 1,5 × 0,9 mm xoay ngang, 11 bước × 1,27 = 13,97 mm; tâm chân 15 cách mép trái module 2,015 mm, tâm chân 26 cách mép phải 2,015 mm | `source/esp32-s3-wroom-1-datasheet.pdf` tr.45, hình 11-1; tr.42 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pad cạnh phải | Chân 27 đến 40; chân 27 ở dưới cùng, chân 40 ở trên cùng (cạnh anten) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.10, hình 3-1; tr.45 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chân 1 | Góc trên trái nhìn từ trên xuống, phía anten | `source/esp32-s3-wroom-1-datasheet.pdf` tr.10, hình 3-1; tr.45 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| EPAD (chân 41) | Lưới 3 × 3 pad vuông 0,9 × 0,9 mm, khe 0,5 mm, tổng 3,7 × 3,7 mm. Tâm cách mép trái module 7,5 mm và cách mép dưới 10,29 mm. Land pattern có via nhiệt vào GND | `source/esp32-s3-wroom-1-datasheet.pdf` tr.42, hình 10-1; tr.45, hình 11-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khoảng trống anten trên board | Datasheet chỉ đánh dấu "Keepout Zone" và vùng anten 18 × 6 mm, chi tiết khoảng trống chuyển sang tài liệu Hardware Design Guidelines của Espressif | `source/esp32-s3-wroom-1-datasheet.pdf` tr.10, hình 3-1; tr.46, mục 11.2 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khuyến nghị đặt module (ngoài datasheet) | Đặt phần anten nhô ra ngoài mép board, điểm cấp anten gần mép board. Nếu không nhô ra được: gần mép nhất có thể, cắt bỏ board hai bên và phía dưới anten; không đặt module giữa board rồi khoét bốn phía. Không để đồng, linh kiện, đường mạch ở vùng anten; thêm đồng đất và via GND dày gần anten. Trong vỏ máy: khoảng trống tối thiểu 15 mm quanh anten | https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/pcb-layout-design.html | Đọc từ tài liệu Espressif, không phải datasheet module, 2026-12-21 |

## Hàn và xử lý

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Lưu trữ | Túi chống ẩm, dưới 40 °C và 90 %RH không ngưng tụ. Mức MSL 3 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.47, mục 12.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sau khi mở túi | Phải hàn trong 168 giờ ở 25 ± 5 °C và 60 %RH; quá hạn phải sấy | `source/esp32-s3-wroom-1-datasheet.pdf` tr.47, mục 12.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Reflow | Chỉ một lần reflow, thiếc SAC305 không chì. Gia nhiệt trước 150–200 °C trong 60–120 s; tăng nhiệt 25 → 150 °C trong 60–90 s, 1–3 °C/s; trên 217 °C trong 60–90 s; nhiệt đỉnh 235–250 °C, giữ 30–70 s; làm nguội xuống dưới 180 °C với tốc độ −5 đến −1 °C/s | `source/esp32-s3-wroom-1-datasheet.pdf` tr.47, hình 12-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Siêu âm | Không để module gần thiết bị rung siêu âm (hàn siêu âm, bể rửa siêu âm): làm hỏng thạch anh trong module | `source/esp32-s3-wroom-1-datasheet.pdf` tr.48, mục 12.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## GPIO

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Mức vào | VIH tối thiểu 0,75 × VDD; VIL tối đa 0,25 × VDD (VDD = 3,3 V, 25 °C) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Mức ra | VOH tối thiểu 0,8 × VDD; VOL tối đa 0,1 × VDD | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Dòng chân | Source 40 mA, sink 28 mA (typ, `PAD_DRIVER` = 3) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| Pull-up, pull-down nội | 45 kΩ (typ) mỗi loại | `source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3 | Đọc từ datasheet, chưa đo, 2026-12-09 |
| USB | IO19 = USB_D−, IO20 = USB_D+ (chức năng mặc định, in đậm trong bảng 3-1). USB Serial/JTAG dùng PHY nội, ít hoặc không cần linh kiện ngoài | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11, bảng 3-1; tr.22–23 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| UART0 | RXD0 (chân 36) = GPIO44, TXD0 (chân 37) = GPIO43. Trong module có R3 = 499 Ω nối tiếp ở đường U0TXD (hình 8-1) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, bảng 3-1; tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Giao diện ngoại vi | 3 UART, 2 I2C (tới 400 kbit/s, 800 kbit/s tùy lực kéo lên), 2 I2S, 4 SPI (SPI2/SPI3 dùng được, SPI0/1 dành cho flash và PSRAM), USB OTG full-speed, USB Serial/JTAG, SD/MMC, LEDC, RMT, MCPWM, PCNT, TWAI. Mọi tín hiệu đi qua GPIO matrix; không phải chân nào của chip cũng ra module | `source/esp32-s3-wroom-1-datasheet.pdf` tr.17–25 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Bảng chân đầy đủ và ràng buộc chân: `pins.md` cùng thư mục.
