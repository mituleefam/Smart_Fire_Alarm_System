// servo_test.ino – Bảo: thử servo SG90 một mình, không cần WiFi/MQTT
// Nối: dây cam → GPIO13, dây đỏ → chân 5V (VIN) của ESP32, dây nâu → GND
// Serial Monitor 115200, gõ rồi Enter:
//   o      → mở cửa (OPEN_DEG)
//   c      → đóng cửa (CLOSED_DEG)
//   s      → quét 0° → 180° → 0° để xem servo quay đủ góc
//   0..180 → quay tới đúng góc đó, dùng để tìm góc mở/đóng hợp với mô hình
#include <ESP32Servo.h>

const int PIN_SERVO = 13;
const int CLOSED_DEG = 0;
const int OPEN_DEG = 90;

Servo s;

void moveTo(int deg) {
  deg = constrain(deg, 0, 180);
  s.write(deg);
  Serial.printf("Servo -> %d do\n", deg);
}

void setup() {
  Serial.begin(115200);
  s.setPeriodHertz(50);           // SG90: xung 50 Hz
  s.attach(PIN_SERVO, 500, 2400); // 500 µs = 0°, 2400 µs = 180°
  moveTo(CLOSED_DEG);
  Serial.println("Go: o (mo), c (dong), s (quet), hoac so 0-180");
}

void loop() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  if (cmd == "o") moveTo(OPEN_DEG);
  else if (cmd == "c") moveTo(CLOSED_DEG);
  else if (cmd == "s") {
    for (int d = 0; d <= 180; d += 5) { s.write(d); delay(30); }
    for (int d = 180; d >= 0; d -= 5) { s.write(d); delay(30); }
    Serial.println("Quet xong");
  } else if (cmd.length() > 0 && isDigit(cmd[0])) moveTo(cmd.toInt());
  else if (cmd.length() > 0) Serial.println("Lenh khong hop le");
}
