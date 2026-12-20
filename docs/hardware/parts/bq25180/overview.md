# BQ25180

IC sạc pin Li-ion một cell (linear charger 1 A) của Texas Instruments, có power path, điều khiển qua I2C, có ship mode và đầu vào nút bấm. Đã chốt cho sản phẩm; mọi ý trong mục "Ship mode" bên dưới đã đối chiếu với datasheet.

Datasheet: `source/bq25180-datasheet.pdf` (Texas Instruments, SLUSE99C, rev tháng 1/2023). Số trang `tr.N` là số trang in trên PDF, trùng với số trang thứ N của file PDF (từ tr.1 đến tr.54; phụ lục đóng gói tr.55–57 không in số trang, ghi theo thứ tự trang của file).

## Chân (DSBGA 8 ball, YBG)

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| A1 | /INT | Open-drain, báo ngắt: khi có lỗi thì kéo thấp một xung 128 µs. Bật/tắt bằng bit MASK_INT. Pull-up 1–20 kΩ lên rail logic. Không dùng thì để hở (open-drain; datasheet không ghi cách nối khi không dùng). VOL max 0,4 V ở 5 mA; rò mức cao max 1 µA (pull-up 3,3 V) | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| A2 | IN | Nguồn DC vào (từ USB). Bypass xuống GND tối thiểu 1 µF gốm | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| B1 | SCL | Clock I2C. Pull-up 10 kΩ lên rail logic. Datasheet không ghi cách nối khi không dùng I2C | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| B2 | SYS | Ngõ ra hệ thống đã điều áp. Tối thiểu 10 µF gốm (hoặc trên 1 µF sau khi trừ DC bias), đặt sát chân SYS và GND | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| C1 | SDA | Data I2C. Pull-up 10 kΩ lên rail logic | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| C2 | BAT | Cực dương pin. Bypass xuống GND tối thiểu 1 µF gốm | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| D1 | TS/MR | Vừa là chân NTC, vừa là đầu vào nút bấm (manual reset). Giữ thấp lâu hơn tLPRESS để vào ship mode hoặc hardware reset. Nếu không dùng NTC, nối điện trở 10 kΩ từ TS xuống GND | `source/bq25180-datasheet.pdf` tr.4; tr.42 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| D2 | GND | Đất | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Vị trí ball theo hình Top View ở `source/bq25180-datasheet.pdf` tr.4: hàng A (/INT, IN), B (SCL, SYS), C (SDA, BAT), D (TS/MR, GND); cột 1, 2. Cả 8 ball đều có chức năng, không có ball NC hay exposed pad. Ball A1 ở góc có chấm đánh dấu (tr.52); trong cuộn băng chân 1 ở góc phần tư Q1 (tr.56).

