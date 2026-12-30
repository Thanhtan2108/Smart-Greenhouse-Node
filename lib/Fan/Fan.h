#ifndef FAN_H
#define FAN_H

#include <stdint.h>

void Fan_Init(uint8_t pin, uint8_t activeLevel);
void Fan_On();
void Fan_Off();
bool Fan_Is_On();

#endif
