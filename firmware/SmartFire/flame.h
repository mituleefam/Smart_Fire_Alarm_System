// flame.h – Bảo: ID 3, cảm biến lửa LM393 → còi buzzer, xử lý ngay trên ESP32
#pragma once
void flameSetup();   // tạo task riêng chạy song song, không bị phần WiFi/MQTT làm chậm
