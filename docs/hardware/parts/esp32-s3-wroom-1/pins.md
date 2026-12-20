# ESP32-S3-WROOM-1-N16R8: chân và ràng buộc chân

Datasheet: `source/esp32-s3-wroom-1-datasheet.pdf` (v1.8, 2026-03-02). Số trang `tr.N` là số trang in trên PDF, trùng số trang PDF.

## Bảng chân module

Nguồn bảng: `source/esp32-s3-wroom-1-datasheet.pdf` tr.11–12, bảng 3-1 (chức năng và loại chân), tr.10, hình 3-1 (thứ tự chân). Cột "Ghi chú" tổng hợp từ cùng bảng, chú thích b, c và bảng 4-1. Loại chân: P nguồn, I vào, I/O/T vào/ra/trở kháng cao. Cột chức năng: GPIO là chức năng mặc định của hầu hết chân; riêng IO19, IO20 mặc định là USB_D−, USB_D+, IO39–IO42 mặc định là MTCK, MTDO, MTDI, MTMS, RXD0 và TXD0 mặc định là U0RXD, U0TXD, theo phần chữ in đậm của bảng 3-1. Chân 28–30 mặc định do eFuse quyết định (tr.12, chú thích a). Datasheet không ghi cách nối chân GPIO khi không dùng.

Thứ tự chân (hình 3-1, nhìn từ trên xuống, anten ở phía trên): chân 1–14 cạnh trái từ trên xuống, chân 15–26 cạnh dưới từ trái sang phải, chân 27–40 cạnh phải từ dưới lên, chân 41 (EPAD) ở giữa.

