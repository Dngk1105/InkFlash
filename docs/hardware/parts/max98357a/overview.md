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
| Nhiệt độ | Vận hành −40 đến +85 °C; lưu trữ −65 đến +150 °C; Tj tối đa +150 °C | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Nhiệt trở | TQFN: θJA 48 °C/W, θJC 7 °C/W, công suất tản liên tục (TA = 70 °C) 1666 mW, giảm 20,8 mW/°C. WLP: θJA 73 °C/W | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Công suất ra, gain, bảo vệ

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Công suất ra, THD+N 10 %, gain 12 dB | VDD = 5 V: 3,2 W (4 Ω + 33 µH); 1,8 W (8 Ω + 68 µH). VDD = 3,7 V: 0,93 W (8 Ω + 68 µH) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Công suất ra, THD+N 1 %, gain 12 dB | VDD = 5 V: 2,5 W (4 Ω); 1,4 W (8 Ω). VDD = 3,7 V: 0,77 W (8 Ω) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Công suất ở VDD = 3,3 V | Datasheet không ghi. Xu hướng: giảm theo VDD (8 Ω, THD+N 10 %: 1,8 W ở 5 V xuống 0,93 W ở 3,7 V) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Hiệu suất | 92 % typ (8 Ω + 68 µH, THD+N 10 %, 1 kHz, gain 12 dB) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| THD+N | Typ 0,013 % (1 kHz, 0,5 W, 8 Ω + 68 µH); typ 0,02 %, max 0,06 % (1 W, 4 Ω, WLP) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dynamic range, output noise | 103,5 dB; 22,8 µVRMS (A-weighted, 24/32-bit) | `source/max98357a-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| PSRR | Min 60 dB, typ 75 dB (VDD 2,5–5,5 V); 77 dB ở 217 Hz; 60 dB ở 10 kHz | `source/max98357a-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT nối GND qua 100 kΩ ±5 % | 15 dB (min 14,4, max 15,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT nối GND | 12 dB (min 11,4, max 12,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT để hở | 9 dB (min 8,4, max 9,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT nối VDD | 6 dB (min 5,4, max 6,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Gain, GAIN_SLOT nối VDD qua 100 kΩ ±5 % | 3 dB (min 2,4, max 3,6) | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức ra | Output (dBV) = input (dBFS) + 2,1 dB + gain (dB). Ở chế độ TDM gain cố định 12 dB | `source/max98357a-datasheet.pdf` tr.28; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Giới hạn dòng loa | 2,8 A typ; vượt thì tắt ngõ ra khoảng 100 µs rồi bật lại, lặp đến khi hết lỗi | `source/max98357a-datasheet.pdf` tr.5; tr.28 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Class D | Tần số chuyển mạch 300 kHz, spread-spectrum ±20 kHz, không cần bộ lọc ngõ ra. Loa cần điện cảm nối tiếp lớn hơn 10 µH (loa 8 Ω thường 20–100 µH) | `source/max98357a-datasheet.pdf` tr.5; tr.28; tr.33 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Giao diện I2S

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Định dạng | MAX98357A: I2S chuẩn (data trễ một BCLK sau khi LRCLK đổi). MAX98357B: left-justified. Cả hai nhận TDM (frame sync) tối đa 8 slot. Không cần MCLK | `source/max98357a-datasheet.pdf` tr.1; tr.16; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sample rate | 8 kHz đến 96 kHz. LRCLK chỉ hỗ trợ 8, 16, 32, 44,1, 48, 88,2, 96 kHz. 11,025, 12, 22,05, 24 kHz không được hỗ trợ | `source/max98357a-datasheet.pdf` tr.1; tr.16; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Độ phân giải | I2S/LJ: 16, 24 hoặc 32 bit. TDM: 16 hoặc 32 bit | `source/max98357a-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| BCLK | Phải bằng 32, 48 hoặc 64 lần LRCLK (I2S/LJ). Dải tần 0,2432 đến 25,804 MHz. BCLK high và low tối thiểu 15 ns | `source/max98357a-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Phân cực | MAX98357A: LRCLK thấp là kênh trái; data lấy mẫu ở sườn lên của BCLK | `source/max98357a-datasheet.pdf` tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| LRCLK, BCLK sau khi bật | Không được ngắt LRCLK khi BCLK còn chạy: có thể ra điện áp DC lớn ở ngõ ra. Mất BCLK thì chip vào standby | `source/max98357a-datasheet.pdf` tr.16; tr.17 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Khởi động | Chỉ yêu cầu LRCLK bắt đầu trong vòng 1/2 chu kỳ LRCLK sau BCLK. Riêng BCLK = 256 kHz (LRCLK 8 kHz) có thêm điều kiện: chờ 10 µs sau khi VDD > 2,3 V và SD_MODE cao, rồi mới cấp clock; clock bắt đầu từ mức thấp | `source/max98357a-datasheet.pdf` tr.18; tr.19 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Jitter | BCLK và LRCLK chịu RMS jitter 0,5 ns dưới 40 kHz, 12 ns băng rộng | `source/max98357a-datasheet.pdf` tr.6; tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức logic vào | VIH min 1,3 V; VIL max 0,6 V (DIN, BCLK, LRCLK). Setup và hold của DIN, LRCLK so với BCLK: tối thiểu 10 ns | `source/max98357a-datasheet.pdf` tr.6; tr.7 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| DC blocker | −3 dB ở 3,7 Hz | `source/max98357a-datasheet.pdf` tr.16 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## SD_MODE: shutdown và chọn kênh

Ở chế độ I2S/LJ, điện áp chân SD_MODE quyết định shutdown hoặc kênh phát (tr.17, bảng 5). Điểm chuyển của comparator: B0 0,16 V, B1 0,77 V, B2 1,4 V (typ; hình 4 tr.18). Chân SD_MODE có điện trở kéo xuống khoảng 100 kΩ (92–108 kΩ, tr.7).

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

## Breakout, không thuộc datasheet chip

Datasheet trên chỉ mô tả chip. Breakout dùng trên BB0 và BB1 không có datasheet đi kèm trong repo: nhãn chân, điện trở kéo trên SD_MODE, chân GAIN nối sẵn ra sao, tụ nguồn trên module phải nhìn mạch thật. Nhiều breakout kéo SD_MODE lên VDD qua điện trở và nối GAIN_SLOT theo cách riêng. Kiểm bằng mắt và đồng hồ trước khi nối. Khi biết, ghi vào đây cùng ngày đo.
