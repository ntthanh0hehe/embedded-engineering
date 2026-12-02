# Bộ đếm boot — main.c hoàn chỉnh

ESP32 cổ điển · ESP-IDF 5.4 · chưa kiểm thử build/board.

## Chuẩn bị
- Dùng partition table mặc định có NVS. Mở project ESP-IDF, thêm nvs_flash vào dependency nếu dùng component riêng. Ví dụ không xóa flash khi init thất bại.
- Nạp code, reset nhiều lần, quan sát counter tăng; erase-flash xóa dữ liệu và không dùng khi có cấu hình cần giữ.

## Build và nạp
```bash
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

## Kết quả mong đợi
Mỗi lần reset boots tăng; chưa có key bắt đầu từ 1.

[Đọc bài học](https://ntthanh0hehe.github.io/embedded-engineering/#esp32-5)
