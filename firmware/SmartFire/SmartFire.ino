// SmartFire.ino
#include "net.h"
#include "sensors.h"
#include "actuators.h"
#include "flame.h"

void setup() {
  Serial.begin(115200);
  actuatorsSetup();  // trước tiên: tắt relay, đưa cửa về vị trí đóng
  flameSetup();      // ID 3: lửa → còi, chạy task riêng, không cần mạng
  sensorsSetup();
  netOnCommand(actuatorsHandleCommand);
  netOnConnect(actuatorsPublishState);
  netSetup();
}

void loop() {
  netLoop();
  sensorsLoop();
  actuatorsLoop();
}
