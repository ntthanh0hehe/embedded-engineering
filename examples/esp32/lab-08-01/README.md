# MQTT command module — ghép vào network task

ESP32 cổ điển · ESP-IDF 5.4 · chưa kiểm thử build/board.

## Chuẩn bị
- Dùng broker riêng trong mạng lab, TLS và tài khoản được cấp quyền theo topic. ESP-IDF 5.4 có ESP-MQTT trong SDK; tài liệu v6.0 dùng idf.py add-dependency espressif/mqtt.
- Gọi module sau Wi-Fi có IP và giờ hợp lệ. Thay URI/credential bằng cấu hình local, không đưa secret lên GitHub. Đoạn dưới chỉ subscribe lệnh LED nhỏ; application phải tạo queue và consumer.

## Tích hợp module
Không phải project độc lập. Thêm module vào SRCS của project ứng dụng, thực hiện các điều kiện trong bài học và gọi API tương ứng.

## Kết quả mong đợi
Kết nối broker: subscribe cmd/led, publish online retained. Payload on/off cập nhật queue; retained cũ và payload không hợp lệ bị từ chối. Consumer task riêng ghi GPIO và publish ack nếu cần.

[Đọc bài học](https://ntthanh0hehe.github.io/embedded-engineering/#esp32-8)