## Điện áp, dòng

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Tối đa tuyệt đối | IN −0,3 đến 25 V; các chân khác −0,3 đến 5,5 V; dòng vào IN (DC) 1,1 A; dòng xả SYS (DC) 1,5 A, xung dưới 20 ms 2,5 A; dòng sink /INT 20 mA; TJ −40 đến 150 °C; lưu trữ −65 đến 150 °C | `source/bq25180-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ESD | HBM ±2500 V; CDM ±1500 V | `source/bq25180-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp vận hành | VIN 2,7–5,5 V (bảng Recommended). VIN_OP trong bảng đặc tính ghi 3–5,5 V. Mục Features ghi 3,0–5,9 V: ba nguồn lệch nhau; số an toàn là 3–5,5 V (trên 5,5 V dính ngưỡng OVP 5,5–5,9 V). VBAT 2,2–4,6 V. Dòng IN→SYS tối đa 1,1 A; dòng pin→SYS tối đa 1,5 A. TJ −40 đến 125 °C | `source/bq25180-datasheet.pdf` tr.5; tr.6; tr.48 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Input UVLO | Thoát khi IN tăng: typ 3 V; vào khi IN giảm: typ 2,7 V | `source/bq25180-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ngưỡng IN vào ship mode (VIN_PORZ) | IN giảm: min 1,09 V, typ 1,3 V, max 1,66 V | `source/bq25180-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sleep mode | Thoát sleep khi VIN − VBAT (VBAT = 4 V) tăng: min 100 / typ 135 / max 185 mV; hysteresis 72 mV; deglitch vào sleep 64 µs | `source/bq25180-datasheet.pdf` tr.6; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bắt đầu / dừng sạc theo VIN | Bắt đầu khi IN tăng 3–3,15 V; dừng khi IN giảm 2,95–3,1 V | `source/bq25180-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Input OVP | Ngưỡng IN tăng 5,5 / 5,7 / 5,9 V (min/typ/max); hysteresis typ 125 mV; deglitch VIN falling 30 ms | `source/bq25180-datasheet.pdf` tr.6; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp pin tối thiểu để chạy | Phần Power Supply Recommendations ghi: VBAT phải cao hơn 3,15 V hoặc VBUVLO. VBATPOR (chỉ pin, VBAT tăng): 3,08 / 3,21 / 3,46 V | `source/bq25180-datasheet.pdf` tr.48; tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Quiescent từ IN | Charge enabled, ICHG = 0, SYSREG = 4,5 V: typ 0,75 mA, max 1 mA. SYSREG = Passthrough: typ 0,660 mA, max 0,850 mA. Sleep (VIN = 3,6 V, VBAT = 3,7 V): 30 µA | `source/bq25180-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Quiescent từ pin (VIN dưới UVLO) | Watchdog tắt, push button tắt, I2C chạy được, VBAT = 3,6 V, TJ = 25 °C: typ 3 µA, max 3,5 µA. Push button bật, 0–85 °C: typ 4 µA, max 5 µA | `source/bq25180-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ship mode (push button bật, trung bình) | Điện áp pin 3,6 V, 0–85 °C: typ 3,2 µA, max 4,5 µA | `source/bq25180-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Shutdown (Adapter Sense wake) | VIN = 0 V, VBAT = 3,6 V: typ 15 nA. Datasheet tên dòng này là "Ship Mode ... Adapter Sense wake enabled", trùng với chế độ EN_RST_SHIP = 01 (xem mục Ship mode) | `source/bq25180-datasheet.pdf` tr.6; tr.1; tr.37 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện trở FET | FET pin (RON_BAT): typ 55 mΩ, max 90 mΩ (VBAT = 4,5 V, IBAT = 500 mA). FET vào (RON_IN): typ 270 mΩ, max 470 mΩ (IN = 5 V, IIN = 1 A) | `source/bq25180-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Pull-down SYS | 25 Ω (VSYS = 3,6 V); bật khi vào ship mode, HW reset và SYS_MODE = 11 | `source/bq25180-datasheet.pdf` tr.7; tr.18 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Sạc

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Điện áp nạp (VBATREG) | Dải 3,5–4,65 V, bước 10 mV, đặt qua I2C. Mã 7 bit; VBATREG = 3,5 V + mã × 10 mV; reset 0x46 = 4,2 V. Sai số ±0,5 % (đo ở 4,2 V). Mục Features ghi dải 3,6–4,65 V, bảng đặc tính ghi 3,5 V: lệch nhau. Đặt mã cao hơn 4,65 V thì chip vẫn giữ 4,65 V | `source/bq25180-datasheet.pdf` tr.7; tr.31; tr.1; tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng sạc nhanh (ICHG) | 5 mA đến 1000 mA. Công thức: ICHG ≤ 35 mA thì ICHG = mã + 5 mA; ICHG > 35 mA thì 40 + (mã − 31) × 10 mA. Reset mã 0x05 (= 10 mA). Sai số ±10 % khi ≥ 40 mA; đo 40 mA: 36–44 mA; đo 630 mA: 567–693 mA | `source/bq25180-datasheet.pdf` tr.7; tr.32 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tắt sạc | Bit CHG_DIS (bit 7 thanh ghi 0x4): 1 = tắt sạc | `source/bq25180-datasheet.pdf` tr.32 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Trickle charge | VBAT dưới VBATSC (1,6 / 1,8 / 2,0 V, hysteresis 200 mV): dòng IBATSC typ 8 mA | `source/bq25180-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Precharge | VBAT trên VBATSC và dưới VLOWV: dòng = 2 × term (IPRECHG = 0) hoặc = term (IPRECHG = 1). Khi tắt termination thì 20 % ICHG. Bảng đặc tính ghi typ 20 % ICHG, ±10 % | `source/bq25180-datasheet.pdf` tr.14; tr.33; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VLOWV (precharge → fast charge) | Chọn 3,0 V (2,9–3,1 V) hoặc 2,8 V (2,7–2,9 V) bằng bit VLOWV_SEL (reset 0 = 3,0 V). Hysteresis typ 100 mV | `source/bq25180-datasheet.pdf` tr.8; tr.35 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Termination | ITERM chọn 5 / 10 / 20 % ICHG hoặc tắt (bit ITERM_1:0, reset 10 %). Sai số ±10 % (đo ITERM = 3 mA ở ICHG 30 mA, 25 °C: 2,7–3,3 mA). Chỉ kích hoạt khi vòng CV đang chạy; vòng VINDPM, DPPM hoặc thermal regulation đang chạy thì termination bị tắt. Sau termination FET pin ngắt, SYS lấy từ IN | `source/bq25180-datasheet.pdf` tr.33; tr.7; tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Recharge | VBAT rơi dưới VBATREG − VRCH: 100 mV (VRCH = 0) hoặc 200 mV (VRCH = 1). Typ 100 mV / 200 mV (min–max: 75–130 mV và 175–230 mV) | `source/bq25180-datasheet.pdf` tr.8; tr.35; tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Safety timer | Fast charge 3 / 6 / 12 h hoặc tắt (reset 6 h). Dải lập trình 180–720 phút. Precharge bằng 0,25 × tMAXCHG. Trickle charge tính chung vào bộ đếm precharge. Hết giờ thì dừng sạc, phát xung /INT, bật cờ SAFETY_TMR_FAULT_FLAG; xoá bằng đảo CHG_DIS hoặc cắm lại nguồn. Bit 2XTMR_EN làm timer chạy nửa tốc độ khi vòng khác CC/CV đang chạy. Đổi thời gian trong lúc đang chạy thì timer reset | `source/bq25180-datasheet.pdf` tr.35; tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Input current limit (ILIM) | Thanh ghi 0x8, ILIM_2:0 (reset 101): 50 / 100 / 200 / 300 / 400 / 500 / 700 / 1100 mA. Bảng đặc tính đo ở các mức 50, 100, 200, 300, 380, 500, 665, 1050 mA (min–max, ví dụ 500 mA: 450–498 mA); tên mức trong bảng đo và trong thanh ghi lệch nhau. Mức 100 mA và 500 mA ghi "(max.)" cho hệ chuẩn USB | `source/bq25180-datasheet.pdf` tr.36; tr.7; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ILIM đo thực (min / typ / max) | Mức 50: 40 / 50 / 60 mA. 100: 80 / 90 / 98. 200: 180 / 200 / 220. 300: 270 / 300 / 330. 380: 360 / 380 / 400. 500: 450 / 475 / 498. 665: 630 / 665 / 700. 1050: 995 / 1050 / 1100 mA (VIN = 5 V). Datasheet không nối rõ mức đo nào ứng mã nào; thứ tự tăng dần khớp với mã ILIM_2:0 từ 000 đến 111 | `source/bq25180-datasheet.pdf` tr.7; tr.36 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VINDPM | Chọn 4,2 / 4,5 / 4,7 V hoặc tắt (reset: tắt). Sai số ±3 %. VDPPM: SYS thấp hơn VBAT 0,1 V thì giảm dòng sạc | `source/bq25180-datasheet.pdf` tr.33; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thermal regulation | TREG typ 100 °C (THERM_REG = 00) hoặc tắt (11). TSHUT tăng 150 °C, giảm 135 °C | `source/bq25180-datasheet.pdf` tr.33; tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Battery UVLO (VBUVLO) | Rơi, theo BUVLO_2:0: 000, 001 và 010 = 3,0 V; 011 = 2,8 V; 100 = 2,6 V; 101 = 2,4 V; 110 = 2,2 V; 111 = 2,0 V; reset 010. Hysteresis 110 / 150 / 190 mV (min/typ/max). Deglitch ngắt FET pin: 60 µs | `source/bq25180-datasheet.pdf` tr.8; tr.34; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Battery OCP (xả) | IBAT_OCP_1:0: 500 mA / 1000 mA (reset) / 1500 mA / tắt | `source/bq25180-datasheet.pdf` tr.6; tr.34 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Battery supplement | SYS tụt thấp hơn VBAT 40 mV thì pin bù tải; thoát khi trong 20 mV. Cần VBAT > VBUVLO | `source/bq25180-datasheet.pdf` tr.6; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Input overvoltage | VIN trên ngưỡng OVP: tắt FET vào, bật FET xả pin, phát một xung 128 µs trên /INT, VIN_PGOOD mất. Hết OVP khi VIN ≤ ngưỡng − 125 mV | `source/bq25180-datasheet.pdf` tr.19; tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| System overvoltage | SYS_OVP rising typ 105 % mục tiêu SYS, falling 102,5 %: ngắt tạm FET chặn rồi nối lại | `source/bq25180-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| System short | Khi cắm adapter: bật FET vào 5 ms, nếu SYS dưới 1,6 V thì tắt khoảng 200 µs rồi bật lại 5 ms; sau 10 lần vẫn ngắn mạch thì tắt SYS đến khi cắm adapter lại | `source/bq25180-datasheet.pdf` tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Battery overcurrent (hiccup) | Vượt IBAT_OCP: tắt FET xả pin, bật lại sau tREC_SC = 250 ms. Nếu lỗi lặp 4–7 lần liên tiếp trong cửa sổ 2 s thì FET pin tắt đến khi có VIN hợp lệ. Trong supplement mode có VIN thì phải ngắt VIN rồi cắm lại | `source/bq25180-datasheet.pdf` tr.19; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thermal shutdown | TJ đạt 150 °C: dừng sạc và tắt SYS; tự bật lại khi TJ giảm dưới 135 °C nếu có VIN hoặc ở chế độ chỉ pin. Nếu TJ đã cao hơn 150 °C trước khi cấp nguồn thì FET vào và FET pin không bật, bất kể TS/MR | `source/bq25180-datasheet.pdf` tr.20; tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Power path và SYS

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Điều áp SYS | SYS_REG_CTRL_2:0 (thanh ghi 0xA, reset 010 = 4,5 V): 000 = tracking pin (VBAT + 225 mV, tối thiểu 3,8 V); 001–110 = 4,4 / 4,5 / 4,6 / 4,7 / 4,8 / 4,9 V; 111 = pass-through (VSYS = VIN). Sai số ±2 % | `source/bq25180-datasheet.pdf` tr.18; tr.38; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Giới hạn SYS tracking, pass-through | Chế độ tracking: SYS tối thiểu 3,8 V khi VBAT dưới 3,6 V (VMINSYS), VBAT + 225 mV khi VBAT trên 3,6 V. VIN thấp hơn mục tiêu: chip vào dropout. Pass-through: SYS = VIN, không điều áp | `source/bq25180-datasheet.pdf` tr.7; tr.18 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| SYS_MODE | 00: SYS từ IN nếu có, không thì pin. 01: SYS chỉ từ pin dù IN còn cắm. 10: SYS ngắt, thả nổi. 11: SYS ngắt và kéo xuống GND. Rút/cắm VIN đưa về 00 | `source/bq25180-datasheet.pdf` tr.17; tr.18; tr.38 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chuyển nguồn | Rút nguồn vào mà VBAT > VBUVLO thì SYS tự chuyển sang pin | `source/bq25180-datasheet.pdf` tr.12 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng xả tối đa tới hệ thống | Features ghi đến 2,5 A xả; bảng Recommended ghi dòng pin→SYS tối đa 1,5 A (liên tục) và 2,5 A xung dưới 20 ms (Absolute Maximum) | `source/bq25180-datasheet.pdf` tr.1; tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Ship mode, nút bấm, reset

Đã chốt: BQ25180 ngắt hẳn pin khỏi mạch, máy tắt hoàn toàn. Datasheet cho hai cách thoát ship mode, không chỉ một: cắm nguồn vào (IN > UVLO) thì thoát ngay; hoặc giữ nút TS/MR thấp đủ tSHIPWAKE (2 s).

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Vào ship mode qua I2C | SHIP_RST (0x9) bit 6–5 EN_RST_SHIP: 01 = shutdown, chỉ thoát bằng cắm nguồn; 10 = ship mode, thoát bằng nút bấm hoặc cắm nguồn; 11 = hardware reset. Reset 00 | `source/bq25180-datasheet.pdf` tr.37 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Vào ship mode bằng nút | Giữ TS/MR thấp hơn tLPRESS với PB_LPRESS_ACTION = 10 (reset mặc định) thì vào ship mode (01 = HW reset, 11 = shutdown, 00 = bỏ qua). Ship mode chỉ thật sự vào sau khi thả nút (TS/MR lên cao) | `source/bq25180-datasheet.pdf` tr.37; tr.21; tr.22 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thoát ship mode | Cắm nguồn IN (VIN > VUVLO) thì thoát ngay, không cần xét TS/MR. Qua nút: giữ thấp đủ tSHIPWAKE (typ 2 s, mặc định WAKE2) mới bật rail SYS | `source/bq25180-datasheet.pdf` tr.21; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Trong ship mode | Tắt: I2C, /INT, FET pin, đo TS. Còn: đầu vào nút bấm, input undervoltage. Shutdown mode: nút bấm cũng tắt | `source/bq25180-datasheet.pdf` tr.26 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| tLPRESS (long press) | MR_LPRESS_1:0 (reset 01 = 10 s): 00 = 5 s, 01 = 10 s, 10 = 15 s, 11 = 20 s (min–max ±10 %, ví dụ 5 s: 4,5–5,5 s). Bit MR_RESET_VIN (reset 0): 1 = chỉ reset khi long press và VIN_PGOOD | `source/bq25180-datasheet.pdf` tr.9; tr.36 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| tWAKE1, tWAKE2 | WAKE1: 300 ms hoặc 1 s; WAKE2: 2 s hoặc 3 s. Chỉ phát ngắt và cập nhật cờ, không có hành động khác | `source/bq25180-datasheet.pdf` tr.9; tr.21; tr.37 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ngưỡng nhận nhấn nút | TS/MR dưới 90 mV thì coi là nhấn (cả chế độ chỉ pin lẫn có adapter). Có adapter: nguồn dòng TS luôn bật (38 µA). Nhấn nút trong lúc sạc thì tạm dừng sạc đến khi nhả | `source/bq25180-datasheet.pdf` tr.9; tr.21; tr.23 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bật chức năng nút khi chỉ có pin | EN_PUSH (SHIP_RST bit 0, reset 1). Khi chỉ có pin, chip bật dòng thử TS/MR 4 ms rồi tắt 196 ms để dò nút bấm | `source/bq25180-datasheet.pdf` tr.37; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Autowake sau hardware reset | AUTOWAKE_1:0 (reset 01): 0,5 / 1 / 2 / 4 s | `source/bq25180-datasheet.pdf` tr.9; tr.36 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| RESET_WARN | 1 s trước hardware reset (0,9–1,1 s); /INT phát xung 128 µs cảnh báo. Trình tự hardware reset: tắt FET vào, tắt FET pin, kéo SYS xuống, chạy autowake, nhả kéo xuống, reset thanh ghi về mặc định, bật lại FET (tr.22) | `source/bq25180-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Watchdog I2C | WATCHDOG_SEL_1:0 (reset 00): 00 = 160 s, chỉ reset thanh ghi; 01 = HW reset sau 160 s; 10 = HW reset sau 40 s; 11 = tắt. Timeout 15 s sau khi cắm VIN, nếu không có I2C: bit WATCHDOG_15S_ENABLE (reset 0). tI2CRESET 500 ms | `source/bq25180-datasheet.pdf` tr.35; tr.38; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## I2C

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Địa chỉ | 7 bit 0x6A (dạng 8 bit dịch: 0xD4). Chỉ hỗ trợ 7 bit, chế độ F/S | `source/bq25180-datasheet.pdf` tr.24 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tốc độ, đọc thanh ghi lạ | Standard mode 100 kbps và fast mode 400 kbps. Đọc offset không có trong bảng thì ra 0xFF. Nội dung thanh ghi giữ nguyên chừng nào VBAT hoặc VIN còn trên ngưỡng UVLO và chip không ở shutdown | `source/bq25180-datasheet.pdf` tr.24; tr.25 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Logic | VIL tối đa 0,4 V, VIH tối thiểu 1,3 V, VOL tối đa 0,4 V ở 5 mA (pull-up 1,8 V); rò mức cao tối đa 1 µA | `source/bq25180-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cấp nguồn cho I2C | I2C chỉ chạy ở Charge/Adapter mode và Battery mode; tắt ở Ship mode và Shutdown mode | `source/bq25180-datasheet.pdf` tr.26 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Chức năng theo chế độ (Charge/Adapter; Battery; Ship; Shutdown) | Input OV: có; có; không; không. Input UV: có ở cả bốn. Battery OCP: có nếu bật; có; có nếu bật; không. Battery UV: có; có; không; không. Input DPM và DPPM: có nếu bật; không; không; không. BATFET: có; có; không; không. Đo TS: có; không; không; không. Sạc, ILIM: có; không; không; không. Nút bấm: có; có nếu bật; có; không. /INT, I2C: có; có; không; không | `source/bq25180-datasheet.pdf` tr.26 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Device ID | MASK_ID (0xC) bit 3–0 = 0000 là BQ25180 (chỉ đọc). Offset không có trong bảng là reserved: không ghi | `source/bq25180-datasheet.pdf` tr.40; tr.26 | Đọc từ datasheet, chưa đo, 2026-12-21 |

### Bản đồ thanh ghi

Mọi offset không có trong bảng coi là reserved.

| Offset | Tên | Reset | Nội dung chính | Nguồn | Trạng thái |
|---|---|---|---|---|---|
| 0x0 | STAT0 | X | TS_OPEN, CHG_STAT_1:0 (00 không sạc, 01 CC, 10 CV, 11 xong/tắt), cờ ILIM/VDPPM/VINDPM/THERMREG đang hoạt động, VIN_PGOOD | `source/bq25180-datasheet.pdf` tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x1 | STAT1 | X | VIN_OVP_STAT, BUVLO_STAT, TS_STAT_1:0, SAFETY_TMR_FAULT_FLAG, WAKE1_FLAG, WAKE2_FLAG (RC) | `source/bq25180-datasheet.pdf` tr.29 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x2 | FLAG0 | X | TS_FAULT, ILIM/VDPPM/VINDPM/THERMREG, VIN_OVP, BUVLO, BAT_OCP (RC) | `source/bq25180-datasheet.pdf` tr.30 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x3 | VBAT_CTRL | 0x46 | VBATREG_6:0 | `source/bq25180-datasheet.pdf` tr.31 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x4 | ICHG_CTRL | 0x05 | CHG_DIS, ICHG_6:0 | `source/bq25180-datasheet.pdf` tr.32 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x5 | CHARGECTRL0 | 0x2C | Bit 6 IPRECHG (0 = 2 × term, 1 = term); 5–4 ITERM (00 tắt, 01 5 %, 10 10 %, 11 20 % ICHG); 3–2 VINDPM (00 4,2 V, 01 4,5 V, 10 4,7 V, 11 tắt); 1–0 THERM_REG (00 100 °C, 11 tắt); bit 7 reserved | `source/bq25180-datasheet.pdf` tr.33 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x6 | CHARGECTRL1 | 0x56 | Bit 7–6 IBAT_OCP (00 500 mA, 01 1000 mA, 10 1500 mA, 11 tắt); 5–3 BUVLO (xem mục Sạc); 2 CHG_STATUS_INT_MASK (reset 1 = che), 1 ILIM_INT_MASK (reset 1 = che), 0 VDPM_INT_MASK (reset 0) | `source/bq25180-datasheet.pdf` tr.34 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x7 | IC_CTRL | 0x84 | Bit 7 TS_EN (reset 1); 6 VLOWV_SEL (0 = 3 V, 1 = 2,8 V); 5 VRCH_0 (0 = 100 mV, 1 = 200 mV); 4 2XTMR_EN; 3–2 SAFETY_TIMER (00 3 h, 01 6 h, 10 12 h, 11 tắt); 1–0 WATCHDOG_SEL (00 reset thanh ghi sau 160 s, 01 HW reset 160 s, 10 HW reset 40 s, 11 tắt) | `source/bq25180-datasheet.pdf` tr.35 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x8 | TMR_ILIM | 0x4D | Bit 7–6 MR_LPRESS (00 5 s đến 11 20 s); 5 MR_RESET_VIN; 4–3 AUTOWAKE (00 0,5 s, 01 1 s, 10 2 s, 11 4 s); 2–0 ILIM (000 50 mA, 001 100, 010 200, 011 300, 100 400, 101 500, 110 700, 111 1100 mA) | `source/bq25180-datasheet.pdf` tr.36 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x9 | SHIP_RST | 0x11 | Bit 7 REG_RST (1 = software reset); 6–5 EN_RST_SHIP (00 không làm gì, 01 shutdown, 10 ship mode, 11 HW reset); 4–3 PB_LPRESS_ACTION (00 bỏ qua, 01 HW reset, 10 ship mode, 11 shutdown; reset 10); 2 WAKE1_TMR (0 = 300 ms, 1 = 1 s); 1 WAKE2_TMR (0 = 2 s, 1 = 3 s); 0 EN_PUSH (reset 1) | `source/bq25180-datasheet.pdf` tr.37 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0xA | SYS_REG | 0x40 | Bit 7–5 SYS_REG_CTRL (000 tracking, 001 4,4 V … 110 4,9 V, 111 pass-through; reset 010 = 4,5 V); 4 reserved; 3–2 SYS_MODE; 1 WATCHDOG_15S_ENABLE; 0 VDPPM_DIS | `source/bq25180-datasheet.pdf` tr.38 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0xB | TS_CONTROL | 0x00 | TS_HOT, TS_COLD, TS_WARM, TS_COOL, TS_ICHG, TS_VRCG | `source/bq25180-datasheet.pdf` tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0xC | MASK_ID | 0xC0 | Bit 7 TS_INT_MASK (reset 1 = che), 6 TREG_INT_MASK (reset 1 = che), 5 BAT_INT_MASK (BATOCP, BUVLO; reset 0), 4 PG_INT_MASK (PG, VIN OVP; reset 0), 3–0 Device_ID = 0000 (chỉ đọc) | `source/bq25180-datasheet.pdf` tr.40 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## NTC (TS)

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Dòng bias TS | typ 38 µA (36,5–39,5 µA) khi có nguồn vào; chế độ chỉ pin: ITSMR 60 µA (một giá trị, không rõ min/typ/max), bật 4 ms, tắt 196 ms | `source/bq25180-datasheet.pdf` tr.8; tr.9; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ngưỡng nhiệt mặc định (điện áp TS, VIN = 5 V) | Cold 0 °C: 1,0075 V typ; Cool 10 °C: 0,670 V; Warm 45 °C: 0,185 V; Hot 60 °C: 0,115 V. Cấu hình lại bằng TS_CONTROL (0xB) | `source/bq25180-datasheet.pdf` tr.8; tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ngưỡng TS đầy đủ, vào (min / typ / max, VIN = 5 V) | Cold: 00 (0 °C) 0,9575 / 1,0075 / 1,0575 V; 01 (3 °C) 0,8450 / 0,8900 / 0,9325; 10 (5 °C) 0,7775 / 0,8200 / 0,8600; 11 (−3 °C) 1,0850 / 1,1425 / 1,2000. Cool 10 °C: 0,6350 / 0,6700 / 0,7025. Warm 45 °C: 0,1730 / 0,1850 / 0,198. Hot: 00 (60 °C) 0,1050 / 0,1150 / 0,1250; 01 (65 °C) 0,0875 / 0,0975 / 0,1075; 10 (50 °C) 0,1475 / 0,1575 / 0,1675; 11 (45 °C) 0,1750 / 0,1850 / 0,1950 | `source/bq25180-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ngưỡng TS đầy đủ, ra (hysteresis) | Cold: 00 (5 °C) 0,8200 typ; 01 (8 °C) 0,7250; 10 (10 °C) 0,6700; 11 (2 °C) 0,9275. Cool 15 °C: 0,5500. Warm 41 °C: 0,2200. Hot: 00 (55 °C) 0,1350; 01 (60 °C) 0,1150; 10 (45 °C) 0,1850; 11 (40 °C) 0,2200 V (typ; min và max xem tr.8–9) | `source/bq25180-datasheet.pdf` tr.8; tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TS_CONTROL, chọn ngưỡng | TS_HOT (bit 7–6): 00 = 60 °C, 01 = 65 °C, 10 = 50 °C, 11 = 45 °C. TS_COLD (5–4): 00 = 0 °C, 01 = 3 °C, 10 = 5 °C, 11 = −3 °C. TS_WARM (3): 0 = 45 °C, 1 = tắt. TS_COOL (2): 0 = 10 °C, 1 = tắt. TS_ICHG (1): 0 = 0,5 × ICHG, 1 = 0,2 × ICHG. TS_VRCG (0): 0 = VBATREG − 100 mV, 1 = − 200 mV. Reset 0x00 | `source/bq25180-datasheet.pdf` tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ngưỡng bật chức năng TS | VTSMR phải thấp hơn VTS_ENZ (min 1,8 / typ 2,1 / max 2,8 V, TS tăng, VIN = 5 V) thì chức năng TS mới bật. Bit TS_EN (IC_CTRL, reset 1) = 0 chỉ tắt điều khiển sạc, vẫn báo lỗi. Clamp TS hở hoạt động bất kể TS_EN, bật cờ TS_OPEN_STAT | `source/bq25180-datasheet.pdf` tr.9; tr.23; tr.35 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nối NTC | Nối đất NTC sát chân GND của IC hoặc kelvin để tránh sai số IR drop. Datasheet không ghi giá trị NTC khuyến nghị (dòng bias 38 µA; không nêu điện trở NTC) | `source/bq25180-datasheet.pdf` tr.42; tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khi nhiệt độ ra ngoài vùng | Cold/Hot: dừng sạc. Cool: giảm dòng (0,5 hoặc 0,2 × ICHG). Warm: giảm VBATREG 100 hoặc 200 mV | `source/bq25180-datasheet.pdf` tr.29; tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TS không dùng | Nối điện trở 10 kΩ từ TS xuống GND. TS hở: kẹp tối đa 2,2–3,3 V (typ 2,8 V) | `source/bq25180-datasheet.pdf` tr.42; tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Gói và marking

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Gói | DSBGA 8 ball, 1,6 mm × 1,1 mm (nom), mã gói YBG. Datasheet ghi không cần quy trình PCB HDI | `source/bq25180-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Marking | `B180` (BQ25180YBGR và BQ25180YBGR.A, cuộn 3000) | `source/bq25180-datasheet.pdf` tr.55 (trang thứ 55 của file) | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt | RθJA (EVM, đồng 1 oz 2 lớp) 65 °C/W; RθJA (JEDEC) 107,1 °C/W; RθJC(top) 0,9 °C/W; RθJB 30,3 °C/W; ψJT 0,3 °C/W; ψJB 30,3 °C/W; RθJC(bot) không áp dụng. Công thức: PDISS = (VIN − VSYS) × IIN + (VSYS − VBAT) × IBAT; TJ = TA + θJA × PDISS | `source/bq25180-datasheet.pdf` tr.5; tr.20 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Kích thước thân | D (dài) 1,570–1,610 mm, E (rộng) 1,020–1,060 mm; cao tối đa 0,5 mm; ball cao 0,14–0,20 mm; ball Ø 0,23–0,27 mm; bước 0,4 mm; lưới 2 cột × 4 hàng | `source/bq25180-datasheet.pdf` tr.52 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Land pattern khuyến nghị | 8 pad tròn Ø 0,23 mm, bước 0,4 mm cả hai chiều (cột 1–2, hàng A–D); ưu tiên non-solder-mask-defined: mở mask lớn hơn pad tối đa 0,05 mm mỗi bên. Dạng solder-mask-defined: mask mở Ø 0,23 mm, đồng lớn hơn mask tối thiểu 0,05 mm. Cân nhắc dung sai nhà sản xuất theo SNVA009 | `source/bq25180-datasheet.pdf` tr.53 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Stencil khuyến nghị | Lỗ vuông 0,25 mm, góc bo R0,05 mm, stencil dày 0,1 mm; nên cắt laser vách hình thang, góc bo | `source/bq25180-datasheet.pdf` tr.54 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| MSL, reflow, ball | MSL 1 (UNLIM), nhiệt đỉnh reflow 260 °C; ball SnAgCu; nhiệt độ vận hành −40 đến 85 °C | `source/bq25180-datasheet.pdf` tr.55 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Băng cuộn | Cuộn 180 mm, rộng 8,4 mm; túi A0 1,15 mm, B0 1,75 mm, K0 0,65 mm; P1 4,0 mm; W 8,0 mm; chân 1 ở góc phần tư Q1 | `source/bq25180-datasheet.pdf` tr.56 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Layout mẫu | Tụ IN, SYS, BAT cỡ 0402 đặt sát IC; dùng cả mặt trên và mặt dưới của bo | `source/bq25180-datasheet.pdf` tr.49 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mạch ứng dụng mẫu | IN: 1 µF; SYS: 10 µF; BAT: 1 µF; SCL, SDA: pull-up 10 kΩ lên rail logic host (VIO); /INT pull-up lên VIO; TS/MR: NTC tới GND hoặc nút bấm; điều kiện thiết kế mẫu VIN 5 V, VBATREG 4,2 V | `source/bq25180-datasheet.pdf` tr.41; tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tụ khuyến nghị | CIN 1 µF (min 1, nom 1, max 10); CSYS min 1 µF, nom 10 µF, max 100 µF; CBAT 1 µF. Dùng tụ định mức 25 V cho IN và SYS để sau derating còn trên 1 µF | `source/bq25180-datasheet.pdf` tr.42 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Layout | Tụ IN, SYS, BAT đặt sát IC; mặt phẳng đất liền với bump GND; GND nút bấm nối sát chip; đường dòng lớn IN, SYS, BAT đủ rộng | `source/bq25180-datasheet.pdf` tr.49 | Đọc từ datasheet, chưa đo, 2026-12-21 |
