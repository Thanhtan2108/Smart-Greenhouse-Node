#include <Arduino.h>
#include <unity.h>
#include "pins.h"
#include "Pump.h"

void setUp() {                 // chạy trước mỗi test
  Pump_Init(PIN_RELAY_PUMP, LOW);
}

void tearDown() {              // chạy sau mỗi test
  Pump_Off();
}

void test_init_is_off() {
  TEST_ASSERT_FALSE(Pump_Is_On());
  TEST_ASSERT_EQUAL(HIGH, digitalRead(PIN_RELAY_PUMP));
}

void test_on() {
  Pump_On();
  TEST_ASSERT_TRUE(Pump_Is_On());
  TEST_ASSERT_EQUAL(LOW, digitalRead(PIN_RELAY_PUMP));
}

void test_off_after_on() {
  Pump_On();
  Pump_Off();
  TEST_ASSERT_FALSE(Pump_Is_On());
  TEST_ASSERT_EQUAL(HIGH, digitalRead(PIN_RELAY_PUMP));
}

void setup() {
  delay(2000);                 // chờ Serial sẵn sàng
  UNITY_BEGIN();
  RUN_TEST(test_init_is_off);
  RUN_TEST(test_on);
  RUN_TEST(test_off_after_on);
  UNITY_END();
}

void loop() {}
