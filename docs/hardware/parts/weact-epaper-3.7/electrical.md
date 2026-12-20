# Module e-paper WeAct 3.7": điện

Nguồn cấp, mức logic, dòng tiêu thụ và các giới hạn môi trường. Số điện áp cao (±15 V, ±20 V) do module tự tạo, không phải cấp từ ngoài.

## Ví dụ

Cấp 3,3 V từ DevKit vào chân VCC và để module ở cấu hình 3,3 V. Theo spec, dòng điển hình lúc làm mới là 6 mA và full refresh mất khoảng 2 s, nên một lần tốn khoảng 12 mA·s, tức khoảng 0,003 mAh (12 chia 3600). Đây là số tính từ spec, chưa đo trên máy. Màn nằm yên giữa hai lần làm mới thì gần như không tốn điện; controller ở deep sleep tốn điển hình 1 µA, tối đa 5 µA.

## Nguồn cấp module


| Hạng mục                                  | Giá trị                                                        | Nguồn                         | Trạng thái    |
| --------------------------------------------- | ------------------------------------------------------------------ | -------------------------------- | ----------------- |
| Điện áp vào chân VCC, hàn SB4 + SB5   | 3,3–5 V; đi qua LDO ME6231A33M3G, ra 3,3 V                     | Bản vẽ hình dạng; sơ đồ | Đã xác nhận |
| Điện áp vào chân VCC, hàn SB3         | Chỉ 3,3 V; bỏ qua LDO, VCC nối thẳng vào rail 3,3 V         | Bản vẽ hình dạng; sơ đồ | Đã xác nhận |
| Mức logic I/O                              | 3,3 V                                                            | Bản vẽ hình dạng           | Đã xác nhận |
| Cầu hàn nào đang hàn sẵn trên module | SB1,2,4,5                                                        | Người dùng                  | Đã xác nhận |
| Không hàn SB3 cùng lúc SB4/SB5          | Hai đường cùng nối vào rail 3,3 V (suy luận từ sơ đồ) | Sơ đồ                       | Đã xác nhận |
| Cầu hàn SB1 và SB2 cùng hàn | Sơ đồ nối SB1 (BS xuống GND) và SB2 (BS lên VDD33) song song sau R9; hàn cả hai thì VDD33 nối thẳng GND. Danh sách "SB1,2,4,5" ở trên cần kiểm tra lại bằng đồng hồ (`pins.md`) | Sơ đồ | Đọc từ sơ đồ, chưa đo, 2026-12-21 |
| Sơ đồ đường nguồn | VCC (net VDD) → SB5 → VIN của U1; VOUT của U1 → SB4 → VDD33; SB3 nối thẳng VDD với VDD33 (song song LDO) | Sơ đồ (1 trang) | Đọc từ sơ đồ, chưa đo, 2026-12-21 |
| Điện áp vào chân VCC, tối đa theo LDO | LDO chịu tối đa 18 V khi hoạt động, 20 V tuyệt đối (qua SB4 + SB5); không có bảo vệ ngược cực hay quá áp nào khác trên module | LDO tr.4–5; sơ đồ | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp trên VDD33 khi VCC = 3,3 V, hàn SB4 + SB5 | LDO ở trong vùng dropout: điện áp rơi 125 mV điển hình tại 100 mA, nên VDD33 thấp hơn 3,3 V một chút (khoảng 3,2 V ở 100 mA, gần 3,3 V ở vài mA); vẫn nằm trong 2,3–3,6 V của panel và UC8253 | LDO tr.1, tr.5 (số dropout); tính từ datasheet | Tính từ datasheet, chưa đo, 2026-12-21 |
| Điện áp trên VDD33 khi cấp VCC cao hơn 3,6 V và hàn SB3 | Vượt dải 2,3–3,6 V của panel và UC8253 (xem mục Panel và controller); SB3 chỉ dùng với 3,3 V | GDEY037T03 tr.27; UC8253 tr.59; sơ đồ | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng đỉnh qua VCC khi làm mới | Datasheet không ghi dòng tối đa (chỉ có dòng điển hình 6 mA tại VCI = 3,0 V); mạch tăng áp có cuộn 47 µH, cảm biến dòng R2 2,2 Ω | GDEY037T03 tr.27; sơ đồ | Datasheet không ghi |
| Tụ lọc trên module | Phía VCC (net VDD): C4 100 nF, C5 10 µF. Phía VDD33: C3 10 µF (sát ra của U1), C9 100 nF (sát J1). Tất cả 0402 | Sơ đồ | Đọc từ sơ đồ, chưa đo, 2026-12-21 |

