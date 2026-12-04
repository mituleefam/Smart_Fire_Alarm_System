// config.h
#pragma once
#define GROUP_ID "nhom20"
#define TOPIC_SMOKE  GROUP_ID "/fire/smoke"
#define TOPIC_DHT    GROUP_ID "/fire/dht"
#define TOPIC_STATUS GROUP_ID "/fire/status"

// Bảo: lệnh từ web xuống ESP32 và phản hồi trạng thái thật
#define TOPIC_CMD_PUMP GROUP_ID "/fire/cmd/pump"  // {"state":"ON"} / {"state":"OFF"}
#define TOPIC_CMD_DOOR GROUP_ID "/fire/cmd/door"  // {"state":"OPEN"} / {"state":"CLOSED"}
#define TOPIC_ACK      GROUP_ID "/fire/ack"       // {"dev":"pump","state":"ON"}, {"dev":"door","state":"OPEN"}

const int PIN_MQ2 = 34;
const int PIN_DHT = 33;

const unsigned long SENSOR_PERIOD_MS = 2000;  // chu kỳ gửi; 2 s là mức nhỏ nhất DHT11 đọc được giá trị mới
const unsigned long WARMUP_MS = 60000;        // thời gian nung nóng sau khi bật

// Ngưỡng đã hiệu chuẩn, đơn vị mV:
//   không khí sạch ~142 mV; xả gas bật lửa sát cảm biến ~560-605 mV.
// WARN ~2 lần nền; DANGER thấp hơn đỉnh gas bật lửa ~110 mV để chắc chắn kích hoạt khi demo.
// PHẢI trùng WARN_MV / DANGER_MV trong node "Hồi quy + z-score" và vạch màu đồng hồ Khói ở Node-RED.
const int WARN_MV = 300;
const int DANGER_MV = 450;
const int HYST_MV = 30;  // vùng trễ, tránh nhảy trạng thái liên tục quanh ngưỡng

// ---- Bảo: cảm biến lửa → còi (ID 3), chạy ngay trên ESP32, không cần mạng ----
const int PIN_FLAME = 27;                     // chân DO của LM393: LOW = thấy lửa
const int PIN_BUZZER = 25;                    // còi active: HIGH = kêu
const unsigned long FLAME_HOLD_MS = 2000;     // hết lửa 2 giây mới tắt còi (tránh kêu ngắt quãng)

// ---- Bảo: relay bơm (ID 2) và servo cửa (ID 5) ----
const int PIN_RELAY = 26;
const bool RELAY_ACTIVE_HIGH = true;          // jumper relay ở H: HIGH = đóng. Đặt false nếu để jumper ở L
const unsigned long PUMP_MAX_ON_MS = 30000;   // an toàn: bơm tự tắt sau 30 s, tránh chạy khô

// Servo SG90 180°: điều khiển theo góc, tự giữ góc
const int PIN_SERVO = 13;
const int DOOR_CLOSED_DEG = 0;                // góc khi đóng cửa (dò bằng firmware/tests/servo_test)
const int DOOR_OPEN_DEG = 90;                 // góc khi mở cửa (chỉnh theo mô hình)
const unsigned long DOOR_STEP_MS = 10;        // quay từ từ: mỗi 10 ms đi 1°, cửa không bị giật mạnh