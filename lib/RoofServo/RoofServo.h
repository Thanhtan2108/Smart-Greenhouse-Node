#ifndef ROOF_SERVO_H
#define ROOF_SERVO_H

#include <stdint.h>

bool Roof_Init(uint8_t pin, uint8_t channel);
void Roof_Set_Pulse_Us(uint16_t pulseUs);
void Roof_Set_Angle(uint8_t degrees);
uint16_t Roof_Get_Pulse_Us();
uint8_t Roof_Get_Angle();

#endif
