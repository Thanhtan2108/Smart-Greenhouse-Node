#include <Arduino.h>
#include <unity.h>
#include "RoofServo.h"

static constexpr uint8_t TEST_PIN = 18;
static constexpr uint8_t TEST_CHANNEL = 0;

static uint32_t Read_Duty() {
    delay(50); // chờ qua ít nhất 1 chu kỳ 20 ms
    return ledcRead(TEST_CHANNEL);
}

void setUp() {
    TEST_ASSERT_TRUE(Roof_Init(TEST_PIN, TEST_CHANNEL));
}

void tearDown() {}

void test_init_closed() {
    TEST_ASSERT_EQUAL_UINT16(1000, Roof_Get_Pulse_Us());
    TEST_ASSERT_UINT32_WITHIN(2, 3276, Read_Duty());
}

void test_open_90() {
    Roof_Set_Angle(90);
    TEST_ASSERT_EQUAL_UINT16(1500, Roof_Get_Pulse_Us());
    TEST_ASSERT_UINT32_WITHIN(2, 4915, Read_Duty());
}

void test_angle_clamped() {
    Roof_Set_Angle(200);
    TEST_ASSERT_EQUAL_UINT8(90, Roof_Get_Angle());
    TEST_ASSERT_EQUAL_UINT16(1500, Roof_Get_Pulse_Us());
}

void test_pulse_clamped() {
    Roof_Set_Pulse_Us(300);
    TEST_ASSERT_EQUAL_UINT16(1000, Roof_Get_Pulse_Us());
    Roof_Set_Pulse_Us(3000);
    TEST_ASSERT_EQUAL_UINT16(2000, Roof_Get_Pulse_Us());
    TEST_ASSERT_UINT32_WITHIN(2, 6553, Read_Duty());
}

void setup() {
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_init_closed);
    RUN_TEST(test_open_90);
    RUN_TEST(test_angle_clamped);
    RUN_TEST(test_pulse_clamped);
    UNITY_END();
}

void loop() {}
