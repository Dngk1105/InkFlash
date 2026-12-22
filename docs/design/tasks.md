# Chia task

## Vấn đề

Nhiều task cùng sửa một state dễ sinh race condition. Mỗi task tốn thêm stack trong RAM, và trước deep sleep phải dừng
đúng mọi task. Máy chạy pin, deep sleep là chính, nên cần càng ít task càng tốt.

## Cách xử lý

| Task | Việc | Vì sao tách |
|---|---|---|
| Main task | Giữ toàn bộ state: nhận message, chạy gesture, gọi app, ghi log, quyết định ngủ | Một owner sửa state thì không cần lock |
| Display task | Owner duy nhất của panel: take frame, gọi driver, chờ panel | Panel bận trong suốt DRF |
| Helper task | Chỉ tạo cho việc chặn lâu (ví dụ đẩy âm thanh liên tục, WiFi) | Tránh chặn main task |

Thông số kích thước stack, độ ưu tiên và chiều dài main queue không ghi tại đây:

- Main task và main queue (`kTaskStackBytes`, `kTaskPriority`, `kTaskCore`, `kQueueLength`): `components/ink_system/ink_system.cpp`
  (contract khởi động tại `ink_system.hpp`).
- Display task (`TASK_STACK_BYTES`, `TASK_PRIORITY`): `components/ink_display/ink_display.c`.
- Timer và deep sleep: `components/ink_platform/include/ink_platform.h`.

### Luật

- Event từ ISR và helper task đi vào main queue dưới dạng message. Helper task không sửa state của main task.
- Callback của `esp_timer` chạy trên task `esp_timer` (helper task) nên chỉ được post message vào main queue.
- Main task không chờ lâu cho một việc chặn; việc chậm phải chuyển sang helper task.
- Module cần tách ra task riêng về sau phải giao tiếp bằng message, không gọi hàm chéo.
- `core/` và `apps/` không cấp phát heap sau boot; dùng RAII (`FrameLease`) và static pool để tránh tranh chấp
  allocator và phân mảnh RAM nội.

### Core của từng task

ESP32-S3 có 2 core. Main task và display task cùng ghim vào một core; `app_main`, task `esp_timer`, ISR của GPIO và ISR
của SPI chạy trên core kia.

- **Vì sao ghim main task:** FreeRTOS tự ghim task vào core đang chạy khi task dùng FPU lần đầu, và FSRS dùng `float`. Để
  `tskNO_AFFINITY` thì main task vẫn bị ghim, nhưng vào core nào phụ thuộc thời điểm, nên số đo và lỗi khó lặp lại.
- **Vì sao display task chung core với main task:** hai task nối tiếp nhau, không cần chạy song song. Main task vẽ và submit
  xong thì chờ main queue; display task chờ gửi plane và chờ BUSY bằng ISR và semaphore, nhường core trong suốt DRF.
- **Cái giá:** hai task cùng độ ưu tiên, nên lúc cả hai cùng cần CPU (display task đang decide và dựng old plane, người dùng
  bấm nút) thì chia nhau core theo từng tick. Submit không ngắt main task: display task chạy khi main task chờ hoặc ở tick
  kế tiếp.
- Số core khai báo một chỗ trong `system`; `display` nhận qua `task_core` của `ink_display_start()`.

### Vùng nhớ cho stack và ISR

ESP32-S3 có RAM nội và PSRAM ngoài chip. Ràng buộc của ESP-IDF v6.1:

| Ràng buộc | Hệ quả |
|---|---|
| Lúc ghi flash, cache tắt nên PSRAM không đọc được | Task ghi file phải có stack trong RAM nội |
| Task có stack trong PSRAM không được gọi light sleep hay deep sleep | Main task phải có stack trong RAM nội |
| ISR không được đụng dữ liệu trong PSRAM | Dữ liệu và hàm ISR (gồm post từ ISR) phải nằm trong RAM nội / IRAM |

Nguồn: `C:\esp\v6.1\esp-idf\docs\en\api-guides\external-ram.rst`, `docs\en\api-reference\system\sleep_modes.rst`; phần FPU:
`docs\en\api-reference\system\freertos_idf.rst`.

### Đo stack, heap và CPU

Bản debug có thêm module `ink_diag`: gõ lệnh `diag` qua cổng USB để xem stack còn trống thấp nhất của từng task, heap,
chỗ trống thấp nhất của main queue và phần CPU mỗi task dùng. Module này cũng so heap trước `App::start()` với sau
`App::stop()` và ghi log khi hai số lệch nhau.

Task của console chỉ đọc số liệu, không sửa state của main task. Bản release không có module này: các hàm của nó là
hàm rỗng, nên chỗ gọi không cần `#if`. Lệnh build bản debug nằm ở đầu file `sdkconfig.debug`.

## Tham khảo

- InkBoy (ESP32-S3, e-ink): task chính giữ menu và màn; task riêng cho giả lập, âm thanh, ghi file.
- Flipper Zero chia mỗi service một thread vì STM32 ngủ vẫn giữ RAM; InkFlash deep sleep làm mất RAM.
