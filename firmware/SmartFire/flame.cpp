// flame.cpp – Bảo
// Luồng ID 3: Cảm biến lửa LM393 → ESP32 → còi buzzer.
// Không đi qua mạng: mất WiFi/MQTT còi vẫn kêu.
// Chạy trong một task FreeRTOS riêng (ESP32 có 2 nhân), nên khi loop() đang bận
// kết nối lại MQTT (có thể chặn vài giây) thì việc kiểm tra lửa vẫn chạy đều mỗi 20 ms.
#include <Arduino.h>
#include "config.h"
#include "flame.h"

static void flameTask(void*) {
  bool alarmOn = false;
  unsigned long lastFireMs = 0;
  for (;;) {
    if (digitalRead(PIN_FLAME) == LOW) lastFireMs = millis();  // LOW = thấy lửa
    bool fire = (lastFireMs != 0) && (millis() - lastFireMs < FLAME_HOLD_MS);
    if (fire != alarmOn) {  // chỉ xử lý khi trạng thái đổi
      alarmOn = fire;
      digitalWrite(PIN_BUZZER, fire ? HIGH : LOW);
      Serial.println(fire ? "PHAT HIEN LUA! Coi bat" : "Het lua, coi tat");
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void flameSetup() {
  pinMode(PIN_FLAME, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  // Nhân 0, ưu tiên 1: tách khỏi loop() (chạy ở nhân 1)
  xTaskCreatePinnedToCore(flameTask, "flame", 2048, nullptr, 1, nullptr, 0);
}
