#include <Arduino.h>
#include "pins.h"
#include <Pump.h>

void setup() {
  Serial.begin(115200);
  Pump_Init(PIN_RELAY_PUMP, LOW);
}

void loop() {
  if (Pump_Is_On()) {
    Pump_Off();
    Serial.println("Pump OFF");
  } else {
    Pump_On();
    Serial.println("Pump ON");
  }
  delay(3000);
}
