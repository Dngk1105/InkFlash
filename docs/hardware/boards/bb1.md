# Board BB1: bo phát triển

Bo carrier 2 lớp, tự hàn. Module ESP32-S3-WROOM-1 hàn thẳng lên bo; màn WeAct 3.7" và các breakout hàn chết, không dùng header cái. Một cổng USB-C vừa sạc pin vừa nạp code, debug qua USB Serial/JTAG (GPIO19, GPIO20); không có chip USB-UART. Linh kiện nguồn là IC rời mua ở VN.

Thông số từng linh kiện: `docs/hardware/parts/<thư-mục>/overview.md`, đối chiếu datasheet trong `source/` cùng thư mục.

## Linh kiện

Có = đã có trong tay · Schema = đã vẽ vào schema · PCB = đã đặt footprint · Hàn = đã hàn lên bo. LKCL = linhkienchatluong.vn. SL ghi `~` là ước lượng, chốt khi xong schema.

| # | Linh kiện | SL/bo | Mua VN | Giá VN | LCSC | Có | Schema | PCB | Hàn | Ghi chú |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | ESP32-S3-WROOM-1-N16R8 | 1 | [Shopee](https://shopee.vn/M%C3%B4-%C4%91un-IoT-WiFi-l%C3%B5i-k%C3%A9p-ESP32-S3-1-N16R8-i.869927552.50272349868) | 145.000 | [C2913202](https://www.lcsc.com/product-detail/C2913202.html) | [ ] | [ ] | [ ] | [ ] | Anten PCB, không lấy bản -1U |
| 2 | LDO RT9080-33GJ5 (600 mA) | 1 | [Shopee](https://shopee.vn/((5-20-chi%E1%BA%BFc)-Ch%C3%ADnh-h%C3%A3ng-RT9080-33GJ5-RT9080-In-l%E1%BB%A5a-2U-80X-B%E1%BB%99-%C4%91i%E1%BB%81u-ch%E1%BB%89nh-%C4%91i%E1%BB%87n-%C3%A1p-tuy%E1%BA%BFn-t%C3%ADnh-600mA-SOT23-5-i.1922281347.45867607896) | ? | [C841192](https://www.lcsc.com/product-detail/C841192.html) | [ ] | [ ] | [ ] | [ ] | Hàng Shopee: thử VOUT 3,3 V, Iq vài µA trước khi hàn |
| 3 | Sạc pin TP4056 | 1 | [Shopee combo](https://shopee.vn/ASC4056-8205A-DW01A-Ch%C3%ADnh-h%C3%A3ng-(Combo-5-10-ic-b%E1%BA%A3o-v%E1%BB%87-pin-Lithium)-i.898903714.22928254377) | 60.000 | [C16581](https://www.lcsc.com/product-detail/C16581.html) | [ ] | [ ] | [ ] | [ ] | Chọn biến thể TP4056. Footprint ESOP-8 (dùng được cả SOP-8) |
| 4 | Chống tĩnh điện USBLC6-2SC6 | 1 | [Shopee](https://shopee.vn/IC-USBLC6-2SC6-B%E1%BA%A3o-V%E1%BB%87-Ch%E1%BB%91ng-T%C4%A9nh-%C4%90i%E1%BB%87n-USBLC62SC6-SOT23-6-UL26-i.100162131.45707353018) | 19.000 | [C7519](https://www.lcsc.com/product-detail/C7519.html) | [ ] | [ ] | [ ] | [ ] | SOT23-6 |
| 5 | P-MOSFET AO3401 | 2 | [Shopee](https://shopee.vn/100-C%C3%81I-AO3401-AO3400-SI2301-SI2302-Mi%E1%BA%BFng-d%C3%A1n-%E1%BB%91ng-hi%E1%BB%87u-%E1%BB%A9ng-tr%C6%B0%E1%BB%9Dng-MOS-A19T-A09T-A1SH-A2SHOW-STO-23-N-Channnel-P-Channnel-SI2300-SI2306-AO3404-AO3407-AO3414-AO3415-AO3417-i.1278906093.26856704841) | 20.000 | [C15127](https://www.lcsc.com/product-detail/C15127.html) | [ ] | [ ] | [ ] | [ ] | Mã in A19T (A09T là AO3400, sai). Power path + công tắc tải |
| 6 | Diode Schottky SS34 SMA | 1 | [LKCL](https://linhkienchatluong.vn/urldiode-schottky/1n5822-ss34-sma-diode-schottky-3a-40v-chinh-hang-mic-10c_sp571_ct1263.aspx) | 5.500 | [C8678](https://www.lcsc.com/product-detail/C8678.html) | [ ] | [ ] | [ ] | [ ] | Power path |
| 7 | LED RGB WS2812B 5050 | 1 | [LKCL module 8 LED](https://linhkienchatluong.vn/urlmodule-led/module-8-led-rgb-ws2812-loai-thang-ws2812b---5v_sp507_ct6394.aspx) | 18.000 | [C114586](https://www.lcsc.com/product-detail/C114586.html) | [ ] | [ ] | [ ] | [ ] | Chỉ dùng debug. VDD lấy 5 V từ VBUS (trong spec 3,7–5,3 V), chỉ sáng khi cắm USB; không tốn pin khi ngủ. Hàng VN: khò gỡ từ module, khoảng 300 °C, nhanh |
| 8 | Cổng USB-C 16P SMD | 1 | [LKCL](https://linhkienchatluong.vn/urlcong-usb/cong-usb-type-c-31-chan-dan-16p-smd-4-chot-cam-thang-10-chiec_sp1826_ct14999.aspx) | 12.000 | [C165948](https://www.lcsc.com/product-detail/C165948.html) | [ ] | [ ] | [ ] | [ ] | Không lấy loại 6P. Đo hàng VN trước khi vẽ footprint |
| 9 | Nút nhấn 6×6 SMD 4 chân | 4 | [LKCL](https://linhkienchatluong.vn/url6x6mm-4-chan-dan-smd/nut-nhan-4-chan-6x6x43mm-smd-10-chiec_sp1716_ct1817.aspx) | 3.000 | [C127509](https://www.lcsc.com/product-detail/C127509.html) | [ ] | [ ] | [ ] | [ ] | A, B, BOOT, RESET |
| 10 | Công tắc gạt nguồn | 1 | [LKCL SS12D00G3](https://linhkienchatluong.vn/urlcong-tac-gat/cong-tac-gat-ss12d00g3-1p2t-3-chan-10-chiec_sp703_ct1867.aspx) | 5.000 | [C22355741](https://www.lcsc.com/product-detail/C22355741.html) | [ ] | [ ] | [ ] | [ ] | SS-12D00-G3, xuyên lỗ 3 chân, 0,5 A 24 V DC. Không lấy MSK12C02 (50 mA). Chưa chốt: công tắc điều khiển EN của RT9080 |
| 11 | Pin LiPo 603450 1200 mAh | 1 | [Shopee](https://shopee.vn/M%E1%BA%A1ch-Pin-3.7v-ch%C3%ADnh-h%C3%A3ng-d%C3%B9ng-c%C3%B3-b%E1%BA%A3o-v%E1%BB%87-d%C3%B9ng-cho-tai-nghe-loa-bluetooth-%C4%91%E1%BB%93ng-h%E1%BB%93-%C4%91i%E1%BB%81u-khi%E1%BB%83n-b%C3%A0n-ph%C3%ADm-chu%E1%BB%99t-Mp3-MP4-GPS-i.1191630361.29039263661) | 66.000 | — | [ ] | [ ] | [ ] | [ ] | 6 × 34 × 50 mm, có mạch bảo vệ. Cắt giắc, hàn dây vào pad BAT± |
| 12 | R 0 Ω 0805 | ~3 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-0r-1-50-chiec_sp1569_ct5271.aspx) | 3.000 | [C17477](https://www.lcsc.com/product-detail/C17477.html) | [ ] | [ ] | [ ] | [ ] | Điểm đo dòng |
| 13 | R 1 kΩ 0805 | ~3 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-1k-1-50-chiec_sp1569_ct5346.aspx) | 4.000 | [C17513](https://www.lcsc.com/product-detail/C17513.html) | [ ] | [ ] | [ ] | [ ] | LED báo sạc; nối tiếp dây data WS2812B |
| 14 | R 2 kΩ 0805 | 1 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-2k-1-50-chiec_sp1569_ct8458.aspx) | 3.000 | [C17604](https://www.lcsc.com/product-detail/C17604.html) | [ ] | [ ] | [ ] | [ ] | PROG TP4056, sạc khoảng 580 mA |
| 15 | R 5,1 kΩ 0805 | 2 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-51k-1-50-chiec_sp1569_ct5363.aspx) | 3.000 | [C27834](https://www.lcsc.com/product-detail/C27834.html) | [ ] | [ ] | [ ] | [ ] | CC1, CC2, mỗi chân một con |
| 16 | R 10 kΩ 0805 | ~3 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-10k-1-50-chiec_sp1569_ct5370.aspx) | 3.000 | [C17414](https://www.lcsc.com/product-detail/C17414.html) | [ ] | [ ] | [ ] | [ ] | Kéo lên chân EN của ESP32; nhánh trên cầu chia dò VBUS |
| 17 | R 100 kΩ 0805 | ~2 | [LKCL](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-100k-1-50-chiec_sp1569_ct8463.aspx) | 3.000 | [C17407](https://www.lcsc.com/product-detail/C17407.html) | [ ] | [ ] | [ ] | [ ] | Cổng AO3401 |
| 18 | C 100 nF 0805 | ~6 | [LKCL](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-104-100nf-50v-10-10-chiec_sp1608_ct14676.aspx) | 4.000 | [C49678](https://www.lcsc.com/product-detail/C49678.html) | [ ] | [ ] | [ ] | [ ] | Lọc nguồn |
| 19 | C 1 µF 0805 | ~2 | [LKCL](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-105-1uf-25v-10-10-chiec_sp1608_ct14696.aspx) | 4.000 | [C28323](https://www.lcsc.com/product-detail/C28323.html) | [ ] | [ ] | [ ] | [ ] | RC chân EN, LDO |
| 20 | C 10 µF 0805 | ~4 | [LKCL](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-106-10uf-25v-10-10-chiec_sp1608_ct14702.aspx) | 5.000 | [C15850](https://www.lcsc.com/product-detail/C15850.html) | [ ] | [ ] | [ ] | [ ] | Vào/ra TP4056, LDO |
| 21 | C 22 µF 0805 | 1 | [LKCL](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-226-22uf-25v-20-10-chiec_sp1608_ct16943.aspx) | 5.000 | [C45783](https://www.lcsc.com/product-detail/C45783.html) | [ ] | [ ] | [ ] | [ ] | Tụ lớn cạnh ESP32 |
| 22 | LED đỏ 0805 | 1 | [LKCL](https://linhkienchatluong.vn/urlled-dan-0805-smd/led-dan-0805-mau-do-chinh-hang-xinglight-10-chiec_sp1973_ct9919.aspx) | 2.500 | [C84256](https://www.lcsc.com/product-detail/C84256.html) | [ ] | [ ] | [ ] | [ ] | Đang sạc |
| 23 | LED xanh lá 0805 | 1 | [LKCL](https://linhkienchatluong.vn/urlled-dan-0805-smd/led-dan-0805-mau-xanh-la-tinh-khiet-chinh-hang-xinglight-10-chiec_sp1973_ct9920.aspx) | 2.500 | [C2297](https://www.lcsc.com/product-detail/C2297.html) | [ ] | [ ] | [ ] | [ ] | Sạc đầy |
| 24 | Header đực 2,54 cao 17 mm | 8 chân | [LKCL](https://linhkienchatluong.vn/urljump-khoang-cach-chan-254mm/jump-duc-don-254mm-1x40p-cao-17mm-chan-thang-10-chiec_sp1779_ct4199.aspx) | 25.000 | — | [ ] | [ ] | [ ] | [ ] | Màn 2×4, hàn xuyên. Chiều dài khớp cọc đồng |
| 25 | Header đực 2,54 thường | ~30 chân | [LKCL](https://linhkienchatluong.vn/urljump-khoang-cach-chan-254mm/jump-duc-don-254mm-1x40p-chan-thang-10-chiec_sp1779_ct1725.aspx) | 10.000 | [C2337](https://www.lcsc.com/product-detail/C2337.html) | [ ] | [ ] | [ ] | [ ] | Hàn chết breakout |
| 26 | Cọc đồng M3 cái-cái | 4 | [LKCL 10 mm](https://linhkienchatluong.vn/urlcoc-dong-m3-cai-cai/coc-dong-m3-10mm-cai-cai-m3x10-10-chiec_sp1910_ct2162.aspx) | 9.000 | — | [ ] | — | [ ] | [ ] | Chiều cao chốt sau khi đo breakout |
| 27 | Vít sắt M3 5 mm | 8 | [LKCL](https://linhkienchatluong.vn/urlvit-sat---dai-oc-sat/vit-sat-m3-5mm-pm35-100-chiec_sp1907_ct7333.aspx) | 12.000 | — | [ ] | — | — | [ ] | |
| 28 | Module e-paper WeAct 3.7" | 1 | — | — | — | [x] | [ ] | [ ] | [ ] | Header P1 2×4 |
| 29 | Breakout MAX98357A | 1 | — | — | — | [x] | [ ] | [ ] | [ ] | Lấy lại từ BB0 |
| 30 | Breakout INMP441 | 1 | — | — | — | [x] | [ ] | [ ] | [ ] | Lấy lại từ BB0 |
| 31 | Breakout BNO055 | 1 | — | — | — | [x] | [ ] | [ ] | [ ] | Lấy lại từ BB0 |
| 32 | Loa 8 Ω 1 W | 1 | — | — | — | [x] | [ ] | — | [ ] | Nối dây vào MAX98357A |
| 33 | (Dự phòng) DW01A + FS8205A | 0 | Shopee combo (#3) | — | [C351410](https://www.lcsc.com/product-detail/C351410.html), [C2830320](https://www.lcsc.com/product-detail/C2830320.html) | [ ] | — | — | — | Pin đã có mạch bảo vệ, không dùng |
| 34 | Mạch in BB1 (JLCPCB, 2 lớp) | 1 | — | khoảng 2 USD/5 bo + ship | — | [ ] | — | [ ] | — | Đặt khi vẽ xong |
| 35 | R 15 kΩ 0805 | 1 | ? | ? | [C17475](https://www.lcsc.com/product-detail/C17475.html) | [ ] | [ ] | [ ] | [ ] | Nhánh dưới cầu chia dò VBUS |

## Lưu ý riêng của board này

### LED WS2812B chỉ dùng để debug

VDD của WS2812B lấy 5 V từ VBUS, nên LED chỉ có nguồn khi cắm USB. Khi rút USB, ESP32 vẫn chạy bằng pin. Lúc đó DIN không được lên 3,3 V, vì chân DIN chỉ chịu tối đa VDD + 0,7 V (`docs/hardware/parts/ws2812/source/ws2812b-datasheet.pdf` tr.2). Board chặn cấp ngược bằng hai lớp:

| Lớp | Cách làm | Thông số |
|---|---|---|
| Mạch | R 1 kΩ (#13) nối tiếp dây data, đặt sát DIN | Cấp ngược tối đa khoảng 2,6 mA, tính theo (3,3 V − 0,7 V) / 1 kΩ. Datasheet WS2812B không có điện trở trên mạch mẫu (tr.4) |
| Mạch | Cầu chia dò VBUS: R 10 kΩ (#16) từ VBUS xuống GPIO, R 15 kΩ (#35) từ GPIO xuống GND | VBUS 4,75–5,25 V cho ra 2,85–3,15 V. Mức này nằm trên VIH tối thiểu 2,475 V (0,75 × 3,3 V) và dưới mức tối đa VDD + 0,3 V = 3,6 V (`docs/hardware/parts/esp32-s3-wroom-1/source/esp32-s3-wroom-1-datasheet.pdf` tr.27, bảng 6-3) |
| Firmware | Chỉ gửi dữ liệu LED khi GPIO dò VBUS ở mức cao. VBUS xuống thấp: kéo GPIO data về mức thấp | |

GPIO cho dây data và GPIO dò VBUS chưa chốt.
