#include <Arduino.h>
#include <unity.h>
#include "pins.h"
#include "Fan.h"

void setUp() {
    Fan_Init(PIN_RELAY_FAN, LOW);
}

void tearDown() {
    Fan_Off();
}

void test_init_is_off() {
    TEST_ASSERT_FALSE(Fan_Is_On());
    TEST_ASSERT_EQUAL(HIGH, digitalRead(PIN_RELAY_FAN));
}

void test_on() {
    Fan_On();
    TEST_ASSERT_TRUE(Fan_Is_On());
    TEST_ASSERT_EQUAL(LOW, digitalRead(PIN_RELAY_FAN));
}

void test_off_after_on() {
    Fan_On();
    Fan_Off();
    TEST_ASSERT_FALSE(Fan_Is_On());
    TEST_ASSERT_EQUAL(HIGH, digitalRead(PIN_RELAY_FAN));
}

void setup() {
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_init_is_off);
    RUN_TEST(test_on);
    RUN_TEST(test_off_after_on);
    UNITY_END();
}

void loop() {}
