# Board BB1: bo phát triển

Bo carrier 2 lớp, tự hàn. Module ESP32-S3-WROOM-1 hàn thẳng lên bo; màn WeAct 3.7" và các breakout hàn chết, không dùng header cái. Một cổng USB-C vừa sạc pin vừa nạp code, debug qua USB Serial/JTAG (GPIO19, GPIO20); không có chip USB-UART. Linh kiện nguồn là IC rời mua ở VN.

Thông số từng linh kiện: `docs/hardware/parts/<thư-mục>/overview.md`, đối chiếu datasheet trong `source/` cùng thư mục.

## Linh kiện

Có = đã có trong tay · Schema = đã vẽ vào schema · PCB = đã đặt footprint · Hàn = đã hàn lên bo. LKCL = linhkienchatluong.vn. SL ghi `~` là ước lượng, chốt khi xong schema.

| # | Linh kiện | SL/bo | Mua VN | Giá VN | LCSC | Có | Schema | PCB | Hàn | Ghi chú |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | ESP32-S3-WROOM-1-N16R8 | 1 | [Shopee](https://shopee.vn/M%C3%B4-%C4%91un-IoT-WiFi-l%C3%B5i-k%C3%A9p-ESP32-S3-1-N16R8-i.869927552.50272349868) | 145.000 | [C2913202](https://www.lcsc.com/product-detail/C2913202.html) | [ ] | [ ] | [ ] | [ ] | Anten PCB, không lấy bản -1U |
| 2 | LDO RT9080-33GJ5 (600 mA) | 1 | [Shopee](https://shopee.vn/((5-20-chi%E1%BA%BFc)-Ch%C3%ADnh-h%C3%A3ng-RT9080-33GJ5-RT9080-In-l%E1%BB%A5a-2U-80X-B%E1%BB%99-%C4%91i%E1%BB%81u-ch%E1%BB%89nh-%C4%91i%E1%BB%87n-%C3%A1p-tuy%E1%BA%BFn-t%C3%ADnh-600mA-SOT23-5-i.1922281347.45867607896) | ? | [C841192](https://www.lcsc.com/product-detail/C841192.html) | [ ] | [ ] | [ ] | [ ] | Hàng Shopee: thử VOUT 3,3 V, Iq vài µA trước khi hàn. Chân 4 (NC) nối đồng GND rộng có via để tản nhiệt |
| 3 | Sạc pin TP4056 | 1 | [Shopee combo](https://shopee.vn/ASC4056-8205A-DW01A-Ch%C3%ADnh-h%C3%A3ng-(Combo-5-10-ic-b%E1%BA%A3o-v%E1%BB%87-pin-Lithium)-i.898903714.22928254377) | 60.000 | [C16581](https://www.lcsc.com/product-detail/C16581.html) | [ ] | [ ] | [ ] | [ ] | Chọn biến thể TP4056. Footprint ESOP-8 (dùng được cả SOP-8) |
| 4 | Chống tĩnh điện USBLC6-2SC6 | 1 | [Shopee](https://shopee.vn/IC-USBLC6-2SC6-B%E1%BA%A3o-V%E1%BB%87-Ch%E1%BB%91ng-T%C4%A9nh-%C4%90i%E1%BB%87n-USBLC62SC6-SOT23-6-UL26-i.100162131.45707353018) | 19.000 | [C7519](https://www.lcsc.com/product-detail/C7519.html) | [ ] | [ ] | [ ] | [ ] | SOT23-6 |
| 5 | P-MOSFET AO3401 | 2 | [Shopee](https://shopee.vn/100-C%C3%81I-AO3401-AO3400-SI2301-SI2302-Mi%E1%BA%BFng-d%C3%A1n-%E1%BB%91ng-hi%E1%BB%87u-%E1%BB%A9ng-tr%C6%B0%E1%BB%9Dng-MOS-A19T-A09T-A1SH-A2SHOW-STO-23-N-Channnel-P-Channnel-SI2300-SI2306-AO3404-AO3407-AO3414-AO3415-AO3417-i.1278906093.26856704841) | 20.000 | [C15127](https://www.lcsc.com/product-detail/C15127.html) | [ ] | [ ] | [ ] | [ ] | Mã in A19T (A09T là AO3400, sai). Power path + công tắc tải |
| 6 | Diode Schottky SS34 SMA | 1 | [LKCL](https://linhkienchatluong.vn/urldiode-schottky/1n5822-ss34-sma-diode-schottky-3a-40v-chinh-hang-mic-10c_sp571_ct1263.aspx) | 5.500 | [C8678](https://www.lcsc.com/product-detail/C8678.html) | [ ] | [ ] | [ ] | [ ] | Power path |
| 7 | LED RGB WS2812B 5050 | 1 | [LKCL module 8 LED](https://linhkienchatluong.vn/urlmodule-led/module-8-led-rgb-ws2812-loai-thang-ws2812b---5v_sp507_ct6394.aspx) | 18.000 | [C114586](https://www.lcsc.com/product-detail/C114586.html) | [ ] | [ ] | [ ] | [ ] | Chỉ dùng debug. VDD lấy 5 V từ VBUS (trong spec 3,7–5,3 V), chỉ sáng khi cắm USB; không tốn pin khi ngủ. Hàng VN: khò gỡ từ module, khoảng 300 °C, nhanh |
| 8 | Cổng USB-C 16P SMD | 1 | [LKCL](https://linhkienchatluong.vn/urlcong-usb/cong-usb-type-c-31-chan-dan-16p-smd-4-chot-cam-thang-10-chiec_sp1826_ct14999.aspx) | 12.000 | [C165948](https://www.lcsc.com/product-detail/C165948.html) | [ ] | [ ] | [ ] | [ ] | Không lấy loại 6P. Đo hàng VN trước khi vẽ footprint |
| 9 | Nút nhấn 6×6 SMD 4 chân | 4 | [LKCL](https://linhkienchatluong.vn/url6x6mm-4-chan-dan-smd/nut-nhan-4-chan-6x6x43mm-smd-10-chiec_sp1716_ct1817.aspx) | 3.000 | [C127509](https://www.lcsc.com/product-detail/C127509.html) | [ ] | [ ] | [ ] | [ ] | A, B, BOOT, RESET |
| 10 | Công tắc gạt nguồn | 1 | [LKCL SS12D00G3](https://linhkienchatluong.vn/urlcong-tac-gat/cong-tac-gat-ss12d00g3-1p2t-3-chan-10-chiec_sp703_ct1867.aspx) | 5.000 | [C22355741](https://www.lcsc.com/product-detail/C22355741.html) | [ ] | [ ] | [ ] | [ ] | SS-12D00-G3, xuyên lỗ 3 chân, 0,5 A 24 V DC. Không lấy MSK12C02 (50 mA). Gạt chân EN của RT9080 (SYS hoặc GND), không nằm trên đường dòng |
| 11 | Pin LiPo 603450 1200 mAh | 1 | [Shopee](https://shopee.vn/M%E1%BA%A1ch-Pin-3.7v-ch%C3%ADnh-h%C3%A3ng-d%C3%B9ng-c%C3%B3-b%E1%BA%A3o-v%E1%BB%87-d%C3%B9ng-cho-tai-nghe-loa-bluetooth-%C4%91%E1%BB%93ng-h%E1%BB%93-%C4%91i%E1%BB%81u-khi%E1%BB%83n-b%C3%A0n-ph%C3%ADm-chu%E1%BB%99t-Mp3-MP4-GPS-i.1191630361.29039263661) | 66.000 | — | [ ] | [ ] | [ ] | [ ] | 6 × 34 × 50 mm, có mạch bảo vệ. Cắt giắc, hàn dây vào pad BAT± |
| 12 | R 0 Ω 0805 | 3 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-0r-1-50-chiec_sp1569_ct5271.aspx) | 3.000 | [C17477](https://www.lcsc.com/product-detail/C17477.html) | [ ] | [ ] | [ ] | [ ] | Điểm đo dòng: sau BAT, 3V3 vào ESP32, `3V3_PERIPH` |
| 13 | R 1 kΩ 0805 | 3 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-1k-1-50-chiec_sp1569_ct5346.aspx) | 4.000 | [C17513](https://www.lcsc.com/product-detail/C17513.html) | [ ] | [ ] | [ ] | [ ] | LED báo sạc; nối tiếp dây data WS2812B |
| 14 | R 2 kΩ 0805 | 1 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-2k-1-50-chiec_sp1569_ct8458.aspx) | 3.000 | [C17604](https://www.lcsc.com/product-detail/C17604.html) | [ ] | [ ] | [ ] | [ ] | PROG TP4056. Dòng sạc 550 mA theo công thức, 580 mA theo bảng (`tp4056/source/tp4056-datasheet.pdf` tr.9); dải 495–605 mA theo VPROG 0,9–1,1 V |
| 15 | R 5,1 kΩ 0805 | 2 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-51k-1-50-chiec_sp1569_ct5363.aspx) | 3.000 | [C27834](https://www.lcsc.com/product-detail/C27834.html) | [ ] | [ ] | [ ] | [ ] | CC1, CC2, mỗi chân một con |
| 16 | R 10 kΩ 0805 | 4 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-10k-1-50-chiec_sp1569_ct5370.aspx) | 3.000 | [C17414](https://www.lcsc.com/product-detail/C17414.html) | [ ] | [ ] | [ ] | [ ] | Kéo lên chân EN và GPIO0 của ESP32; kéo gate AO3401 power path xuống GND; nối tiếp GPIO14 (soft-start load switch) |
| 17 | R 100 kΩ 0805 | 3 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-100k-1-50-chiec_sp1569_ct8463.aspx) | 3.000 | [C17407](https://www.lcsc.com/product-detail/C17407.html) | [ ] | [ ] | [ ] | [ ] | Kéo gate AO3401 load switch lên 3V3; kéo EN của RT9080 xuống GND; nhánh trên cầu chia dò VBUS |
| 18 | C 100 nF 0805 | 7 | [LKCL](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-104-100nf-50v-10-10-chiec_sp1608_ct14676.aspx) | 4.000 | [C49678](https://www.lcsc.com/product-detail/C49678.html) | [ ] | [ ] | [ ] | [ ] | Lọc nguồn: ESP32, WS2812B, màn, 3 breakout, chân ADC đo pin |
| 19 | C 1 µF 0805 | 1 | [LKCL](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-105-1uf-25v-10-10-chiec_sp1608_ct14696.aspx) | 4.000 | [C28323](https://www.lcsc.com/product-detail/C28323.html) | [ ] | [ ] | [ ] | [ ] | RC chân EN của ESP32 |
| 20 | C 10 µF 0805 | 4 | [LKCL](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-106-10uf-25v-10-10-chiec_sp1608_ct14702.aspx) | 5.000 | [C15850](https://www.lcsc.com/product-detail/C15850.html) | [ ] | [ ] | [ ] | [ ] | Vào/ra TP4056, LDO |
| 21 | C 22 µF 0805 | 1 | [LKCL](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-226-22uf-25v-20-10-chiec_sp1608_ct16943.aspx) | 5.000 | [C45783](https://www.lcsc.com/product-detail/C45783.html) | [ ] | [ ] | [ ] | [ ] | Tụ lớn cạnh ESP32 |
| 22 | LED đỏ 0805 | 1 | [LKCL](https://linhkienchatluong.vn/urlled-dan-0805-smd/led-dan-0805-mau-do-chinh-hang-xinglight-10-chiec_sp1973_ct9919.aspx) | 2.500 | [C84256](https://www.lcsc.com/product-detail/C84256.html) | [ ] | [ ] | [ ] | [ ] | Đang sạc |
| 23 | LED xanh lá 0805 | 1 | [LKCL](https://linhkienchatluong.vn/urlled-dan-0805-smd/led-dan-0805-mau-xanh-la-tinh-khiet-chinh-hang-xinglight-10-chiec_sp1973_ct9920.aspx) | 2.500 | [C2297](https://www.lcsc.com/product-detail/C2297.html) | [ ] | [ ] | [ ] | [ ] | Sạc đầy |
| 24 | Header đực 2,54 cao 17 mm | 8 chân | [LKCL](https://linhkienchatluong.vn/urljump-khoang-cach-chan-254mm/jump-duc-don-254mm-1x40p-cao-17mm-chan-thang-10-chiec_sp1779_ct4199.aspx) | 25.000 | — | [ ] | [ ] | [ ] | [ ] | Màn 2×4, hàn xuyên. Chiều dài khớp cọc đồng |
| 25 | Header đực 2,54 thường | 32 chân | [LKCL](https://linhkienchatluong.vn/urljump-khoang-cach-chan-254mm/jump-duc-don-254mm-1x40p-chan-thang-10-chiec_sp1779_ct1725.aspx) | 10.000 | [C2337](https://www.lcsc.com/product-detail/C2337.html) | [ ] | [ ] | [ ] | [ ] | Hàn chết breakout (8 + 7 + 6 chân) và hàng header mở rộng 11 chân |
| 26 | Cọc đồng M3 cái-cái | 4 | [LKCL 10 mm](https://linhkienchatluong.vn/urlcoc-dong-m3-cai-cai/coc-dong-m3-10mm-cai-cai-m3x10-10-chiec_sp1910_ct2162.aspx) | 9.000 | — | [ ] | — | [ ] | [ ] | Chiều cao chốt sau khi đo breakout |
| 27 | Vít sắt M3 5 mm | 8 | [LKCL](https://linhkienchatluong.vn/urlvit-sat---dai-oc-sat/vit-sat-m3-5mm-pm35-100-chiec_sp1907_ct7333.aspx) | 12.000 | — | [ ] | — | — | [ ] | |
| 28 | Module e-paper WeAct 3.7" | 1 | — | — | — | [x] | [ ] | [ ] | [ ] | Header P1 2×4 |
| 29 | Breakout MAX98357A | 1 | — | — | — | [x] | [ ] | [ ] | [ ] | Lấy lại từ BB0 |
| 30 | Breakout INMP441 | 1 | — | — | — | [x] | [ ] | [ ] | [ ] | Lấy lại từ BB0 |
| 31 | Breakout BNO055 | 1 | — | — | — | [x] | [ ] | [ ] | [ ] | Lấy lại từ BB0 |
| 32 | Loa 8 Ω | 1 | — | — | — | [x] | [ ] | — | [ ] | Dùng loa có sẵn, công suất chưa xác định (ảnh shop ghi 3 W). Nối vào terminal vít của MAX98357A, không vẽ vào schema |
| 33 | (Dự phòng) DW01A + FS8205A | 0 | Shopee combo (#3) | — | [C351410](https://www.lcsc.com/product-detail/C351410.html), [C2830320](https://www.lcsc.com/product-detail/C2830320.html) | [ ] | — | — | — | Pin đã có mạch bảo vệ, không dùng |
| 34 | Mạch in BB1 (JLCPCB, 2 lớp) | 1 | — | khoảng 2 USD/5 bo + ship | — | [ ] | — | [ ] | — | Đặt khi vẽ xong |
| 35 | R 150 kΩ 0805 | 1 | ? | ? | ? | [ ] | [ ] | [ ] | [ ] | Nhánh dưới cầu chia dò VBUS |
| 36 | R 1 MΩ 0805 | 2 | ? | ? | ? | [ ] | [ ] | [ ] | [ ] | Cầu chia đo pin BAT/2 vào ADC1 |
| 37 | C 47 nF 0805 | 1 | ? | ? | ? | [ ] | [ ] | [ ] | [ ] | Giữa gate và source AO3401 load switch (soft-start) |

## Lưu ý riêng của board này

### LED WS2812B chỉ dùng để debug

VDD của WS2812B lấy 5 V từ VBUS, nên LED chỉ có nguồn khi cắm USB. Khi rút USB, ESP32 vẫn chạy bằng pin. Lúc đó DIN không được lên 3,3 V, vì chân DIN chỉ chịu tối đa VDD + 0,7 V (`docs/hardware/parts/ws2812/source/ws2812b-datasheet.pdf` tr.2). Board chặn cấp ngược bằng hai lớp:

| Lớp | Cách làm | Thông số |
|---|---|---|
| Mạch | R 1 kΩ (#13) nối tiếp dây data, đặt sát DIN | Cấp ngược tối đa khoảng 2,6 mA, tính theo (3,3 V − 0,7 V) / 1 kΩ. Datasheet WS2812B không có điện trở trên mạch mẫu (tr.4) |
| Mức logic | DIN nhận thẳng mức 3,3 V của GPIO, không có level shifter | VIH tối thiểu của WS2812B là 2,7 V ở VDD = 5 V (`docs/hardware/parts/ws2812/source/ws2812b-datasheet.pdf` tr.2). VOH tối thiểu của ESP32-S3 là 0,8 × 3,3 V = 2,64 V (`docs/hardware/parts/esp32-s3-wroom-1/overview.md`), thiếu 60 mV ở trường hợp xấu nhất. LED chỉ dùng debug nên chấp nhận; kiểm trên bo thật |
| Mạch | Cầu chia dò VBUS: R 100 kΩ (#17) từ VBUS xuống GPIO, R 150 kΩ (#35) từ GPIO xuống GND | VBUS 4,75–5,25 V cho ra 2,85–3,15 V. Mức này nằm trên VIH tối thiểu 2,475 V (0,75 × 3,3 V) và dưới mức tối đa VDD + 0,3 V = 3,6 V (`docs/hardware/parts/esp32-s3-wroom-1/source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3) |
| Firmware | Chỉ gửi dữ liệu LED khi GPIO dò VBUS ở mức cao. VBUS xuống thấp: kéo GPIO data về mức thấp | |

Dây data dùng GPIO48, dò VBUS dùng GPIO2 (bảng "Chân" bên dưới).

### Kiểm trước khi hàn

| Kiểm | Cách | Đạt khi |
|---|---|---|
| Dòng sạc TP4056 hàng Shopee (combo ghi ASC4056) | R 2 kΩ ở PROG, pin thật, ampe kế nối tiếp BAT | Nằm trong 495–605 mA (`docs/hardware/parts/tp4056/overview.md`) |
| WS2812B gỡ từ module LKCL | VDD 5 V, DIN mức 3,3 V từ ESP32 qua R 1 kΩ, gửi vài màu | Đúng màu, không nháy sai. Sai thì LED là bản đời cũ VIH = 0,7 × VDD |
| RT9080 hàng Shopee | Cấp 4,2 V vào VIN, EN nối VIN, không tải | VOUT 3,3 V, Iq vài µA |
| Cầu hàn SB1, SB2 của module WeAct | Đồng hồ thông mạch | Không cùng nối (`docs/hardware/parts/weact-epaper-3.7/electrical.md`) |

### Lưu ý PCB

- RT9080 (TSOT-23-5) không có đế tản nhiệt. Khi cắm USB, SYS khoảng 4,6 V: tải trung bình 100 mA tỏa khoảng 0,13 W; đỉnh 600 mA tỏa khoảng 0,78 W nhưng chỉ kéo dài vài ms (WiFi TX). Nối chân 4 (NC) vào đồng GND lớp trên rộng, nhiều via xuống GND lớp dưới (`docs/hardware/parts/rt9080/overview.md`).
- TP4056: EPAD hàn GND, đồng tản nhiệt rộng.

## Nguồn

| Khối | Mạch | Lý do |
|---|---|---|
| USB-C | CC1, CC2 mỗi chân một R 5,1 kΩ (#15) xuống GND. D+, D− qua USBLC6-2SC6 (#4) tới GPIO20, GPIO19. Chân VBUS của USBLC6-2SC6 nối VBUS | Một cổng vừa sạc vừa nạp code |
| Sạc | TP4056 (#3): VCC nối VBUS, PROG qua R 2 kΩ (#14) xuống GND, TEMP nối GND, CE nối VCC, EPAD hàn GND có đồng tản nhiệt rộng. Tụ 10 µF (#20) ở VCC và ở BAT | Pin đã có mạch bảo vệ, không cần DW01A |
| LED sạc | CHRG: VBUS → R 1 kΩ → LED đỏ → CHRG. STDBY: VBUS → R 1 kΩ → LED xanh lá → STDBY. Không nối GPIO | Firmware biết USB qua GPIO dò VBUS, biết mức pin qua ADC |
| Pin | Hai pad BAT+, BAT− có lỗ giữ dây ở mặt sau bo | Pin dán sau bo |
| Power path | VBUS → SS34 (#6) → SYS. BAT → AO3401 (#5) → SYS: drain nối BAT, source nối SYS, gate nối VBUS và R 10 kΩ xuống GND | Cắm USB: tải chạy từ VBUS, pin chỉ nhận dòng sạc. Rút USB: gate về GND, AO3401 dẫn |
| LDO | RT9080-33 (#2): VIN nối SYS, VOUT ra 3V3. Tụ 10 µF ở VIN và ở VOUT | |
| Công tắc nguồn | SS12D00G3 (#10): chân giữa nối EN của RT9080, hai chân bên nối SYS và GND. R 100 kΩ kéo EN xuống GND | Công tắc không chịu dòng tải. Tắt máy vẫn sạc được. EN không được hở lúc gạt |
| Load switch | AO3401 thứ hai: source nối 3V3, drain ra `3V3_PERIPH`, gate có R 100 kΩ lên 3V3 và tụ 47 nF giữa gate và source, gate nối GPIO14 qua R 10 kΩ nối tiếp. GPIO14 mức thấp: bật, gate còn 0,3 V nên VGS khoảng −3 V | Cắt hẳn dòng của 3 breakout khi deep sleep. GPIO hở khi ngủ thì R kéo lên giữ AO3401 tắt |
| Đo pin | BAT → R 1 MΩ → GPIO1 → R 1 MΩ → GND, tụ 100 nF từ GPIO1 xuống GND | Dòng rò khoảng 2,1 µA ở 4,2 V. Tụ giữ áp cho ADC lấy mẫu |
| Đo dòng | R 0 Ω (#12) ở ba chỗ: sau BAT+, nhánh 3V3 vào ESP32, nhánh `3V3_PERIPH` | Gỡ R 0 Ω, nối ampe kế vào hai pad |

| Net | Nối gì |
|---|---|
| VBUS | USB-C, TP4056 VCC, SS34, gate AO3401 power path, LED sạc, VDD WS2812B, cầu chia dò VBUS |
| BAT | TP4056 BAT, pad BAT+, AO3401 power path, cầu chia đo pin |
| SYS | SS34, AO3401 power path, RT9080 VIN, công tắc nguồn |
| 3V3 | RT9080 VOUT, ESP32, màn, load switch, header mở rộng |
| `3V3_PERIPH` | BNO055, INMP441, MAX98357A |

Cầu chia dò VBUS dùng 100k/150k. Khi công tắc tắt mà vẫn cắm USB, ESP32 không có nguồn nhưng GPIO2 vẫn nhận áp từ VBUS. Dòng chảy vào ESP32 qua diode ESD bị giới hạn còn khoảng 50 µA (5 V / 100 kΩ), thay vì khoảng 0,5 mA.

Ngân sách dòng 3V3: RT9080 cấp tối đa 600 mA, giới hạn dòng tối thiểu 610 mA (`docs/hardware/parts/rt9080/overview.md`). ESP32 đỉnh WiFi TX 355 mA (`docs/hardware/parts/esp32-s3-wroom-1/overview.md`); MAX98357A cùng chạy trên 3V3 qua `3V3_PERIPH`. Dropout tối đa 0,53 V ở 600 mA, nên khi chạy pin dưới khoảng 3,8 V lúc tải đỉnh, 3V3 có thể tụt. Firmware không phát loa trong lúc WiFi truyền.

R kéo gate AO3401 power path là 10 kΩ, không phải 100 kΩ, vì dòng rò ngược của SS34. Khi rút USB, SS34 chịu áp ngược khoảng 4 V từ SYS và rò sang nút VBUS: khoảng 1,4 µA ở 25 °C, khoảng 80 µA ở 75 °C (`docs/hardware/parts/ss34/overview.md`, hình 2). Với 100 kΩ song song cầu chia 250 kΩ (71,4 kΩ), 80 µA đủ đẩy VBUS lên tới mức SYS: GPIO2 báo nhầm có USB, ext0 đánh thức máy liên tục, và gate AO3401 bị kéo lên làm nhánh pin tắt. Với 10 kΩ (9,6 kΩ tổng), 80 µA chỉ cho khoảng 0,8 V. Giá: 0,5 mA từ VBUS khi cắm USB.

Load switch có soft-start: R 10 kΩ nối tiếp GPIO14 và tụ 47 nF giữa gate và source làm gate xuống chậm (hằng số thời gian khoảng 0,5 ms). AO3401 chỉ khoảng 55 mΩ khi dẫn; bật ngay thì tụ trên 3 breakout nạp từ tụ 10 µF ở VOUT của RT9080, 3V3 sụt và ESP32 có thể brownout. Tụ trên các breakout chưa rõ giá trị.

Khi cắt `3V3_PERIPH`, firmware phải chuyển chân I2C và I2S sang hi-Z hoặc mức thấp trước. Nếu không, GPIO cấp ngược nguồn vào breakout qua chân data.

## Chân

| Chức năng | GPIO | Ghi chú |
|---|---|---|
| Màn SCK, MOSI, CS, DC | GPIO4, GPIO5, GPIO6, GPIO7 | Giữ như BB0 |
| Màn RST, BUSY | GPIO15, GPIO16 | Giữ như BB0 |
| I2C SDA, SCL | GPIO17, GPIO18 | BNO055 |
| I2S BCLK, WS | GPIO9, GPIO10 | Dùng chung: mic SCK và loa BCLK; mic WS và loa LRC |
| I2S mic DIN, loa DOUT | GPIO11, GPIO12 | INMP441 SD, MAX98357A DIN |
| WS2812B DIN | GPIO48 | Qua R 1 kΩ |
| Nút A | GPIO8 | RTC GPIO, nối GND khi bấm, pull-up trong |
| Nút B | GPIO13 | RTC GPIO, nối GND khi bấm, pull-up trong |
| Đo pin | GPIO1 | ADC1 |
| Dò VBUS | GPIO2 | RTC GPIO, cắm USB đánh thức được máy |
| Load switch | GPIO14 | RTC GPIO, mức thấp bật `3V3_PERIPH` |
| BOOT | GPIO0 | Nút nối GND, R 10 kΩ lên 3V3 |
| RESET | EN | R 10 kΩ lên 3V3, tụ 1 µF xuống GND, nút nối GND |
| USB D−, D+ | GPIO19, GPIO20 | USB Serial/JTAG |
| Header mở rộng | GPIO21, GPIO38–42, GPIO43 (U0TXD), GPIO44 (U0RXD), GPIO47 | Một hàng 1×11, thêm 3V3 và GND |

Không dùng GPIO3, GPIO45, GPIO46 (chân strapping).

## Breakout

| Breakout | Chân nối | Chân để hở |
|---|---|---|
| GY-BNO055 | VIN nối `3V3_PERIPH`, GND, SCL, SDA, ADD nối GND (địa chỉ 0x28) | INT, BOOT, REST |
| INMP441 | VDD nối `3V3_PERIPH`, GND, SCK, WS, SD, L/R nối GND (kênh trái) | |
| MAX98357A | Vin nối `3V3_PERIPH`, GND, LRC, BCLK, DIN | GAIN (9 dB), SD (board kéo lên sẵn) |
| Màn WeAct 3.7" | Header 2×4: VCC nối 3V3, GND, BUSY, RES, D/C, CS, SCL, SDA | |

Mỗi breakout và màn có một tụ 100 nF sát chân nguồn trên BB1. Thứ tự chân breakout: `parts/<breakout>/overview.md`.

## Schema

Project KiCad 10 ở `hardware/bb1/`: một sheet A3 (`bb1.kicad_sch`), chia vùng theo khối. Trong vùng nối bằng dây, giữa các vùng nối bằng net label và ký hiệu nguồn. Không sửa tay file này: mạch khai báo ở `gen/netlist.py`, vị trí và dây ở `gen/gen_sch.py`; chạy `python gen_sch.py` để sinh lại, script tự so netlist KiCad với `netlist.py`.

| Vùng | Nội dung |
|---|---|
| Cổng USB-C | USB-C, R CC, USBLC6-2SC6 |
| Sạc pin | TP4056, LED sạc, pad pin, R 0 Ω đo dòng pin |
| Power path | SS34, AO3401 |
| LDO 3,3 V + công tắc nguồn | RT9080, SS12D00G3, R 0 Ω đo dòng ESP32 |
| MCU | ESP32-S3-WROOM-1, tụ 3V3 |
| Load switch | AO3401, soft-start, R 0 Ω đo dòng `3V3_PERIPH` |
| Đo pin, dò VBUS | Hai cầu chia điện trở |
| LED RGB debug | WS2812B |
| RESET, BOOT, nút A/B | 4 nút nhấn |
| Màn, IMU, mic, loa | Header 2×4, GY-BNO055, INMP441, MAX98357A |
| Header mở rộng, lỗ bắt | Hàng 1×11, 4 lỗ M3 |
