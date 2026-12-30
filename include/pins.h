// Chuẩn C/C++: include guard (nên dùng)
#ifndef PINS_H
#define PINS_H

#include <stdint.h>

// nên dùng `constexpr` thay cho `#define` để chỉ kiểu dữ liệu rõ ràng
constexpr uint8_t PIN_RELAY_PUMP = 26;
constexpr uint8_t PIN_RELAY_FAN = 27;
constexpr uint8_t PIN_SERVO = 18;

#endif
