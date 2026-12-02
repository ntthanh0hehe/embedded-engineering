# Nút ngắt và queue — main.c hoàn chỉnh

ESP32 cổ điển · ESP-IDF 5.4 · chưa kiểm thử build/board.

## Chuẩn bị
- Dùng nút GPIO27 nối GND, pull-up nội, ngắt cạnh xuống. Tạo queue và task trước khi bật ngắt.
- Cài GPIO ISR service một lần với flags=0. Thêm handler cho chân; debounce và log ở task. Ví dụ dưới đây lọc các cạnh cách nhau dưới 150 ms, không phải debounce mức ổn định đầy đủ.

## Build và nạp
```bash
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

## Kết quả mong đợi
Nhấn cách nhau 150 ms: một log mỗi cạnh được chấp nhận; giữ nút không tạo log liên tục.

[Đọc bài học](https://ntthanh0hehe.github.io/embedded-engineering/#esp32-2)
