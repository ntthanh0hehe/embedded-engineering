# Mini shell UART2 — main.c hoàn chỉnh

ESP32 cổ điển · ESP-IDF 5.4 · chưa kiểm thử build/board.

## Chuẩn bị
- ESP32 UART2 TX GPIO17, RX GPIO16 (WROOM-32 thường dùng được; kiểm tra board). Nối USB-TTL 3,3 V TX→RX, RX→TX, GND; không nối 5 V. LED GPIO25 qua 330 Ω.
- Terminal thứ hai mở adapter ở 115200 8N1, line ending LF hoặc CRLF. Console log vẫn ở UART0.

## Build và nạp
```bash
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

## Kết quả mong đợi
led on → OK và LED sáng; led off → OK; dòng dài hơn 63 byte bị bỏ đến LF. Lệnh tách chunk vẫn đọc được.

[Đọc bài học](https://ntthanh0hehe.github.io/embedded-engineering/#esp32-4)