## LDO ME6231A33M3G (trên module)

Gói SOT23-3. Chân: 1 = VSS (GND), 2 = VOUT, 3 = VIN (LDO tr.3; sơ đồ U1 ghi cùng thứ tự). Bản A33 không có chân CE: LDO luôn bật. Mạch ứng dụng khuyến nghị dùng tụ vào và tụ ra 10 µF gốm (X7R/X5R) (LDO tr.2); module dùng C5 10 µF phía VIN (cùng C4 100 nF) và C3 10 µF phía VOUT.

| Thông số | Giá trị | Nguồn | Trạng thái |
| --- | --- | --- | --- |
| Điện áp ra | 3,3 V, chính xác ±1 % (0,99 đến 1,01 × VOUT) tại IOUT = 10 mA, VIN = VOUT + 1 V | LDO tr.1, tr.5 | Đã xác nhận |
| Dòng ra tối đa | 500 mA (VIN = 4,3 V, VOUT = 3,3 V) | LDO tr.1, tr.5 | Đã xác nhận |
| Giới hạn dòng ra | 780 mA điển hình (dòng đỉnh), mạch giới hạn kiểu foldback | LDO tr.1, tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp rơi (dropout) | 125 mV điển hình tại IOUT = 100 mA (VOUT ≥ 3,0 V); datasheet không ghi tối đa | LDO tr.1, tr.5 | Đã xác nhận |
| Dải điện áp vào hoạt động | 3–18 V | LDO tr.1, tr.5 | Đã xác nhận |
| Điện áp vào tuyệt đối tối đa | −0,3 đến 20 V; dòng ra tối đa 600 mA | LDO tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng tự tiêu thụ | 1,8 µA điển hình, 3,6 µA tối đa (VIN = VOUT + 1 V) | LDO tr.1, tr.5 | Đã xác nhận (điển hình); tối đa đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng chờ (stand-by) | 0 µA điển hình, 0,2 µA tối đa khi VCE = 0 V; bản A33 không có chân CE nên không dùng được | LDO tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điều chỉnh tải | 7 mV điển hình, 20 mV tối đa (1 mA ≤ IOUT ≤ 100 mA) | LDO tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điều chỉnh đường vào | 0,05 %/V điển hình (IOUT = 30 mA, VOUT + 1 V ≤ VIN ≤ 18 V) | LDO tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tỉ lệ triệt nhiễu nguồn (PSRR) | 76 dB tại 100 Hz, 65 dB tại 1 kHz, 45 dB tại 10 kHz (IOUT = 10 mA) | LDO tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bảo vệ nhiệt | Tắt ở 165 °C, hồi 20 °C | LDO tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ môi trường hoạt động; lưu kho; mối nối tối đa | −40 đến +85 °C; −55 đến +150 °C; −40 đến +150 °C | LDO tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Công suất tiêu tán, nhiệt trở (SOT23-3) | 0,54 W tại 25 °C; θJA 230 °C/W | LDO tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước thân SOT23-3 | D 2,8–3,1 mm, E 2,6–3,1 mm, E1 1,5–1,8 mm, cao A 1,05–1,45 mm, bước chân e 0,95 mm; chân 1 và 2 ở một cạnh, chân 3 ở cạnh đối diện | LDO tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Điện áp rơi tăng theo dòng tải (125 mV ở 100 mA). Khi VCC thấp hơn 3,3 V cộng điện áp rơi, VDD33 bằng VCC trừ điện áp rơi, nên ở tải vài mA của panel VDD33 chỉ thấp hơn VCC vài mV (tính từ datasheet, chưa đo).

