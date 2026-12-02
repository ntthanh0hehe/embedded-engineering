# Mutex bảo vệ counter — main.c hoàn chỉnh

ESP32 cổ điển · ESP-IDF 5.4 · chưa kiểm thử build/board.

## Chuẩn bị
- Dùng project ESP-IDF mặc định; các ví dụ không cần ngoại vi ngoài LED GPIO25.
- Thử chu kỳ 100 ms và đo dt bằng esp_timer_get_time. Không in log trong chu kỳ điều khiển nhanh.

## Build và nạp
```bash
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

## Kết quả mong đợi
count=20000. Hai tín hiệu done xác nhận cả hai task đã xong.

[Đọc bài học](https://ntthanh0hehe.github.io/embedded-engineering/#esp32-3)
