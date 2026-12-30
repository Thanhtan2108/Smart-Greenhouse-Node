#include "Fan.h"
#include <Arduino.h>

static uint8_t pinFan;
static uint8_t activeLevelFan;
static bool fanOn = false;

void Fan_Init(uint8_t pin, uint8_t activeLevel) {
    pinFan = pin;
    activeLevelFan = activeLevel;
    fanOn = false;
    digitalWrite(pin, !activeLevel);   // ghi mức tắt trước
    pinMode(pin, OUTPUT);
}

void Fan_On() {
    fanOn = true;
    digitalWrite(pinFan, activeLevelFan);
}

void Fan_Off() {
    fanOn = false;
    digitalWrite(pinFan, !activeLevelFan);
}

bool Fan_Is_On() {
    return fanOn;
}
