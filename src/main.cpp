#include <Arduino.h>
#include <pins.h>

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  Serial.println("Smart Greenhouse Node - boot");
}

void loop() {
  static bool on = false;
  on = !on;
  digitalWrite(PIN_LED, on);
  Serial.printf("LED=%d  uptime=%lu ms\n", on, millis());
  
  delay(500);
}
