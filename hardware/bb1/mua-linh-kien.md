# BB1: danh sách mua linh kiện

Bo phát triển BB1: ESP32-S3 + module e-paper WeAct 3.7", chạy pin, một cổng USB-C cho sạc, nạp code và debug.
Mọi kết nối hàn cố định. Linh kiện thụ động cỡ 0805, tự hàn.

Giá linhkienchatluong lấy ngày 2026-12-07. Giá Shopee theo listing lúc chọn, có thể đổi.

## Đơn 1: Shopee


| ✓  | Linh kiện                                    | SL         | Giá    | Chọn biến thể / lưu ý                                                   | Link                                                                                                                                                                                                                                                                                    |
| ----- | ----------------------------------------------- | ------------ | --------- | ------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [ ] | ESP32-S3-WROOM-1 N16R8                        | 1 (nên 2) | 145.000 | Anten PCB in trên mạch, **không** lấy bản -1U                           | [Shopee](https://shopee.vn/M%C3%B4-%C4%91un-IoT-WiFi-l%C3%B5i-k%C3%A9p-ESP32-S3-1-N16R8-i.869927552.50272349868)                                                                                                                                                                        |
| [ ] | USBLC6-2SC6 (chống tĩnh điện USB)         | 1 túi     | 19.000  | Vỏ SOT23-6                                                                  | [Shopee](https://shopee.vn/IC-USBLC6-2SC6-B%E1%BA%A3o-V%E1%BB%87-Ch%E1%BB%91ng-T%C4%A9nh-%C4%90i%E1%BB%87n-USBLC62SC6-SOT23-6-UL26-i.100162131.45707353018)                                                                                                                             |
| [ ] | TP4056 (sạc pin)                             | 1 combo    | 60.000  | Chọn biến thể **TP4056**. DW01A, 8205A (SOT23-6) mua kèm làm dự phòng | [Shopee](https://shopee.vn/ASC4056-8205A-DW01A-Ch%C3%ADnh-h%C3%A3ng-(Combo-5-10-ic-b%E1%BA%A3o-v%E1%BB%87-pin-Lithium)-i.898903714.22928254377)                                                                                                                                         |
| [ ] | AO3401 (P-MOSFET, power path)                 | 1 túi     | 20.000  | Chọn **AO3401, mã in A19T**. A09T là AO3400, sai loại                    | [Shopee](https://shopee.vn/100-C%C3%81I-AO3401-AO3400-SI2301-SI2302-Mi%E1%BA%BFng-d%C3%A1n-%E1%BB%91ng-hi%E1%BB%87u-%E1%BB%A9ng-tr%C6%B0%E1%BB%9Dng-MOS-A19T-A09T-A1SH-A2SHOW-STO-23-N-Channnel-P-Channnel-SI2300-SI2306-AO3404-AO3407-AO3414-AO3415-AO3417-i.1278906093.26856704841)   |
| [ ] | RT9080-33GJ5 (LDO 3,3 V, 600 mA)              | 5          | ?       | SOT23-5. Nhận hàng: đo dòng không tải, khoảng vài µA là thật      | [Shoppe](https://shopee.vn/((5-20-chi%E1%BA%BFc)-Ch%C3%ADnh-h%C3%A3ng-RT9080-33GJ5-RT9080-In-l%E1%BB%A5a-2U-80X-B%E1%BB%99-%C4%91i%E1%BB%81u-ch%E1%BB%89nh-%C4%91i%E1%BB%87n-%C3%A1p-tuy%E1%BA%BFn-t%C3%ADnh-600mA-SOT23-5-i.1922281347.45867607896)                                    |
| [ ] | Pin LiPo 603450, 1200 mAh, có mạch bảo vệ | 1          | 66.000  | 6 × 34 × 50 mm. Cắt giắc, hàn dây vào bo                              | [Shopee](https://shopee.vn/M%E1%BA%A1ch-Pin-3.7v-ch%C3%ADnh-h%C3%A3ng-d%C3%B9ng-c%C3%B3-b%E1%BA%A3o-v%E1%BB%87-d%C3%B9ng-cho-tai-nghe-loa-bluetooth-%C4%91%E1%BB%93ng-h%E1%BB%93-%C4%91i%E1%BB%81u-khi%E1%BB%83n-b%C3%A0n-ph%C3%ADm-chu%E1%BB%99t-Mp3-MP4-GPS-i.1191630361.29039263661) |

Tạm tính: khoảng 310.000 + RT9080.

## Đơn 2: linhkienchatluong.vn

### Đầu nối, nút, lắp ráp


| ✓  | Linh kiện                             | Dùng cho                                                | Giá   | Link                                                                                                                                         |
| ----- | ---------------------------------------- | ---------------------------------------------------------- | -------- | ---------------------------------------------------------------------------------------------------------------------------------------------- |
| [ ] | Cổng USB Type-C 16P SMD (10 chiếc)   | Sạc, nạp code, debug. **Không** lấy loại 6P         | 12.000 | [Link](https://linhkienchatluong.vn/urlcong-usb/cong-usb-type-c-31-chan-dan-16p-smd-4-chot-cam-thang-10-chiec_sp1826_ct14999.aspx)           |
| [ ] | Diode SS34 SMA (10c)                   | Power path                                               | 5.500  | [Link](https://linhkienchatluong.vn/urldiode-schottky/1n5822-ss34-sma-diode-schottky-3a-40v-chinh-hang-mic-10c_sp571_ct1263.aspx)            |
| [ ] | Nút nhấn 4 chân 6x6x4.3mm SMD (10c) | A, B, BOOT, RESET                                        | 3.000  | [Link](https://linhkienchatluong.vn/url6x6mm-4-chan-dan-smd/nut-nhan-4-chan-6x6x43mm-smd-10-chiec_sp1716_ct1817.aspx)                        |
| [ ] | Công tắc gạt SS12D00G3 (10c)        | Bật/tắt nguồn                                         | 5.000  | [Link](https://linhkienchatluong.vn/urlcong-tac-gat/cong-tac-gat-ss12d00g3-1p2t-3-chan-10-chiec_sp703_ct1867.aspx)                           |
| [ ] | Module 8 LED WS2812B thẳng            | Gỡ lấy LED lẻ (khò khoảng 300 °C, nhanh)           | 18.000 | [Link](https://linhkienchatluong.vn/urlmodule-led/module-8-led-rgb-ws2812-loai-thang-ws2812b---5v_sp507_ct6394.aspx)                         |
| [ ] | Jump đực 1x40P cao 17mm (10c)        | Header màn 2×4, hàn xuyên                            | 25.000 | [Link](https://linhkienchatluong.vn/urljump-khoang-cach-chan-254mm/jump-duc-don-254mm-1x40p-cao-17mm-chan-thang-10-chiec_sp1779_ct4199.aspx) |
| [ ] | Jump đực 1x40P thường (10c)        | Hàn breakout                                            | 10.000 | [Link](https://linhkienchatluong.vn/urljump-khoang-cach-chan-254mm/jump-duc-don-254mm-1x40p-chan-thang-10-chiec_sp1779_ct1725.aspx)          |
| [ ] | Cọc đồng M3 10mm cái-cái (10c)    | Bắt màn lên bo. Chiều cao chốt sau khi đo breakout | 9.000  | [Link](https://linhkienchatluong.vn/urlcoc-dong-m3-cai-cai/coc-dong-m3-10mm-cai-cai-m3x10-10-chiec_sp1910_ct2162.aspx)                       |
| [ ] | Vít sắt M3 5mm (100c)                | Cọc đồng                                              | 12.000 | [Link](https://linhkienchatluong.vn/urlvit-sat---dai-oc-sat/vit-sat-m3-5mm-pm35-100-chiec_sp1907_ct7333.aspx)                                |

### Linh kiện thụ động 0805


| ✓  | Giá trị               | Dùng cho                              | Giá  | Link                                                                                                                                          |
| ----- | ------------------------- | ---------------------------------------- | ------- | ----------------------------------------------------------------------------------------------------------------------------------------------- |
| [ ] | R 0 Ω (50c)            | Điểm đo dòng                       | 3.000 | [Link](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-0r-1-50-chiec_sp1569_ct5271.aspx)                                 |
| [ ] | R 5,1 kΩ (50c)         | CC1, CC2 của USB-C                    | 3.000 | [Link](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-51k-1-50-chiec_sp1569_ct5363.aspx)                                |
| [ ] | R 10 kΩ (50c)          | Kéo lên chân EN                     | 3.000 | [Link](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-10k-1-50-chiec_sp1569_ct5370.aspx)                                |
| [ ] | R 100 kΩ (50c)         | Cổng AO3401                           | 3.000 | [Link](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-100k-1-50-chiec_sp1569_ct8463.aspx)                               |
| [ ] | R 2 kΩ (50c)           | PROG của TP4056 (sạc khoảng 580 mA) | 3.000 | [Link](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-2k-1-50-chiec_sp1569_ct8458.aspx)                                 |
| [ ] | R 1 kΩ (50c)           | LED báo sạc                          | 4.000 | [Link](https://linhkienchatluong.vn/urlloai-0805-sai-so-1/dien-tro-dan-0805-1k-1-50-chiec_sp1569_ct5346.aspx)                                 |
| [ ] | C 100 nF (10c)          | Lọc nguồn                            | 4.000 | [Link](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-104-100nf-50v-10-10-chiec_sp1608_ct14676.aspx)                                 |
| [ ] | C 1 µF (10c)           | RC chân EN, LDO                       | 4.000 | [Link](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-105-1uf-25v-10-10-chiec_sp1608_ct14696.aspx)                                   |
| [ ] | C 10 µF (10c)          | Vào/ra TP4056, LDO                    | 5.000 | [Link](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-106-10uf-25v-10-10-chiec_sp1608_ct14702.aspx)                                  |
| [ ] | C 22 µF (10c)          | Tụ lớn cạnh ESP32                   | 5.000 | [Link](https://linhkienchatluong.vn/urltu-dan-0805/tu-dan-0805-226-22uf-25v-20-10-chiec_sp1608_ct16943.aspx)                                  |
| [ ] | LED đỏ 0805 (10c)     | Đang sạc                             | 2.500 | [Link](https://linhkienchatluong.vn/urlled-dan-0805-smd/led-dan-0805-mau-do-chinh-hang-xinglight-10-chiec_sp1973_ct9919.aspx)                 |
| [ ] | LED xanh lá 0805 (10c) | Sạc đầy                             | 2.500 | [Link](https://linhkienchatluong.vn/urlled-dan-0805-smd/led-dan-0805-mau-xanh-la-tinh-khiet-chinh-hang-xinglight-10-chiec_sp1973_ct9920.aspx) |

Tạm tính: khoảng 151.000.

## Đã có sẵn

- Module e-paper WeAct 3.7" (header P1 2×4)
- Breakout MAX98357A, INMP441, BNO055, loa 8 Ω 1 W (lấy lại từ BB0)

## Chưa mua (đợi vẽ xong)

- Mạch in: JLCPCB, 5 bo 2 lớp, khoảng 2 USD cộng ship về VN.
- Số lượng tụ, điện trở chính xác: chốt khi xong schema. Các túi ở trên đã dư cho 1–2 bo.

Tổng (chưa tính ship, RT9080, mạch in): khoảng 460.000.
