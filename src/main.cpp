#include <Arduino.h>

constexpr uint8_t LED_PIN = 2;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Smart Greenhouse Node - boot");
}

void loop() {
  static bool on = false;
  on = !on;
  digitalWrite(LED_PIN, on);
  Serial.printf("LED=%d  uptime=%lu ms\n", on, millis());
  
  delay(500);
}
