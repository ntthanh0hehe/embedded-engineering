# STA có retry theo task — main.c hoàn chỉnh (điền Wi-Fi local)

ESP32 cổ điển · ESP-IDF 5.4 · chưa kiểm thử build/board.

## Chuẩn bị
- Tạo project riêng; dùng mạng WPA2 2,4 GHz của phòng lab. Điền SSID/password trong bản local, không commit credentials hoặc sdkconfig chứa secret. Ví dụ RAM storage tránh lưu credentials vào NVS của Wi-Fi.
- Khởi tạo NVS → netif → event loop → default STA netif → wifi init → register handlers → mode/config → start.

## Build và nạp
```bash
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

## Kết quả mong đợi
Khi đúng mạng, IP ready; khi tắt AP, ghi reason và thử lại có delay tăng. Demo luôn muốn kết nối; chưa có API disconnect chủ động.

[Đọc bài học](https://ntthanh0hehe.github.io/embedded-engineering/#esp32-6)
