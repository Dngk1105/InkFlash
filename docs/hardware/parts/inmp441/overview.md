# INMP441

Mic MEMS số omni (lỗ âm ở đáy), xuất I2S 24 bit, nối thẳng vi điều khiển, không cần codec. Chỉ dùng trên breakout ở breadboard; mic của sản phẩm chưa chốt. Trên BB1 dùng lại breakout từ BB0.

Datasheet: `source/inmp441-datasheet.pdf` (InvenSense, DS-INMP441-00, Rev 1.0, 2014-02-06; bản lấy từ mirror của Farnell. Mouser có Rev 1.1 ngày 2014-05-21 nhưng tải về không được). Số trang `tr.N` là số trang in trên PDF.

- Chân L/R phải nối GND hoặc 3V3, không để hở. Datasheet chỉ ghi mức thấp là kênh trái, mức cao là kênh phải; không ghi mức mặc định khi chân hở.

## Chân (gói 9 chân, nhìn từ đáy)

| Chân | Tên | Chức năng | Nguồn | Trạng thái |
|---|---|---|---|---|
| 1 | SCK | Serial-data clock của I2S | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 2 | SD | Serial-data out của I2S. Tri-state khi không phát; nên có điện trở kéo xuống 100 kΩ trên đường SD | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 3 | WS | Word select của I2S | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 4 | L/R | Chọn kênh. Thấp: mic xuất ở kênh trái. Cao: kênh phải | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 5, 6, 9 | GND | Đất | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 7 | VDD | Nguồn 1,8 đến 3,3 V; tụ 0,1 µF nối với chân 6 | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| 8 | CHIPEN | Thấp: tắt mic, vào power-down. Cao (VDD): bật | `source/inmp441-datasheet.pdf` tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Nguồn, hiệu năng

Điều kiện đo: TA −40 đến 85 °C, VDD 1,8 đến 3,3 V, clock 2,4 MHz (tr.4).

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| VDD vận hành | Min 1,62 V, max 3,63 V (bảng điện); văn bản chân ghi 1,8 đến 3,3 V | `source/inmp441-datasheet.pdf` tr.4; tr.8 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tối đa tuyệt đối | VDD −0,3 đến +3,63 V. Chân số: −0,3 V đến VDD + 0,3 V hoặc 3,63 V, lấy giá trị nhỏ hơn. Nhiệt độ vận hành −40 đến +85 °C, lưu trữ −55 đến +150 °C | `source/inmp441-datasheet.pdf` tr.6 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, VDD = 1,8 V | Normal typ 1,4 mA, max 1,6 mA. Standby max 0,8 mA. Power-down max 2 µA | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Dòng, VDD = 3,3 V | Normal typ 2,2 mA, max 2,5 mA. Standby max 0,8 mA. Power-down max 4,5 µA | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Sensitivity | −26 dBFS typ (min −29, max −23), 1 kHz, 94 dB SPL | `source/inmp441-datasheet.pdf` tr.4; tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| SNR | 61 dBA typ (20 Hz–20 kHz, A-weighted) | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| EIN, dynamic range | 33 dBA SPL; 87 dB | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Noise floor | −87 dBFS typ (20 Hz–20 kHz, A-weighted, RMS) | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đáp tuyến tần số | −3 dB ở 60 Hz và ở 15 kHz | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| THD | Max 3 % ở 105 dB SPL | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Âm lượng tối đa | 120 dB SPL (đỉnh) | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| PSR | −75 dBFS typ (217 Hz, 100 mVp-p chồng lên VDD = 1,8 V) | `source/inmp441-datasheet.pdf` tr.4 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Output code | −26 dBFS tương ứng đỉnh 420.426 (full-scale 2^23 − 1) cho tín hiệu 1 kHz, 1 Pa RMS | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Giao diện I2S, clock

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Định dạng | I2S slave, 24 bit bù hai, MSB trước; MSB trễ một chu kỳ SCK so với đầu mỗi nửa frame | `source/inmp441-datasheet.pdf` tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Số SCK mỗi frame | Phải đúng 64 chu kỳ SCK cho mỗi frame stereo (32 mỗi word): fSCK = 64 × fWS | `source/inmp441-datasheet.pdf` tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| fSCK | 0,5 đến 3,2 MHz; chu kỳ SCK tối thiểu 312 ns; SCK high và low tối thiểu 50 ns | `source/inmp441-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| fWS (sample rate) | 7,8 đến 50 kHz | `source/inmp441-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| WS | Setup tối thiểu 0 ns, hold tối thiểu 20 ns so với SCK | `source/inmp441-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Mức logic vào | L/R, WS, SCK: VIH min 0,7 × VDD; VIL max 0,25 × VDD | `source/inmp441-datasheet.pdf` tr.5 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| SD | Tri-state ngay sau LSB để mic khác dùng chung đường. Cần điện trở 100 kΩ kéo xuống trên đường SD khi mọi mic tri-state | `source/inmp441-datasheet.pdf` tr.8; tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Stereo | Hai mic dùng chung SD: một mic L/R thấp, một mic L/R cao | `source/inmp441-datasheet.pdf` tr.11 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Bộ lọc số | Band-pass: high-pass −3 dB ở 3,7 Hz (tại fS = 48 kHz), low-pass dải thông 0,423 × fS (20,3 kHz ở 48 kHz), ripple ±0,04 dB, suy hao dải chặn 60 dB. Group delay 17,2/fS (359 µs ở 48 kHz) | `source/inmp441-datasheet.pdf` tr.4; tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Chế độ nguồn, khởi động

| Thông số | Giá trị | Nguồn | Trạng thái |
|---|---|---|---|
| Khởi động sau khi cấp VDD | Ngõ ra bằng 0 trong 2^18 chu kỳ SCK đầu (85 ms ở SCK = 3,072 MHz) | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Normal | SCK chạy và CHIPEN cao | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Standby | SCK dừng, CHIPEN cao. Chạy lại sau 2^14 chu kỳ SCK (5 ms ở 3,072 MHz). Chỉ vào standby từ normal, không chuyển thẳng giữa standby và power-down | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Power-down | CHIPEN thấp, bất kể SCK. Chạy lại sau 2^17 chu kỳ SCK (43 ms ở 3,072 MHz) khi CHIPEN lên cao mà SCK đang chạy | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Không cấp clock khi chưa có nguồn | Không nên cấp WS, SCK khi VDD chưa có điện: bật các diode bảo vệ ESD liên tục, ảnh hưởng độ bền | `source/inmp441-datasheet.pdf` tr.10 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Đồng bộ nhiều mic | Hai mic bật riêng cần tới 0,35 ms sau khi enable để đồng bộ | `source/inmp441-datasheet.pdf` tr.13 | Đọc từ datasheet, chưa đo, 2026-12-21 |
| Tụ nguồn | 0,1 µF X7R hoặc tốt hơn, sát chân VDD | `source/inmp441-datasheet.pdf` tr.15 | Đọc từ datasheet, chưa đo, 2026-12-21 |

## Breakout, không thuộc datasheet chip

Datasheet trên chỉ mô tả chip. Breakout GY-INMP441 hoặc tương đương: nhãn chân, chân CHIPEN có nối sẵn lên VDD hay không, điện trở kéo SD, tụ nguồn phải nhìn mạch thật. Datasheet chip chỉ có chân SCK, SD, WS, L/R, VDD, GND, CHIPEN; module có thể ghi nhãn khác hoặc bỏ bớt chân. Kiểm bằng mắt trước khi nối. Khi biết, ghi vào đây cùng ngày đo.
