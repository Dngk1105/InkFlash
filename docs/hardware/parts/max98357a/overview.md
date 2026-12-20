# MAX98357A

Amp loa Class D, nhận âm thanh PCM qua I2S, không cần MCLK. Đã chốt cho sản phẩm. Trên BB1 dùng lại breakout từ BB0. MAX98357A là bản I2S; MAX98357B là bản left-justified.

Datasheet: `source/max98357a-datasheet.pdf` (Maxim Integrated / Analog Devices, mã 19-6779, Rev 13, 7/19; bản lấy từ mirror của Adafruit vì analog.com không tải được). Số trang `tr.N` là số trang in trên PDF.

- Trên sản phẩm lấy nguồn thẳng từ pin, không cần mạch boost. Dải VDD của chip (2,5–5,5 V) phủ hết dải pin Li-ion.
- Chạy từ 3,3 V thì nhỏ tiếng hơn so với chạy từ pin. Datasheet chỉ ghi công suất ở VDD = 5 V và 3,7 V, không ghi ở 3,3 V.

## Chân

| Chân (TQFN-16) | Chân (WLP) | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|---|
| 1 | B1 | DIN | Dữ liệu audio vào | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 2 | B2 | GAIN_SLOT | Chọn gain (chế độ I2S/LJ); ở TDM chọn slot cùng SD_MODE | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 3, 11, 15 | C2 | GND | Đất | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 4 | A1 | SD_MODE | Kéo thấp: shutdown. Ở chế độ I2S/LJ, điện áp chân này chọn kênh L, R hay (L/2 + R/2) | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 5, 6, 12, 13 | — | N.C. | Không nối | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 7, 8 | A2 | VDD | Nguồn | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 9 | A3 | OUTP | Ngõ ra loa, cực dương | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 10 | B3 | OUTN | Ngõ ra loa, cực âm | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 14 | C3 | LRCLK | Frame clock: left/right clock ở I2S/LJ, sync ở TDM | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 16 | C1 | BCLK | Bit clock vào | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| EP | — | EP | Đế kim loại, không nối nội bộ; nối xuống mảng đất để tản nhiệt | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Nguồn, điện áp, dòng