| Chân | Tên | GPIO | Loại | Chức năng (bảng 3-1) | Ghi chú | Nguồn | Trạng thái |
|---|---|---|---|---|---|---|---|
| 1 | GND | — | P | Đất | Nối GND | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 2 | 3V3 | — | P | Nguồn 3,3 V (VDD33) | Nối nguồn 3,0–3,6 V | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 3 | EN | — | I | Cao: chip bật. Thấp: chip tắt | Không để hở; cần kéo lên và RC ngoài | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 4 | IO4 | GPIO4 | I/O/T | RTC_GPIO4, GPIO4, TOUCH4, ADC1_CH3 | RTC, ADC1 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 5 | IO5 | GPIO5 | I/O/T | RTC_GPIO5, GPIO5, TOUCH5, ADC1_CH4 | RTC, ADC1 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 6 | IO6 | GPIO6 | I/O/T | RTC_GPIO6, GPIO6, TOUCH6, ADC1_CH5 | RTC, ADC1 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 7 | IO7 | GPIO7 | I/O/T | RTC_GPIO7, GPIO7, TOUCH7, ADC1_CH6 | RTC, ADC1 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 8 | IO15 | GPIO15 | I/O/T | RTC_GPIO15, GPIO15, U0RTS, ADC2_CH4, XTAL_32K_P | RTC, ADC2; chân thạch anh 32 kHz (XTAL_32K_P) | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 9 | IO16 | GPIO16 | I/O/T | RTC_GPIO16, GPIO16, U0CTS, ADC2_CH5, XTAL_32K_N | RTC, ADC2; chân thạch anh 32 kHz (XTAL_32K_N) | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 10 | IO17 | GPIO17 | I/O/T | RTC_GPIO17, GPIO17, U1TXD, ADC2_CH6 | RTC, ADC2 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 11 | IO18 | GPIO18 | I/O/T | RTC_GPIO18, GPIO18, U1RXD, ADC2_CH7, CLK_OUT3 | RTC, ADC2 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 12 | IO8 | GPIO8 | I/O/T | RTC_GPIO8, GPIO8, TOUCH8, ADC1_CH7, SUBSPICS1 | RTC, ADC1 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 13 | IO19 | GPIO19 | I/O/T | RTC_GPIO19, GPIO19, U1RTS, ADC2_CH8, CLK_OUT2, USB_D- | RTC, ADC2; mặc định USB_D− | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 14 | IO20 | GPIO20 | I/O/T | RTC_GPIO20, GPIO20, U1CTS, ADC2_CH9, CLK_OUT1, USB_D+ | RTC, ADC2; mặc định USB_D+ | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 15 | IO3 | GPIO3 | I/O/T | RTC_GPIO3, GPIO3, TOUCH3, ADC1_CH2 | RTC, ADC1; chân strapping (JTAG source), floating | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 16 | IO46 | GPIO46 | I/O/T | GPIO46 | Không phải RTC; chân strapping, pull-down yếu | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 17 | IO9 | GPIO9 | I/O/T | RTC_GPIO9, GPIO9, TOUCH9, ADC1_CH8, FSPIHD, SUBSPIHD | RTC, ADC1 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 18 | IO10 | GPIO10 | I/O/T | RTC_GPIO10, GPIO10, TOUCH10, ADC1_CH9, FSPICS0, FSPIIO4, SUBSPICS0 | RTC, ADC1 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 19 | IO11 | GPIO11 | I/O/T | RTC_GPIO11, GPIO11, TOUCH11, ADC2_CH0, FSPID, FSPIIO5, SUBSPID | RTC, ADC2 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 20 | IO12 | GPIO12 | I/O/T | RTC_GPIO12, GPIO12, TOUCH12, ADC2_CH1, FSPICLK, FSPIIO6, SUBSPICLK | RTC, ADC2 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 21 | IO13 | GPIO13 | I/O/T | RTC_GPIO13, GPIO13, TOUCH13, ADC2_CH2, FSPIQ, FSPIIO7, SUBSPIQ | RTC, ADC2 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 22 | IO14 | GPIO14 | I/O/T | RTC_GPIO14, GPIO14, TOUCH14, ADC2_CH3, FSPIWP, FSPIDQS, SUBSPIWP | RTC, ADC2 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 23 | IO21 | GPIO21 | I/O/T | RTC_GPIO21, GPIO21 | RTC | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 24 | IO47 | GPIO47 | I/O/T | SPICLK_P_DIFF, GPIO47, SUBSPICLK_P_DIFF | Không RTC; 3,3 V với N16R8 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 25 | IO48 | GPIO48 | I/O/T | SPICLK_N_DIFF, GPIO48, SUBSPICLK_N_DIFF | Không RTC; 3,3 V với N16R8 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 26 | IO45 | GPIO45 | I/O/T | GPIO45 | Không RTC; chân strapping, pull-down yếu | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 27 | IO0 | GPIO0 | I/O/T | RTC_GPIO0, GPIO0 | RTC; chân strapping, pull-up yếu | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 28 | IO35 | GPIO35 | I/O/T | SPIIO6, GPIO35, FSPID, SUBSPID | Nối PSRAM octal, không dùng với N16R8 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 29 | IO36 | GPIO36 | I/O/T | SPIIO7, GPIO36, FSPICLK, SUBSPICLK | Nối PSRAM octal, không dùng với N16R8 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 30 | IO37 | GPIO37 | I/O/T | SPIDQS, GPIO37, FSPIQ, SUBSPIQ | Nối PSRAM octal, không dùng với N16R8 | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 31 | IO38 | GPIO38 | I/O/T | GPIO38, FSPIWP, SUBSPIWP | Không RTC | tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 32 | IO39 | GPIO39 | I/O/T | MTCK, GPIO39, CLK_OUT3, SUBSPICS1 | Không RTC; mặc định MTCK (JTAG) | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 33 | IO40 | GPIO40 | I/O/T | MTDO, GPIO40, CLK_OUT2 | Không RTC; mặc định MTDO (JTAG) | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 34 | IO41 | GPIO41 | I/O/T | MTDI, GPIO41, CLK_OUT1 | Không RTC; mặc định MTDI (JTAG) | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 35 | IO42 | GPIO42 | I/O/T | MTMS, GPIO42 | Không RTC; mặc định MTMS (JTAG) | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 36 | RXD0 | GPIO44 | I/O/T | U0RXD, GPIO44, CLK_OUT2 | Không RTC; UART0 RX, mặc định U0RXD | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 37 | TXD0 | GPIO43 | I/O/T | U0TXD, GPIO43, CLK_OUT1 | Không RTC; UART0 TX, mặc định U0TXD | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 38 | IO2 | GPIO2 | I/O/T | RTC_GPIO2, GPIO2, TOUCH2, ADC1_CH1 | RTC, ADC1 | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 39 | IO1 | GPIO1 | I/O/T | RTC_GPIO1, GPIO1, TOUCH1, ADC1_CH0 | RTC, ADC1 | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 40 | GND | — | P | Đất | Nối GND | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 41 | EPAD | — | P | Đất (pad nhiệt) | Nối GND; hàn không bắt buộc | tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Ràng buộc chung

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| GPIO không có trên module | Bảng 3-1 không có GPIO22–34. Flash trong module nối các đường SPICS0, SPICLK, SPID, SPIQ, SPIWP, SPIHD của chip (không ra chân module). Việc GPIO22–25 không tồn tại và GPIO26–32 là đường flash là kiến thức chung, datasheet module không nêu | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11–12, bảng 3-1 (không liệt kê); tr.39, hình 8-1 | Đọc từ datasheet, chưa đo, 2026-12-21 (bảng 3-1, hình 8-1); phần GPIO22–32: Kiến thức chung, chưa đối chiếu datasheet |
| PSRAM octal | IO35, IO36, IO37 nối PSRAM octal (N16R8), không dùng cho việc khác | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, chú thích b | Đọc từ datasheet, chưa đo, 2026-12-21 |
| IO47, IO48 | Mức 3,3 V với N16R8. Chỉ bản N16R16VA, WROOM-1U-N16R16VA dùng 1,8 V ở hai chân này | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, chú thích c; tr.4, chú thích 7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| IO38 đến IO42, IO47, IO48 với N16R8 | Datasheet không ghi ràng buộc nào khác ngoài chú thích b, c. IO39–IO42 mặc định là chân JTAG (MTCK, MTDO, MTDI, MTMS) | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11–12, bảng 3-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| IO43, IO44 | TXD0 (chân 37) là GPIO43 = U0TXD; RXD0 (chân 36) là GPIO44 = U0RXD. Mặc định ROM in log ra UART0 và USB Serial/JTAG | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, bảng 3-1; tr.15, mục 4.3 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| USB | GPIO19 = USB_D−, GPIO20 = USB_D+ (mặc định), dùng cho USB Serial/JTAG và USB OTG | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11, bảng 3-1; tr.22–23 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Strapping | GPIO0 (pull-up yếu, 1), GPIO3 (floating), GPIO45 (pull-down yếu, 0), GPIO46 (pull-down yếu, 0). Dùng được nhưng phải chú ý mức lúc reset | `source/esp32-s3-wroom-1-datasheet.pdf` tr.13, bảng 4-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| GPIO45 | Chọn điện áp VDD_SPI. Module có PSRAM: VDD_SPI cố định bằng eFuse, không phụ thuộc GPIO45 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.15, bảng 4-4; tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| GPIO3 | Chọn nguồn tín hiệu JTAG, chỉ có tác dụng khi eFuse EFUSE_STRAP_JTAG_SEL = 1 (và hai eFuse tắt JTAG = 0); mặc định mọi eFuse đều 0 nên GPIO3 bị bỏ qua. Chân không có điện trở kéo trong; khi dùng để chọn JTAG mức phải do mạch ngoài định, không được để trở kháng cao | `source/esp32-s3-wroom-1-datasheet.pdf` tr.15, mục 4.4; tr.16, bảng 4-5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Wake-up deep sleep | Chân RTC_GPIO trong bảng 3-1 là GPIO0–21 (chân 4–15, 17–23, 27, 38, 39). Việc "chỉ RTC GPIO đánh thức được deep sleep" không có trong datasheet module | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11–12, bảng 3-1 (cột chức năng) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ADC1 | ADC1_CH0 đến CH9 trên GPIO1–10 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11–12, bảng 3-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ADC2 | ADC2_CH0 đến CH9 trên GPIO11–20. ADC2 cũng do Wi-Fi dùng; driver oneshot của ESP-IDF có cơ chế bảo vệ giữa Wi-Fi và ADC2 và có thể trả `ESP_ERR_TIMEOUT`. Datasheet module không nói về việc này | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11–12, bảng 3-1; https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/adc/adc_oneshot.html (mục Hardware Limitations) | Đọc từ datasheet, chưa đo, 2026-12-21 (bảng 3-1); Đọc từ tài liệu ESP-IDF bản latest, chưa đối chiếu v6.1, 2026-12-21 (driver) |

