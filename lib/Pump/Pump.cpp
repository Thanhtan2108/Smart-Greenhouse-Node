#include "Pump.h"
#include <Arduino.h>

static uint8_t pinPump;
static uint8_t activeLevelPump;
static bool pumpOn = false;

void Pump_Init(uint8_t pin, uint8_t activeLevel) {
    pinPump = pin;
    activeLevelPump = activeLevel;
    pumpOn = false;
    digitalWrite(pin, !activeLevel);
    pinMode(pin, OUTPUT);
}

void Pump_On() {
    pumpOn = true;
    digitalWrite(pinPump, activeLevelPump);
}

void Pump_Off() {
    pumpOn = false;
    digitalWrite(pinPump, !activeLevelPump);
}

bool Pump_Is_On() {
    return pumpOn;
}
