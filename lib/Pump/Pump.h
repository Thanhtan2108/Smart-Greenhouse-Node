#ifndef PUMP_H
#define PUMP_H

#include <stdint.h>

void Pump_Init(uint8_t pin, uint8_t activeLevel);
void Pump_On();
void Pump_Off();
bool Pump_Is_On();

#endif
