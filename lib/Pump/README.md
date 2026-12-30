# Module Pump

Module `Pump` bật và tắt máy bơm của dự án Smart Greenhouse Node thông qua một kênh relay, và nhớ trạng thái hiện tại để phần code khác hỏi lại.

## 1. Phần cứng

Bảng sau cho biết module dùng chân nào và mức tích cực nào:

| Thành phần | Giá trị | Nơi khai báo |
| --- | --- | --- |
| Chân điều khiển | GPIO 26 (`PIN_RELAY_PUMP`) | `include/pins.h` |
| Mức bật relay | `LOW` | Tham số của `Pump_Init` |
| Tải | Bơm DC 5 V qua relay | |

ESP32 chỉ xuất tín hiệu điều khiển, dòng cho tải đi qua tiếp điểm relay và nguồn ngoài. Chân GPIO không đủ khả năng cấp dòng trực tiếp cho động cơ.

> ⚠️ **Cần kiểm tra trên mạch thật.** Một số mạch relay 5 V không nhả hẳn khi nhận mức `HIGH` 3,3 V. Nên có diode dập xung ngược cho động cơ DC.

## 2. Kiến thức đã dùng

### 2.1. Digital output

**GPIO (chân vào ra đa dụng)** ở chế độ output chỉ có hai mức: `HIGH` và `LOW`. Relay chỉ cần đóng hoặc ngắt nên module dùng `digitalWrite`, không cần PWM.

### 2.2. Active level

**Active level (mức tích cực)** là mức logic làm relay đóng. Với relay kích mức thấp, `LOW` là bật và `HIGH` là tắt. Module nhận mức này qua tham số, mức tắt luôn là `!activeLevel`, nhờ vậy đổi loại relay không phải sửa thư viện.

### 2.3. Thứ tự khởi tạo

Trong `Pump_Init`, code ghi mức tắt **trước** rồi mới gọi `pinMode`:

```cpp
    digitalWrite(pin, !activeLevel);
    pinMode(pin, OUTPUT);
```

Nếu làm ngược lại với relay kích mức thấp, chân có thể xuất `LOW` trong chốc lát và làm relay đóng ngoài ý muốn. Cách này không kiểm soát được khoảng thời gian chip đang khởi động, khi code chưa chạy.

### 2.4. Đóng gói bằng biến static

Ba biến `pinPump`, `activeLevelPump` và `pumpOn` được khai báo `static` ở phạm vi tệp. Tệp khác không truy cập được, muốn đổi trạng thái phải gọi hàm của module.

## 3. API

Bảng sau liệt kê các hàm công khai trong `Pump.h`:

| Hàm | Việc làm |
| --- | --- |
| `Pump_Init(pin, activeLevel)` | Lưu cấu hình, đặt relay ở trạng thái tắt, đặt chân làm output |
| `Pump_On()` | Ghi mức tích cực, đánh dấu đang bật |
| `Pump_Off()` | Ghi mức ngược lại, đánh dấu đang tắt |
| `Pump_Is_On()` | Trả về trạng thái module đã lưu |

`Pump_Is_On()` trả về lệnh cuối cùng đã gửi, không đo xem động cơ có đang quay hay không. Phải gọi `Pump_Init` trước các hàm còn lại, vì module không tự kiểm tra việc này.

## 4. Cách dùng

Ví dụ đảo trạng thái mỗi 3 giây, cũng được lưu trong [example.txt](example.txt):

```cpp
#include <Arduino.h>
#include "pins.h"
#include "Pump.h"

void setup() {
    Serial.begin(115200);
    Pump_Init(PIN_RELAY_PUMP, LOW);
}

void loop() {
    if (Pump_Is_On()) {
        Pump_Off();
        Serial.println("Pump OFF");
    } else {
        Pump_On();
        Serial.println("Pump ON");
    }
    delay(3000);
}
```

Muốn chạy thử, chép đoạn trên vào `src/main.cpp` rồi chạy:

```bash
pio run -t upload
pio device monitor
```

## 5. Kiểm thử

Test viết bằng Unity, nằm ở [test_main.cpp](../../test/test_pump/test_main.cpp):

```bash
pio test -f test_pump
```

Bảng sau cho biết mỗi test kiểm tra điều gì:

| Test | Kiểm tra |
| --- | --- |
| `test_init_is_off` | Sau khi khởi tạo, trạng thái là tắt và chân ở mức `HIGH` |
| `test_on` | Sau `Pump_On`, trạng thái là bật và chân ở mức `LOW` |
| `test_off_after_on` | Bật rồi tắt thì quay về trạng thái tắt, mức `HIGH` |

`setUp` khởi tạo lại module trước mỗi test, `tearDown` tắt tải sau mỗi test. Test pass chỉ chứng minh trạng thái phần mềm và mức logic tại chân đúng, không chứng minh relay đóng hay động cơ quay.

## 6. Giới hạn hiện tại

- Module chưa giới hạn thời gian bơm. Đề cương dự kiến bơm tối đa 10 giây và khóa 60 giây, phần này thuộc logic điều khiển sẽ làm sau.
- Chưa dùng FreeRTOS. Khi nhiều task cùng gọi module thì cần thiết kế lại việc truy cập.

## 7. Câu hỏi tự ôn

1. Vì sao ghi mức tắt trước khi gọi `pinMode`?
2. Vì sao truyền `activeLevel` vào hàm thay vì viết cứng `LOW`?
3. `Pump_Is_On()` khác gì với việc đo trạng thái thật của động cơ?
4. Vì sao ESP32 không cấp điện trực tiếp cho động cơ?