## Panel và controller


| Thông số                        | Giá trị                                                             | Nguồn       | Trạng thái    |
| ----------------------------------- | ----------------------------------------------------------------------- | -------------- | ----------------- |
| VCI của panel                     | 2,3 / 3,0 / 3,6 V (nhỏ nhất / điển hình / lớn nhất)            | GDEY037T03 tr.27  | Đã xác nhận |
| VDD, VDDIO của UC8253            | 2,3 / 3,3 / 3,6 V                                                     | UC8253 tr.59 | Đã xác nhận |
| Dòng khi đang làm mới         | Điển hình 6 mA tại VCI = 3,0 V; spec không ghi tối đa              | GDEY037T03 tr.27  | Đã xác nhận |
| Dòng deep sleep (mất RAM)        | Điển hình 1 µA, tối đa 5 µA                                       | GDEY037T03 tr.27  | Đã xác nhận |
| Dòng sleep (giữ RAM)              | Điển hình 25 µA                                                  | GDEY037T03 tr.27  | Đã xác nhận |
| Công suất điển hình               | 18 mW tại VCI = 3,0 V                                            | GDEY037T03 tr.27  | Đã xác nhận |
| Thời gian làm mới theo spec       | Full 2 s, fast 1,5 s, partial 0,3 s ở 25 °C                       | GDEY037T03 tr.27  | Đã xác nhận |
| Mức vào cao tối thiểu         | 0,8 × VCI                                                          | GDEY037T03 tr.27  | Đã xác nhận |
| Mức vào thấp tối đa          | 0,2 × VCI                                                          | GDEY037T03 tr.27  | Đã xác nhận |
| VCI, VDD của panel tuyệt đối tối đa | VCI −0,3 đến +6,0 V; chân vào −0,3 đến VCI + 0,3 V | GDEY037T03 tr.27 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| UC8253 tuyệt đối tối đa | VDD, VDDIO, VDDA −0,3 đến +6,0 V; chân số −0,3 đến VDDIO + 0,3 V; VGH −0,3 đến +22 V, VGL −22 đến +0,3 V; VGH − VGL tối đa 42 V; VSH +16 V, VSL −16 V | UC8253 tr.58 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| UC8253 mức vào/ra logic | VIH tối thiểu 0,8 × VDDIO; VIL tối đa 0,2 × VDDIO; VOH tối thiểu 0,8 × VDDIO (IOH = 400 µA); VOL tối đa 0,2 × VDDIO (IOL = −400 µA); dòng rò vào ±1 µA | UC8253 tr.59 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Công suất deep sleep | 0,003 mW tại VCI = 3,0 V | GDEY037T03 tr.27 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Mức ra (gồm chân BUSY): cao tối thiểu 0,8 × VCI, thấp tối đa 0,2 × VCI ở dòng 400 µA (GDEY037T03 tr.27).

## Điện áp cao do module tạo

Controller có bộ tăng áp bên trong, cộng với mạch ngoài (cuộn 47 µH, MOSFET AO3402, ba diode B5819W, tụ 1 µF) nâng 3,3 V lên các mức dưới đây.


| Rail                                         | Giá trị mặc định              | Cách chỉnh                                      | Nguồn           |
| ---------------------------------------------- | ------------------------------------ | --------------------------------------------------- | ------------------ |
| VGH (điện áp cực cổng, bật TFT)        | +20 V                              | Lệnh `0x01` byte 2, từ ±20 V xuống ±10 V     | UC8253 tr.16     |
| VGL (điện áp cực cổng, tắt TFT)        | −20 V                             | Cùng lệnh                                       | UC8253 tr.16     |
| VSH (đẩy điểm ảnh đen/trắng, dương) | +15 V (mặc định thanh ghi `3F`) | Lệnh `0x01`, từ +2,4 V tới +15 V, bước 0,2 V | UC8253 tr.16–17 |
| VSL (đẩy điểm ảnh, âm)                 | −15 V (mặc định)               | Lệnh `0x01`, từ −2,4 V tới −15 V             | UC8253 tr.16–17 |
| VDHR (điểm ảnh đỏ)                      | +5,0 V (mặc định `0D`)          | Lệnh `0x01`; module đen trắng không dùng     | UC8253 tr.16–18 |

