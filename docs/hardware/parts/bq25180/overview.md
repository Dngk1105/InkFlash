# BQ25180

IC sạc pin Li-ion một cell (linear charger 1 A) của Texas Instruments, có power path, điều khiển qua I2C, có ship mode và đầu vào nút bấm. Đã chốt cho sản phẩm; mọi ý trong mục "Ship mode" bên dưới đã đối chiếu với datasheet.

Datasheet: `source/bq25180-datasheet.pdf` (Texas Instruments, SLUSE99C, rev tháng 1/2023). Số trang `tr.N` là số trang in trên PDF, trừ mục Marking ghi theo trang thứ N của file PDF.

## Chân (DSBGA 8 ball, YBG)

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| A1 | /INT | Open-drain, báo ngắt: khi có lỗi thì kéo thấp một xung 128 µs. Bật/tắt bằng bit MASK_INT. Pull-up 1–20 kΩ lên rail logic | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| A2 | IN | Nguồn DC vào (từ USB). Bypass xuống GND tối thiểu 1 µF gốm | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| B1 | SCL | Clock I2C. Pull-up 10 kΩ lên rail logic | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| B2 | SYS | Ngõ ra hệ thống đã điều áp. Tối thiểu 10 µF gốm (hoặc trên 1 µF sau khi trừ DC bias), đặt sát chân SYS và GND | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| C1 | SDA | Data I2C. Pull-up 10 kΩ lên rail logic | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| C2 | BAT | Cực dương pin. Bypass xuống GND tối thiểu 1 µF gốm | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| D1 | TS/MR | Vừa là chân NTC, vừa là đầu vào nút bấm (manual reset). Giữ thấp lâu hơn tLPRESS để vào ship mode hoặc hardware reset. Nếu không dùng NTC, nối điện trở 10 kΩ từ TS xuống GND | `source/bq25180-datasheet.pdf` tr.4; tr.42 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| D2 | GND | Đất | `source/bq25180-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |

Vị trí ball theo hình Top View ở `source/bq25180-datasheet.pdf` tr.4: hàng A (/INT, IN), B (SCL, SYS), C (SDA, BAT), D (TS/MR, GND); cột 1, 2.

## Điện áp, dòng

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Tối đa tuyệt đối | IN −0,3 đến 25 V; các chân khác −0,3 đến 5,5 V; dòng vào IN (DC) 1,1 A; dòng xả SYS (DC) 1,5 A, xung dưới 20 ms 2,5 A; dòng sink /INT 20 mA; TJ −40 đến 150 °C; lưu trữ −65 đến 150 °C | `source/bq25180-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| ESD | HBM ±2500 V; CDM ±1500 V | `source/bq25180-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điện áp vận hành | VIN 2,7–5,5 V (bảng Recommended). VIN_OP trong bảng đặc tính ghi 3–5,5 V. VBAT 2,2–4,6 V. Dòng IN→SYS tối đa 1,1 A; dòng pin→SYS tối đa 1,5 A. TJ −40 đến 125 °C | `source/bq25180-datasheet.pdf` tr.5; tr.6; tr.48 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Input UVLO | Thoát khi IN tăng: typ 3 V; vào khi IN giảm: typ 2,7 V | `source/bq25180-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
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
| Dòng sạc nhanh (ICHG) | 5 mA đến 1000 mA. Công thức: ICHG ≤ 35 mA thì ICHG = mã + 5 mA; ICHG > 35 mA thì 40 + (mã − 31) × 10 mA. Reset mã 0x05. Sai số ±10 % khi ≥ 40 mA | `source/bq25180-datasheet.pdf` tr.7; tr.32 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tắt sạc | Bit CHG_DIS (bit 7 thanh ghi 0x4): 1 = tắt sạc | `source/bq25180-datasheet.pdf` tr.32 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Trickle charge | VBAT dưới VBATSC (1,6 / 1,8 / 2,0 V, hysteresis 200 mV): dòng IBATSC typ 8 mA | `source/bq25180-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Precharge | VBAT trên VBATSC và dưới VLOWV: dòng = 2 × term (IPRECHG = 0) hoặc = term (IPRECHG = 1). Khi tắt termination thì 20 % ICHG. Bảng đặc tính ghi typ 20 % ICHG, ±10 % | `source/bq25180-datasheet.pdf` tr.14; tr.33; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VLOWV (precharge → fast charge) | Chọn 3,0 V (3 ± 0,1 V) hoặc 2,8 V (bit VLOWV_SEL). Hysteresis typ 100 mV | `source/bq25180-datasheet.pdf` tr.8; tr.35 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Termination | ITERM chọn 5 / 10 / 20 % ICHG hoặc tắt (bit ITERM_1:0, reset 10 %). Sai số ±10 %. Chỉ kích hoạt khi vòng CV đang chạy | `source/bq25180-datasheet.pdf` tr.33; tr.7; tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Recharge | VBAT rơi dưới VBATREG − VRCH: 100 mV (VRCH = 0) hoặc 200 mV (VRCH = 1). Typ 100 mV / 200 mV | `source/bq25180-datasheet.pdf` tr.8; tr.35; tr.14 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Safety timer | Fast charge 3 / 6 / 12 h hoặc tắt (reset 6 h). Dải lập trình 180–720 phút. Precharge bằng 0,25 × tMAXCHG | `source/bq25180-datasheet.pdf` tr.35; tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Input current limit (ILIM) | Thanh ghi 0x8, ILIM_2:0 (reset 101): 50 / 100 / 200 / 300 / 400 / 500 / 700 / 1100 mA. Bảng đặc tính đo ở các mức 50, 100, 200, 300, 380, 500, 665, 1050 mA (min–max, ví dụ 500 mA: 450–498 mA); tên mức trong bảng đo và trong thanh ghi lệch nhau. Mức 100 mA và 500 mA ghi "(max.)" cho hệ chuẩn USB | `source/bq25180-datasheet.pdf` tr.36; tr.7; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| VINDPM | Chọn 4,2 / 4,5 / 4,7 V hoặc tắt (reset: tắt). Sai số ±3 %. VDPPM: SYS thấp hơn VBAT 0,1 V thì giảm dòng sạc | `source/bq25180-datasheet.pdf` tr.33; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Thermal regulation | TREG typ 100 °C (THERM_REG = 00) hoặc tắt (11). TSHUT tăng 150 °C, giảm 135 °C | `source/bq25180-datasheet.pdf` tr.33; tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Battery UVLO (VBUVLO) | Rơi: 3,0 / 2,8 / 2,6 / 2,4 / 2,2 / 2,0 V theo BUVLO_2:0; reset 010 = 3,0 V. Hysteresis 110 / 150 / 190 mV (min/typ/max). Deglitch ngắt FET pin: 60 µs | `source/bq25180-datasheet.pdf` tr.8; tr.34; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Battery OCP (xả) | IBAT_OCP_1:0: 500 mA / 1000 mA (reset) / 1500 mA / tắt | `source/bq25180-datasheet.pdf` tr.6; tr.34 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Battery supplement | SYS tụt thấp hơn VBAT 40 mV thì pin bù tải; thoát khi trong 20 mV. Cần VBAT > VBUVLO | `source/bq25180-datasheet.pdf` tr.6; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Power path và SYS

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Điều áp SYS | SYS_REG_CTRL_2:0 (thanh ghi 0xA, reset 010 = 4,5 V): 000 = tracking pin (VBAT + 225 mV, tối thiểu 3,8 V); 001–110 = 4,4 / 4,5 / 4,6 / 4,7 / 4,8 / 4,9 V; 111 = pass-through (VSYS = VIN). Sai số ±2 % | `source/bq25180-datasheet.pdf` tr.18; tr.38; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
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
| tLPRESS (long press) | MR_LPRESS_1:0 (reset 01): 5 / 10 / 15 / 20 s (dung sai ±10 %) | `source/bq25180-datasheet.pdf` tr.9; tr.36 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| tWAKE1, tWAKE2 | WAKE1: 300 ms hoặc 1 s; WAKE2: 2 s hoặc 3 s. Chỉ phát ngắt và cập nhật cờ, không có hành động khác | `source/bq25180-datasheet.pdf` tr.9; tr.21; tr.37 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bật chức năng nút khi chỉ có pin | EN_PUSH (SHIP_RST bit 0, reset 1). Khi chỉ có pin, chip bật dòng thử TS/MR 4 ms rồi tắt 196 ms để dò nút bấm | `source/bq25180-datasheet.pdf` tr.37; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Autowake sau hardware reset | AUTOWAKE_1:0 (reset 01): 0,5 / 1 / 2 / 4 s | `source/bq25180-datasheet.pdf` tr.9; tr.36 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| RESET_WARN | 1 s trước hardware reset (0,9–1,1 s) | `source/bq25180-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Watchdog I2C | WATCHDOG_SEL_1:0 (reset 00): 00 = 160 s, chỉ reset thanh ghi; 01 = HW reset sau 160 s; 10 = HW reset sau 40 s; 11 = tắt. Timeout 15 s sau khi cắm VIN, nếu không có I2C: bit WATCHDOG_15S_ENABLE (reset 0). tI2CRESET 500 ms | `source/bq25180-datasheet.pdf` tr.35; tr.38; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## I2C

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Địa chỉ | 7 bit 0x6A (dạng 8 bit dịch: 0xD4). Chỉ hỗ trợ 7 bit, chế độ F/S | `source/bq25180-datasheet.pdf` tr.24 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Logic | VIL tối đa 0,4 V, VIH tối thiểu 1,3 V, VOL tối đa 0,4 V ở 5 mA (pull-up 1,8 V); rò mức cao tối đa 1 µA | `source/bq25180-datasheet.pdf` tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Cấp nguồn cho I2C | I2C chỉ chạy ở Charge/Adapter mode và Battery mode; tắt ở Ship mode và Shutdown mode | `source/bq25180-datasheet.pdf` tr.26 | Đọc từ datasheet, chưa đo, 2026-12-21 |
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
| 0x5 | CHARGECTRL0 | 0x2C | IPRECHG, ITERM_1:0, VINDPM_1:0, THERM_REG_1:0 | `source/bq25180-datasheet.pdf` tr.33 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x6 | CHARGECTRL1 | 0x56 | IBAT_OCP_1:0, BUVLO_2:0, mặt nạ ngắt (CHG_STATUS, ILIM, VDPM) | `source/bq25180-datasheet.pdf` tr.34 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x7 | IC_CTRL | 0x84 | TS_EN, VLOWV_SEL, VRCH_0, 2XTMR_EN, SAFETY_TIMER_1:0, WATCHDOG_SEL_1:0 | `source/bq25180-datasheet.pdf` tr.35 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x8 | TMR_ILIM | 0x4D | MR_LPRESS_1:0, MR_RESET_VIN, AUTOWAKE_1:0, ILIM_2:0 | `source/bq25180-datasheet.pdf` tr.36 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0x9 | SHIP_RST | 0x11 | REG_RST, EN_RST_SHIP_1:0, PB_LPRESS_ACTION_1:0, WAKE1_TMR, WAKE2_TMR, EN_PUSH | `source/bq25180-datasheet.pdf` tr.37 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0xA | SYS_REG | 0x40 | SYS_REG_CTRL_2:0, SYS_MODE_1:0, WATCHDOG_15S_ENABLE, VDPPM_DIS | `source/bq25180-datasheet.pdf` tr.38 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0xB | TS_CONTROL | 0x00 | TS_HOT, TS_COLD, TS_WARM, TS_COOL, TS_ICHG, TS_VRCG | `source/bq25180-datasheet.pdf` tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 0xC | MASK_ID | 0xC0 | TS/TREG/BAT/PG INT_MASK, Device_ID 0000 | `source/bq25180-datasheet.pdf` tr.40 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## NTC (TS)

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Dòng bias TS | typ 38 µA (36,5–39,5 µA) khi có nguồn vào; chế độ chỉ pin: ITSMR 60 µA (một giá trị, không rõ min/typ/max), bật 4 ms, tắt 196 ms | `source/bq25180-datasheet.pdf` tr.8; tr.9; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ngưỡng nhiệt mặc định (điện áp TS, VIN = 5 V) | Cold 0 °C: 1,0075 V typ; Cool 10 °C: 0,670 V; Warm 45 °C: 0,185 V; Hot 60 °C: 0,115 V. Cấu hình lại bằng TS_CONTROL (0xB) | `source/bq25180-datasheet.pdf` tr.8; tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khi nhiệt độ ra ngoài vùng | Cold/Hot: dừng sạc. Cool: giảm dòng (0,5 hoặc 0,2 × ICHG). Warm: giảm VBATREG 100 hoặc 200 mV | `source/bq25180-datasheet.pdf` tr.29; tr.39 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TS không dùng | Nối điện trở 10 kΩ từ TS xuống GND. TS hở: kẹp tối đa 2,2–3,3 V (typ 2,8 V) | `source/bq25180-datasheet.pdf` tr.42; tr.9 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Gói và marking

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Gói | DSBGA 8 ball, 1,6 mm × 1,1 mm (nom), mã gói YBG. Datasheet ghi không cần quy trình PCB HDI | `source/bq25180-datasheet.pdf` tr.1 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Marking | `B180` (BQ25180YBGR, hộp 3000) | `source/bq25180-datasheet.pdf` trang PDF 55 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt | RθJA (EVM, đồng 1 oz 2 lớp) 65 °C/W; RθJA (JEDEC) 107,1 °C/W. Đọc từ bảng Thermal Information; thứ tự nhãn trong bản PDF bị lẫn, cần kiểm lại hàng trên PDF gốc | `source/bq25180-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tụ khuyến nghị | CIN 1 µF (min 1, nom 1, max 10); CSYS min 1 µF, nom 10 µF, max 100 µF; CBAT 1 µF. Dùng tụ định mức 25 V cho IN và SYS để sau derating còn trên 1 µF | `source/bq25180-datasheet.pdf` tr.42 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Layout | Tụ IN, SYS, BAT đặt sát IC; mặt phẳng đất liền với bump GND; GND nút bấm nối sát chip; đường dòng lớn IN, SYS, BAT đủ rộng | `source/bq25180-datasheet.pdf` tr.49 | Đọc từ datasheet, chưa đo, 2026-12-21 |
