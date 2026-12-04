// actuators.cpp – Bảo
// Luồng (2) ID 2: Web → Node-RED → MQTT cmd/pump → ESP32 → relay → bơm → ack
// Luồng ID 5:     Web → Node-RED → MQTT cmd/door → ESP32 → servo SG90 180° → ack
// Cần thư viện "ESP32Servo" (Kevin Harrington) trong Library Manager.
#include <Arduino.h>
#include <ESP32Servo.h>
#include "config.h"
#include "net.h"
#include "actuators.h"

static Servo doorServo;
static bool pumpOn = false;
static unsigned long pumpOnSinceMs = 0;

static bool doorOpen = false;        // trạng thái cửa đã báo lên web
static int doorAngle = DOOR_CLOSED_DEG;   // góc servo hiện tại
static int doorTargetAngle = DOOR_CLOSED_DEG;
static unsigned long lastStepMs = 0;

// Lấy giá trị của khóa "state" trong JSON nhỏ, vd {"state":"ON"} → so với "ON".
// Không dùng thư viện JSON vì payload chỉ có 1 khóa, cố định.
static bool stateIs(const char* payload, const char* value) {
  const char* p = strstr(payload, "\"state\"");
  if (!p) return false;
  p = strchr(p + 7, ':');
  if (!p) return false;
  p++;
  while (*p == ' ' || *p == '\t') p++;
  if (*p != '"') return false;
  p++;
  size_t n = strlen(value);
  return strncmp(p, value, n) == 0 && p[n] == '"';
}

static void publishAck(const char* dev, const char* state) {
  char buf[48];
  snprintf(buf, sizeof(buf), "{\"dev\":\"%s\",\"state\":\"%s\"}", dev, state);
  netPublish(TOPIC_ACK, buf);  // mất mạng thì bỏ qua, lần kết nối sau sẽ báo lại
}

// ---------- Bơm (relay) ----------
static void relayWrite(bool on) {
  digitalWrite(PIN_RELAY, (on == RELAY_ACTIVE_HIGH) ? HIGH : LOW);
}

static void setPump(bool on) {
  pumpOn = on;
  if (on) pumpOnSinceMs = millis();
  relayWrite(on);
  Serial.println(on ? "Bom: BAT" : "Bom: TAT");
  publishAck("pump", on ? "ON" : "OFF");
}

// ---------- Cửa (servo 180°) ----------
// Không quay thẳng 1 phát mà đi từng 1° trong actuatorsLoop() để cửa mở êm,
// servo không kéo dòng đột ngột (tránh sụt áp làm ESP32 reset).
static void setDoor(bool open) {
  doorTargetAngle = open ? DOOR_OPEN_DEG : DOOR_CLOSED_DEG;
  Serial.println(open ? "Cua: dang mo..." : "Cua: dang dong...");
  if (doorAngle == doorTargetAngle) {  // đã ở đúng vị trí
    doorOpen = open;
    publishAck("door", open ? "OPEN" : "CLOSED");
  }
}

static void stepDoor() {
  if (doorAngle == doorTargetAngle) return;
  if (millis() - lastStepMs < DOOR_STEP_MS) return;
  lastStepMs = millis();
  doorAngle += (doorTargetAngle > doorAngle) ? 1 : -1;
  doorServo.write(doorAngle);
  if (doorAngle == doorTargetAngle) {  // tới nơi mới báo ack
    doorOpen = (doorTargetAngle == DOOR_OPEN_DEG);
    Serial.println(doorOpen ? "Cua: MO" : "Cua: DONG");
    publishAck("door", doorOpen ? "OPEN" : "CLOSED");
  }
}

// ---------- API ----------
void actuatorsSetup() {
  // Relay tắt ngay khi khởi động, bơm không tự chạy lúc cắm điện
  pinMode(PIN_RELAY, OUTPUT);
  relayWrite(false);

  // SG90: xung 50 Hz, độ rộng 500–2400 µs ứng với 0–180°
  doorServo.setPeriodHertz(50);
  doorServo.attach(PIN_SERVO, 500, 2400);
  doorServo.write(DOOR_CLOSED_DEG);  // khởi động: cửa về vị trí đóng
}

void actuatorsLoop() {
  stepDoor();

  // An toàn: bơm không được chạy quá PUMP_MAX_ON_MS dù không có lệnh tắt
  if (pumpOn && millis() - pumpOnSinceMs > PUMP_MAX_ON_MS) {
    Serial.println("Bom chay qua lau, tu tat");
    setPump(false);
  }
}

void actuatorsHandleCommand(const char* topic, const char* payload) {
  if (strcmp(topic, TOPIC_CMD_PUMP) == 0) {
    if (stateIs(payload, "ON")) setPump(true);
    else if (stateIs(payload, "OFF")) setPump(false);
    else Serial.println("Lenh bom khong hop le");
  } else if (strcmp(topic, TOPIC_CMD_DOOR) == 0) {
    if (stateIs(payload, "OPEN")) setDoor(true);
    else if (stateIs(payload, "CLOSED")) setDoor(false);
    else Serial.println("Lenh cua khong hop le");
  }
}

void actuatorsPublishState() {
  // Vừa (re)connect: báo trạng thái thật để web hiển thị đúng
  publishAck("pump", pumpOn ? "ON" : "OFF");
  publishAck("door", doorOpen ? "OPEN" : "CLOSED");
}
