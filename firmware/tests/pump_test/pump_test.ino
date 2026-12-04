// pump_test.ino – Bảo: thử relay + máy bơm một mình, không cần WiFi/MQTT
// Nối: relay VCC → 5V, GND → GND, IN → GPIO26 (jumper relay ở H).
//      COM relay ← 5V, NO relay → dây đỏ bơm, dây đen bơm → GND.
// Serial Monitor 115200, chế độ "Newline". Gõ rồi Enter:
//   b → bật bơm, t → tắt bơm, n → bật 3 giây rồi tự tắt
const int PIN_RELAY = 26;
const bool RELAY_ACTIVE_HIGH = true;  // để jumper relay ở L thì đổi thành false

void relayWrite(bool on) {
  digitalWrite(PIN_RELAY, (on == RELAY_ACTIVE_HIGH) ? HIGH : LOW);
  Serial.println(on ? "Relay DONG -> bom CHAY" : "Relay MO -> bom DUNG");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_RELAY, OUTPUT);
  relayWrite(false);
  Serial.println("Go: b (bat), t (tat), n (bat 3 giay)");
}

void loop() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  if (cmd == "b") relayWrite(true);
  else if (cmd == "t") relayWrite(false);
  else if (cmd == "n") { relayWrite(true); delay(3000); relayWrite(false); }
  else if (cmd.length() > 0) Serial.println("Lenh khong hop le");
}