Điều kiện đo của datasheet: VDD = 5 V, GAIN_SLOT = VDD, BCLK = 3,072 MHz, LRCLK = 48 kHz (tr.4), trừ khi ghi khác.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VDD vận hành | 2,5 V đến 5,5 V (đảm bảo bằng phép thử PSRR) | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| UVLO | Min 1,5 V, typ 1,8 V, max 2,3 V | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tối đa tuyệt đối | VDD, LRCLK, BCLK, DIN so với GND: −0,3 đến +6 V. Các chân khác: −0,3 V đến VDD + 0,3 V. Dòng liên tục vào/ra VDD, GND, OUT_: ±1,6 A. Dòng vào các chân khác: ±20 mA | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng tĩnh IDD (không tải) | VDD = 5 V, 25 °C: typ 2,75 mA, max 3,35 mA. VDD = 3,7 V, 25 °C: typ 2,4 mA, max 2,85 mA | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng shutdown | SD_MODE = 0 V, 25 °C: typ 0,6 µA, max 2 µA | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng standby | SD_MODE = 1,8 V, không có BCLK, 25 °C: typ 340 µA, max 400 µA | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Turn-on time | Typ 7 ms, max 7,5 ms | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Output offset voltage | VOS typ ±0,3 mV, max ±2,5 mV (25 °C, gain 15 dB) | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Click-and-pop | Đỉnh áp, A-weighted, 32 mẫu/s: vào shutdown −72 dBV; ra khỏi shutdown −66 dBV. Datasheet khuyên giảm dần dữ liệu số về 0 trước khi tắt | `source/max98357a-datasheet.pdf` tr.4; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng rò chân số, điện dung vào | IIH, IIL ±1 µA (VIN = 0 V, VDD = 5,5 V, 25 °C); CIN typ 3 pF | `source/max98357a-datasheet.pdf` tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt độ | Vận hành −40 đến +85 °C; lưu trữ −65 đến +150 °C; Tj tối đa +150 °C | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt trở | TQFN: θJA 48 °C/W, θJC 7 °C/W, công suất tản liên tục (TA = 70 °C) 1666 mW, giảm 20,8 mW/°C. WLP: θJA 73 °C/W, θJC 50 °C/W, 1096 mW, giảm 13,7 mW/°C. Đo theo JESD51-7, board 4 lớp | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hàn | Reflow tối đa +260 °C; mỏ hàn chân (10 s, TQFN) tối đa +300 °C. Dòng chạm ngắn OUT_ xuống GND/VDD hoặc OUTP với OUTN: chịu liên tục | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Công suất ra, gain, bảo vệ

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Công suất ra, THD+N 10 %, gain 12 dB | VDD = 5 V: 3,2 W (4 Ω + 33 µH); 1,8 W (8 Ω + 68 µH). VDD = 3,7 V: 0,93 W (8 Ω + 68 µH) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Công suất ra, THD+N 1 %, gain 12 dB | VDD = 5 V: 2,5 W (4 Ω); 1,4 W (8 Ω). VDD = 3,7 V: 0,77 W (8 Ω) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Công suất ở VDD = 3,3 V | Datasheet không ghi. Xu hướng: giảm theo VDD (8 Ω, THD+N 10 %: 1,8 W ở 5 V xuống 0,93 W ở 3,7 V) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hiệu suất | 92 % typ (8 Ω + 68 µH, THD+N 10 %, 1 kHz, gain 12 dB) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| THD+N | Typ 0,013 % (1 kHz, 0,5 W, 8 Ω + 68 µH); typ 0,02 %, max 0,06 % (1 W, 4 Ω + 33 µH, WLP); typ 0,02 % (cùng điều kiện, TQFN, không ghi max) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dynamic range, output noise | 103,5 dB (A-weighted, 8 Ω + 33 µH, VRMS = 3,40 V, data 24/32 bit); 22,8 µVRMS (A-weighted, data 24/32 bit, digital silence) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| PSRR | Min 60 dB, typ 75 dB (VDD 2,5–5,5 V); 77 dB ở 217 Hz; 60 dB ở 10 kHz | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT nối GND qua 100 kΩ ±5 % | 15 dB (min 14,4, max 15,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT nối GND | 12 dB (min 11,4, max 12,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT để hở | 9 dB (min 8,4, max 9,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT nối VDD | 6 dB (min 5,4, max 6,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT nối VDD qua 100 kΩ ±5 % | 3 dB (min 2,4, max 3,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức ra | Output (dBV) = input (dBFS) + 2,1 dB + gain (dB). Ở chế độ TDM gain cố định 12 dB | `source/max98357a-datasheet.pdf` tr.28; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Điểm chuyển comparator GAIN_SLOT (V_GAIN_SLOT) | 3 dB: 0,65 đến 0,85 × VDD (min–max). 6 dB: 0,9 × VDD đến VDD. 9 dB: 0,4 đến 0,6 × VDD. 12 dB: 0 đến 0,1 × VDD. 15 dB: 0,15 đến 0,35 × VDD. Nối thẳng GND/VDD hoặc qua 100 kΩ đã nằm trong dải; chân để hở tự lên khoảng 0,5 × VDD | `source/max98357a-datasheet.pdf` tr.7; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| DAC gain error, đáp tuyến tần số | Gain error typ 1 %; đáp tuyến ±0,2 dB | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Giới hạn dòng loa | 2,8 A typ; vượt thì tắt ngõ ra khoảng 100 µs rồi bật lại, lặp đến khi hết lỗi | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Class D | Tần số chuyển mạch 300 kHz, spread-spectrum ±20 kHz, không cần bộ lọc ngõ ra. Loa cần điện cảm nối tiếp lớn hơn 10 µH (loa 8 Ω thường 20–100 µH) | `source/max98357a-datasheet.pdf` tr.5; tr.28; tr.33 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Giao diện I2S

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Định dạng | MAX98357A: I2S chuẩn (data trễ một BCLK sau khi LRCLK đổi). MAX98357B: left-justified. Cả hai nhận TDM (frame sync) tối đa 8 slot. Không cần MCLK | `source/max98357a-datasheet.pdf` tr.1; tr.16; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sample rate | 8 kHz đến 96 kHz. LRCLK chỉ hỗ trợ 8, 16, 32, 44,1, 48, 88,2, 96 kHz. 11,025, 12, 22,05, 24 kHz không được hỗ trợ | `source/max98357a-datasheet.pdf` tr.1; tr.16; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dải LRCLK đảm bảo | fS1 7,6 / 8 / 8,4 kHz; fS2 15,2 / 16 / 16,8; fS3 30,4 / 48 / 50,4; fS4 83,8 / 96 / 100,8 (min / typ / max) | `source/max98357a-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bộ lọc số DAC (tự chọn theo LRCLK) | LRCLK dưới 30 kHz (voice IIR): −3 dB ở 0,446 × fS, stopband 0,464 × fS, suy hao 75 dB. 30–50 kHz (audio FIR): −3 dB ở 0,47 × fS, stopband 0,58 × fS, 60 dB. Trên 50 kHz: −3 dB ở 0,31 × fS, stopband 0,477 × fS, 60 dB | `source/max98357a-datasheet.pdf` tr.5; tr.6; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ phân giải | I2S/LJ: 16, 24 hoặc 32 bit. TDM: 16 hoặc 32 bit | `source/max98357a-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| BCLK | Phải bằng 32, 48 hoặc 64 lần LRCLK (I2S/LJ). Dải tần 0,2432 đến 25,804 MHz. BCLK high và low tối thiểu 15 ns | `source/max98357a-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Phân cực | MAX98357A: LRCLK thấp là kênh trái; data lấy mẫu ở sườn lên của BCLK | `source/max98357a-datasheet.pdf` tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| LRCLK, BCLK sau khi bật | Không được ngắt LRCLK khi BCLK còn chạy: có thể ra điện áp DC lớn ở ngõ ra. Mất BCLK thì chip vào standby | `source/max98357a-datasheet.pdf` tr.16; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khởi động | Chỉ yêu cầu LRCLK bắt đầu trong vòng 1/2 chu kỳ LRCLK sau BCLK. Riêng BCLK = 256 kHz (LRCLK 8 kHz) có thêm điều kiện: chờ 10 µs sau khi VDD > 2,3 V và SD_MODE cao, rồi mới cấp clock; clock bắt đầu từ mức thấp | `source/max98357a-datasheet.pdf` tr.18; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Jitter | BCLK và LRCLK chịu RMS jitter 0,5 ns dưới 40 kHz, 12 ns băng rộng | `source/max98357a-datasheet.pdf` tr.6; tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức logic vào | VIH min 1,3 V; VIL max 0,6 V (DIN, BCLK, LRCLK). Setup và hold của DIN, LRCLK so với BCLK: tối thiểu 10 ns | `source/max98357a-datasheet.pdf` tr.6; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| DC blocker | −3 dB ở 3,7 Hz | `source/max98357a-datasheet.pdf` tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## SD_MODE: shutdown và chọn kênh

Ở chế độ I2S/LJ, điện áp chân SD_MODE quyết định shutdown hoặc kênh phát (tr.17, bảng 5). Điểm chuyển của comparator (min / typ / max, tr.7): B0 0,08 / 0,16 / 0,355 V; B1 0,65 / 0,77 / 0,825 V; B2 1,245 / 1,4 / 1,5 V (hình 4 tr.18 ghi typ). Chân SD_MODE có điện trở kéo xuống RPD 92 / 100 / 108 kΩ (tr.7). Các ngưỡng này là điện áp tuyệt đối, không tỷ lệ theo VDD.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| SD_MODE thấp (dưới B0) | Shutdown, ngõ ra high-impedance | `source/max98357a-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| SD_MODE nối thẳng mức cao | Kênh trái | `source/max98357a-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| SD_MODE mức cao qua điện trở nhỏ (RSMALL) | Kênh phải. RSMALL (kΩ) = 94,0 × VDDIO − 100; ở VDDIO = 3,3 V là 210,2 kΩ | `source/max98357a-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| SD_MODE mức cao qua điện trở lớn (RLARGE) | (Trái + phải) / 2. RLARGE (kΩ) = 222,2 × VDDIO − 100; ở VDDIO = 3,3 V là 634 kΩ (bảng 6) | `source/max98357a-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| SD_MODE ở mức cao trực tiếp khi VDD thấp | VDD phải luôn lớn hơn VDDIO để không vượt tối đa tuyệt đối. Nếu không đảm bảo được (ví dụ VDD < 3,0 V, VDDIO = 3,3 V) thì thêm khoảng 2 kΩ nối tiếp vào SD_MODE. Pin Li-ion xuống dưới 3,0 V rơi vào trường hợp này khi GPIO 3,3 V kéo SD_MODE lên | `source/max98357a-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Standby | Mất BCLK thì tự vào standby (340 µA), không xuống được 0,6 µA như shutdown. Dùng khi không có GPIO kéo SD_MODE thấp | `source/max98357a-datasheet.pdf` tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Layout

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Tụ nguồn | Bypass VDD bằng 0,1 µF và 10 µF; có ứng dụng chỉ cần 10 µF | `source/max98357a-datasheet.pdf` tr.33 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đất, đường loa | Dùng đường rộng cho loa, nguồn, đất; điện dung ký sinh ở ngõ ra tăng dòng tĩnh thêm VDD × 300 kHz × C | `source/max98357a-datasheet.pdf` tr.33 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| EP | Nối xuống mảng đất lớn | `source/max98357a-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mạch ứng dụng tối thiểu | VDD (2,5–5,5 V) → 10 µF và 0,1 µF xuống GND; GAIN_SLOT nối theo bảng gain; SD_MODE nối GPIO (hoặc VDD qua điện trở); LRCLK, BCLK, DIN từ I2S; OUTP, OUTN thẳng ra loa, không cần LC filter. Thêm tụ bulk nếu đường nguồn tới chip dài | `source/max98357a-datasheet.pdf` tr.33 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Ground fill | Đổ đất quanh mọi đường tín hiệu ở lớp trên và dưới để chống RF | `source/max98357a-datasheet.pdf` tr.33 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Gói và footprint

Hai gói: TQFN-16 3 × 3 mm (mã gói T1633+4, bản vẽ 21-0136, land pattern 90-0031) và WLP-9 (mã W91F1+1, bản vẽ 21-0896). Land pattern 90-0031 nằm ở trang web Maxim, không có trong PDF: tải riêng khi vẽ footprint. WLP: datasheet chỉ dẫn tới Application Note 1891.

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| TQFN-16, thân | D × E = 3,00 × 3,00 mm (2,90–3,10); cao A 0,75 mm (0,70–0,80); A1 0–0,05 mm; A2 0,20 mm REF | `source/max98357a-datasheet.pdf` tr.36; tr.37 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TQFN-16, chân | Bước e = 0,50 mm; rộng b 0,25 mm (0,20–0,30); dài L 0,40 mm (0,30–0,50); k tối thiểu 0,25 mm; 4 chân mỗi cạnh (ND = NE = 4) | `source/max98357a-datasheet.pdf` tr.37 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TQFN-16, exposed pad (T1633-4) | D2 = E2 = 1,10 mm nom (0,95–1,25); pin ID cạnh 0,35 mm × 45° | `source/max98357a-datasheet.pdf` tr.37 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| TQFN-16, chân 1 | Nhìn từ trên (hình tr.15): chân 1 (DIN) ở cạnh dưới, ngoài cùng bên trái, kề chân 16 (BCLK) ở cạnh trái; đánh số ngược chiều kim đồng hồ: 1–4 cạnh dưới, 5–8 cạnh phải, 9–12 cạnh trên, 13–16 cạnh trái. Bản vẽ 21-0136 có pin #1 ID vát 0,35 mm × 45° ở pad nhiệt | `source/max98357a-datasheet.pdf` tr.15; tr.36 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| WLP-9 | 1,347 × 1,437 mm (±0,025), cao 0,64 mm (±0,05), bước bump 0,40 mm, bump Ø 0,27 mm (±0,03), lưới 3 × 3 (A1 đến C3), không bỏ bump nào | `source/max98357a-datasheet.pdf` tr.35 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| WLP-9, ví dụ layout | Hình 23 (layout mẫu kênh trái, gain 12 dB) ghi kích thước 1,78 mm và 2,49 mm; bump giữa (GAIN_SLOT) nối với bump GND kề bên, không cần via | `source/max98357a-datasheet.pdf` tr.34 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mã order, top mark | MAX98357AETE+ và AETE+T: TQFN-16, không top mark. MAX98357AEWL+T: WLP-9, top mark +AKM. MAX98357AGTE/V+: TQFN-16, −40 đến +105 °C. Các bản B tương ứng (BETE+, BEWL+T: +AKN) | `source/max98357a-datasheet.pdf` tr.34 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Breakout, không thuộc datasheet chip

Datasheet trên chỉ mô tả chip. Breakout dùng trên BB0 và BB1 không có datasheet đi kèm trong repo: nhãn chân, điện trở kéo trên SD_MODE, chân GAIN nối sẵn ra sao, tụ nguồn trên module phải nhìn mạch thật. Nhiều breakout kéo SD_MODE lên VDD qua điện trở và nối GAIN_SLOT theo cách riêng. Kiểm bằng mắt và đồng hồ trước khi nối. Khi biết, ghi vào đây cùng ngày đo.

### Breakout MAX98357A I2S (bo tím)

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Thứ tự chân | 1 hàng 7 chân, bước 2,54 mm: LRC, BCLK, DIN, GAIN, SD, GND, Vin | Ảnh sản phẩm người làm gửi, 2026-12-21 | Xem trên ảnh shop, chưa đối chiếu board thật |
| Đầu ra loa | Terminal vít 2 chân (−, +) ở cạnh đối diện hàng chân | Ảnh sản phẩm người làm gửi, 2026-12-21 | Xem trên ảnh shop, chưa đối chiếu board thật |
| Biến thể | Shop bán hai bản: chip QFN và chip BGA, cùng thứ tự chân | Ảnh sản phẩm người làm gửi, 2026-12-21 | Xem trên ảnh shop |
