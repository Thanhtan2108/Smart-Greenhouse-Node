#include <Arduino.h>
#include "pins.h"
#include "RoofServo.h"

void setup() {
    Serial.begin(115200);
    if (!Roof_Init(PIN_SERVO, 0)) {
        Serial.println("Roof init failed");
    }
}

void loop() {
    const uint8_t angles[] = {0, 45, 90};
    for (uint8_t i = 0; i < 3; i++) {
        Roof_Set_Angle(angles[i]);
        Serial.printf("angle=%u pulse=%u us\n", Roof_Get_Angle(), Roof_Get_Pulse_Us());
        delay(1000);
    }
}