Linh kiện mạch tăng áp trên module (sơ đồ): cuộn L1 47 µH; MOSFET Q1 AO3402 (SOT23-3); diode D1, D2, D3 B5819W SL (SOD323); R1 100 kΩ (0402, cổng Q1 xuống GND); R2 2,2 Ω (0603, cảm biến dòng nguồn Q1); tụ C1, C6, C7, C8 1 µF (0402); C12 100 pF không lắp (NC). Rail E_VGH và E_VGL còn có tụ C7 và C1 (1 µF) về GND. Nguồn: sơ đồ. Trạng thái: `Đọc từ sơ đồ, chưa đo, 2026-12-21`.

Các mức này còn được chương trình sóng (LUT) lưu trong OTP đặt lại theo từng dải nhiệt độ (UC8253 tr.52); xem `waveform.md`.

## Giới hạn môi trường và tuổi thọ


| Thông số                             | Giá trị                                                                          | Nguồn                    |
| ---------------------------------------- | ------------------------------------------------------------------------------------ | --------------------------- |
| Điện áp logic tuyệt đối tối đa | −0,3 tới 6,0 V                                                                 | GDEY037T03 tr.27; UC8253 tr.58 |
| Nhiệt độ hoạt động               | 0–50 °C                                                                          | GDEY037T03 tr.27               |
| Nhiệt độ lưu kho                 | −25–70 °C                                                                       | GDEY037T03 tr.27               |
| Độ ẩm lưu kho tốt nhất            | 55 ± 10 %RH                                                                      | GDEY037T03 tr.27               |
| Cảm biến nhiệt trong controller     | −25–50 °C, sai số ±2 °C                                                      | UC8253 tr.3               |
| Tuổi thọ                           | 1 000 000 lần làm mới hoặc 5 năm                                                  | GDEY037T03 tr.33               |
| Hệ số phản xạ, độ tương phản      | Trắng 30–35 %; tỉ lệ tương phản 8:1 trong nhà                                     | GDEY037T03 tr.33               |

## Chỉ có trong spec của panel khác

Spec GDEY037T03 không ghi các mục dưới đây. Chúng đến từ spec E037A75-A0, một panel khác cùng cỡ, nên chỉ dùng để tham khảo, không phải cam kết cho panel đang dùng.

| Mục | Giá trị trong E037A75-A0 | Trang |
|---|---|---|
| Năng lượng một lần làm mới | 200 mA·s điển hình ở 25 °C | tr.11 |
| Trên 35 °C | Hiệu ứng điểm đơn không được đảm bảo; nên làm mới mỗi 24 giờ | tr.11 |
| Cất kho quá 10 ngày ở 40–60 °C | Chất lượng hiển thị có thể giảm | tr.11 |
| Độ ẩm | 45–70 %RH để giữ chất lượng 5 năm | tr.11–12 |
| Độ tương phản | Đen L* ≤ 20, trắng L* ≥ 66, ΔE bóng mờ tối đa 2 | tr.12 |
| Làm mới định kỳ | Ít nhất một lần mỗi ngày | tr.12 |
| ESD (machine model) | ±250 V | tr.16 |
| Bảo hành | 12 tháng cộng 1 tháng giao hàng | tr.16 |

Đối chiếu gốc: `source/module-schematic-4.2-3.7.pdf` (1 trang); `source/module-board-shape-3.7.pdf` tr.1; `source/gdey037t03-spec.pdf` tr.27, 33; `source/panel-e037a75-a0-spec.pdf` tr.11–12, 16 (mục tham khảo); `source/uc8253-datasheet.pdf` tr.3, 16–18, 58–59; `source/ldo-me6231a33m3g-datasheet.pdf` tr.1–5, 9.
