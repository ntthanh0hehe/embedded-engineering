# HTTPS GET giới hạn body + parse JSON — module

ESP32 cổ điển · ESP-IDF 5.4 · chưa kiểm thử build/board.

## Chuẩn bị
- Dùng Wi-Fi đã GOT_IP từ lab 6; đoạn code bên dưới là module ghép vào task network, không phải app_main độc lập. ESP-IDF 5.4: bật certificate bundle trong menuconfig; dùng esp_http_client và esp_netif_sntp.
- Tài liệu nguồn dùng ESP-IDF 6.0: cJSON thành managed component (espressif/cjson); kiểm tra migration guide và component registry đúng phiên bản. Không tự động nâng toàn bộ project 5.4.

## Tích hợp module
Không phải project độc lập. Thêm module vào SRCS của project ứng dụng, thực hiện các điều kiện trong bài học và gọi API tương ứng.

## Kết quả mong đợi
Endpoint HTTPS do bạn quản lý trả {"value":12.5} thì nhận 12.5; body quá lớn, sai JSON, TLS lỗi hoặc HTTP 404 đều trả false.

[Đọc bài học](https://ntthanh0hehe.github.io/embedded-engineering/#esp32-7)
