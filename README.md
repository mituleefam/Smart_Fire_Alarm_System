# Smart Fire Alarm System (nhóm 20)

ESP32 + MQ-2 + DHT11 → MQTT (EMQX) → Node-RED → Dashboard, MongoDB Atlas, Discord.

## Cấu trúc

```
docs/                     Quy định đồ án, plan nhóm, hướng dẫn, ghi chú
firmware/
  SmartFire/              Firmware chính (mở SmartFire.ino bằng Arduino IDE)
  tests/
    doc_mq2_dht11/        Thử đọc MQ-2 và DHT11 qua Serial (giai đoạn 1)
    check_wifis/          Quét các mạng WiFi 2.4 GHz mà ESP32 nhìn thấy
node-red/
  flows.json              Flow Node-RED (tab Cảm biến, Cảnh báo, Cloud, Điều khiển)
```

## Điều khiển bơm và cửa (Bảo)

| Luồng | Topic | Payload |
|---|---|---|
| Web → ESP32 → relay → bơm (ID 2) | `nhom20/fire/cmd/pump` | `{"state":"ON"}` / `{"state":"OFF"}` |
| Web → ESP32 → servo cửa (ID 5) | `nhom20/fire/cmd/door` | `{"state":"OPEN"}` / `{"state":"CLOSED"}` |
| ESP32 → web, xác nhận trạng thái thật | `nhom20/fire/ack` | `{"dev":"pump","state":"ON"}`, `{"dev":"door","state":"OPEN"}` |

- Code ESP32: `firmware/SmartFire/actuators.cpp`. Chân, góc cửa, mức kích relay, thời gian bơm tối đa nằm trong `config.h`.
- Cần thêm thư viện **ESP32Servo** (Library Manager).
- Bơm tự tắt sau `PUMP_MAX_ON_MS` (mặc định 30 s). Mỗi lần ESP32 kết nối lại MQTT sẽ gửi lại trạng thái bơm và cửa.
- Tab Node-RED `Điều khiển`: công tắc "Phun nước" và nút Mở/Đóng cửa chỉ đổi trạng thái khi nhận ack từ ESP32.

## Website (Dashboard 2.0)

Mở `http://localhost:1880/dashboard`. Trang **Đăng nhập** hiện trước; đăng nhập đúng mới hiện các trang còn lại.

| Trang | Tab Node-RED | Nội dung |
|---|---|---|
| Đăng nhập | `Tài khoản` | Đăng ký, đăng nhập (ID 9). Mật khẩu băm `scrypt` + salt, lưu collection `users`. Đăng xuất ở mỗi trang |
| Giám sát | `Cảm biến`, `Điều khiển` | Khói, nhiệt độ, độ ẩm, trạng thái thiết bị (ID 1, 4); bơm, cửa (ID 2, 5) |
| Lịch sử | `Lịch sử` | Chọn 1/6/24 giờ, biểu đồ khói, nhiệt độ, độ ẩm từ MongoDB (ID 7) |
| AI dự đoán | `AI dự đoán` | Hồi quy tuyến tính dự đoán 10 phút tới, z-score phát hiện bất thường, mức nguy cơ Thấp/Trung bình/Cao (ID 10) |

- Trang Lịch sử và AI đọc collection `sensor_logs_test` (biến `COLLECTION` đầu node function). Đổi khi nhóm đổi tên collection.
- Phiên đăng nhập giữ trong bộ nhớ Node-RED theo từng trình duyệt; khởi động lại Node-RED thì phải đăng nhập lại.

## Cài đặt nhanh

**Firmware**
1. Copy `firmware/SmartFire/secrets.example.h` thành `secrets.h`, điền WiFi và tài khoản MQTT.
2. `secrets.h` đã nằm trong `.gitignore`, không commit.

**Node-RED**
1. Cài node: `@flowfuse/node-red-dashboard`, `node-red-contrib-mongodb4`.
2. Menu ☰ → Import → chọn `node-red/flows.json`.
3. File này **không chứa mật khẩu**. Sau khi import phải tự nhập lại:
   - Node broker `EMQX`: username và password MQTT.
   - Node `mongodb4-client`: username và password database Atlas.
   - Biến môi trường `DISCORD_WEBHOOK` (URL webhook Discord) trước khi chạy Node-RED.
4. Tab `Cloud` chỉ bật trên **một máy**, máy còn lại Disable tab để tránh ghi trùng.

Mỗi khi sửa flow: Export lại toàn bộ flow, ghi đè `node-red/flows.json`, rồi commit.
