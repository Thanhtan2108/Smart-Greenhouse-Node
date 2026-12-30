#include <Arduino.h>
#include "pins.h"
#include <Fan.h>

void setup() {
  Serial.begin(115200);
  Fan_Init(PIN_RELAY_FAN, LOW);
}

void loop() {
  if (Fan_Is_On()) {
    Fan_Off();
    Serial.println("Fan OFF");
  } else {
    Fan_On();
    Serial.println("Fan ON");
  }
  delay(3000);
}