Tóm lại, theo bảng 3-1:

- Không dùng GPIO22–25 (không tồn tại), GPIO26–32 (flash), GPIO33–37 (PSRAM octal; GPIO33, GPIO34 không ra chân module).
- GPIO0, GPIO3, GPIO45, GPIO46 là chân strapping (chip đọc lúc khởi động để chọn chế độ). Dùng được nhưng phải chú ý mức kéo lên/xuống.
- GPIO19/20 là USB D-/D+ (console USB Serial/JTAG).
- Chân đánh thức deep sleep phải là RTC GPIO (GPIO0–21).
- Đo pin phải dùng ADC1 (GPIO1–10), vì ADC2 (GPIO11–20) tranh với WiFi.

## Kiểm GPIO1, GPIO2, GPIO8, GPIO13, GPIO14

| GPIO | Chân module | RTC | ADC | Touch | Chức năng khác | Nguồn | Trạng thái |
|---|---|---|---|---|---|---|---|
| GPIO1 | 39 | RTC_GPIO1 | ADC1_CH0 | TOUCH1 | — | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, bảng 3-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| GPIO2 | 38 | RTC_GPIO2 | ADC1_CH1 | TOUCH2 | — | `source/esp32-s3-wroom-1-datasheet.pdf` tr.12, bảng 3-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| GPIO8 | 12 | RTC_GPIO8 | ADC1_CH7 | TOUCH8 | SUBSPICS1 | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11, bảng 3-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| GPIO13 | 21 | RTC_GPIO13 | ADC2_CH2 | TOUCH13 | FSPIQ, FSPIIO7, SUBSPIQ | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11, bảng 3-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| GPIO14 | 22 | RTC_GPIO14 | ADC2_CH3 | TOUCH14 | FSPIWP, FSPIDQS, SUBSPIWP | `source/esp32-s3-wroom-1-datasheet.pdf` tr.11, bảng 3-1 | Đọc từ datasheet, chưa đo, 2026-12-21 |

GPIO1, GPIO2, GPIO8 đo được bằng ADC1. GPIO13, GPIO14 thuộc ADC2, không nên dùng để đo analog khi Wi-Fi chạy. Cả năm chân đều là RTC GPIO, đánh thức được deep sleep.

## GPIO46

- Không phải RTC GPIO, nên không đánh thức được deep sleep.
- Là chân strapping, mặc định có pull-down yếu lúc reset. GPIO0 = 0 và GPIO46 = 0 thì vào download mode.
  GPIO46 cũng liên quan tới in ROM log.
- Nối nút có điện trở kéo lên ngoài vào GPIO46 (kéo lên 1 lúc reset) trong khi GPIO0 đang ở 0 thì chip không vào được
  download mode. Chỉ dùng điện trở kéo lên trong (bật bằng phần mềm) thì không bị.

Nguồn: `source/esp32-s3-wroom-1-datasheet.pdf` tr.13–14 (bảng 4-1, 4-3: GPIO0 = 0 và GPIO46 = 0 vào Joint Download Boot; GPIO46 chọn in ROM log); esptool, mục Boot Mode Selection cho ESP32-S3 (hành vi khi có điện trở kéo lên ngoài).
