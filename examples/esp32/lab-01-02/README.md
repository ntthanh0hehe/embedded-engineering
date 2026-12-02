# Nút nhấn debounce — main.c hoàn chỉnh

ESP32 cổ điển · ESP-IDF 5.4 · chưa kiểm thử build/board.

## Chuẩn bị
- Cài ESP-IDF 5.4 cho target esp32 theo tài liệu chính thức, kích hoạt môi trường terminal và kiểm tra idf.py --version.
- Tạo thư mục lab01/main; lưu file CMakeLists.txt gốc và main/CMakeLists.txt theo mẫu chung bên dưới, lưu ví dụ vào main/main.c.
- Nối LED GPIO25 → điện trở 330 Ω → anode LED, cathode → GND. Nút GPIO27 → GND. Chọn đúng /dev/ttyUSBx; nếu permission lỗi kiểm tra nhóm dialout và đăng nhập lại.
- Chạy idf.py set-target esp32; idf.py build; idf.py -p /dev/ttyUSB0 flash monitor. Ctrl+] để thoát monitor.

## Build và nạp
```bash
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

## Kết quả mong đợi
Giữ nút không làm LED đảo liên tục; cần 3 mẫu giống nhau để xác nhận.

[Đọc bài học](https://ntthanh0hehe.github.io/embedded-engineering/#esp32-1)
