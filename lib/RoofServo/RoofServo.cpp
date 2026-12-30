#include "RoofServo.h"
#include <Arduino.h>

// Datasheet SG90: chu kỳ 20 ms (50 Hz), xung 1 - 2 ms ứng với -90 .. +90 độ
static constexpr uint32_t ROOF_FREQ_HZ      = 50;
static constexpr uint32_t ROOF_PERIOD_US    = 20000;
static constexpr uint16_t ROOF_MIN_PULSE_US = 1000;
static constexpr uint16_t ROOF_MAX_PULSE_US = 2000;

// 16 bit: mỗi bước ~0,3 us, nhỏ hơn dead band 10 us
static constexpr uint8_t  ROOF_RES_BITS   = 16;
static constexpr uint32_t ROOF_DUTY_STEPS = 65536; // 2^16

// Mái che: 0 độ = đóng (1000 us), 90 độ = mở (1500 us). Cần hiệu chỉnh thực tế
static constexpr uint16_t ROOF_CLOSED_US = 1000;
static constexpr uint16_t ROOF_OPEN_US   = 1500;
static constexpr uint8_t  ROOF_MAX_ANGLE = 90;

static uint8_t  roofChannel = 0;
static uint16_t roofPulseUs = 0;
static bool     roofReady   = false;

// D = Ton * 2^N / T
static uint32_t Roof_Pulse_To_Duty(uint16_t pulseUs) {
    uint32_t numerator = pulseUs * ROOF_DUTY_STEPS;
    return numerator / ROOF_PERIOD_US;
}

bool Roof_Init(uint8_t pin, uint8_t channel) {
    roofReady = false;
    if (ledcSetup(channel, ROOF_FREQ_HZ, ROOF_RES_BITS) == 0) {
        return false;
    }
    ledcAttachPin(pin, channel);
    roofChannel = channel;
    roofReady = true;
    Roof_Set_Angle(0);
    return true;
}

void Roof_Set_Pulse_Us(uint16_t pulseUs) {
    if (!roofReady) {
        return;
    }
    if (pulseUs < ROOF_MIN_PULSE_US) {
        pulseUs = ROOF_MIN_PULSE_US;
    }
    if (pulseUs > ROOF_MAX_PULSE_US) {
        pulseUs = ROOF_MAX_PULSE_US;
    }
    roofPulseUs = pulseUs;
    ledcWrite(roofChannel, Roof_Pulse_To_Duty(pulseUs));
}

// t = t_closed + θ * (t_open - t_closed) / θ_max
void Roof_Set_Angle(uint8_t degrees) {
    if (!roofReady) {
        return;
    }
    if (degrees > ROOF_MAX_ANGLE) {
        degrees = ROOF_MAX_ANGLE;
    }
    uint32_t spanUs = ROOF_OPEN_US - ROOF_CLOSED_US;
    uint32_t offsetUs = degrees * spanUs / ROOF_MAX_ANGLE;
    Roof_Set_Pulse_Us(ROOF_CLOSED_US + offsetUs);
}

uint16_t Roof_Get_Pulse_Us() {
    return roofPulseUs;
}

// θ = (t - t_closed) * θ_max / (t_open - t_closed)
uint8_t Roof_Get_Angle() {
    if (!roofReady) {
        return 0;
    }
    uint32_t spanUs = ROOF_OPEN_US - ROOF_CLOSED_US;
    uint32_t offsetUs = roofPulseUs - ROOF_CLOSED_US;
    return (offsetUs * ROOF_MAX_ANGLE + spanUs / 2) / spanUs; // làm tròn
}
