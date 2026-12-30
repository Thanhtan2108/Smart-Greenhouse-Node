# Module RoofServo

Module `RoofServo` điều khiển servo SG90 đóng và mở mái che của dự án Smart Greenhouse Node. Module được tự viết từ datasheet, dùng **LEDC (khối phần cứng tạo PWM của ESP32)** qua Arduino core 2.0.17, không dùng thư viện servo.

## 1. Phần cứng

Bảng sau cho biết cách đấu ba dây của servo:

| Dây | Màu | Nối đến |
| --- | --- | --- |
| Tín hiệu PWM | Cam | GPIO 18 (`PIN_SERVO` trong `include/pins.h`) |
| Vcc | Đỏ | Nguồn ngoài 5 V |
| GND | Nâu | GND của nguồn, nối chung với GND của ESP32 |

Bảng sau là các số liệu trong datasheet SG90 đã dùng:

| Thông số | Giá trị | Ảnh hưởng đến thiết kế |
| --- | --- | --- |
| Chu kỳ PWM | 20 ms (50 Hz) | Tần số của kênh LEDC |
| Độ rộng xung | 1–2 ms, ứng với -90° đến +90° | Giới hạn xung trong code |
| Dead band | 10 µs | Chọn độ phân giải |
| Tốc độ | 0,1 s cho 60° | Servo cần thời gian để đến vị trí |
| Stall torque | 1,8 kgf·cm | Mái che phải nhẹ |
| Điện áp | 4,8 V (khoảng 5 V) | Cấp nguồn riêng |

> ⚠️ **Datasheet không ghi hết.** Dòng tiêu thụ, ngưỡng mức `HIGH` của tín hiệu và giới hạn xung cơ khí không có trong tài liệu, cần kiểm tra trên mạch thật.

## 2. Kiến thức và công thức

### 2.1. PWM điều khiển servo

**PWM (điều chế độ rộng xung)** ở đây lặp lại mỗi 20 ms. **Pulse width (độ rộng xung)** là thời gian ở mức `HIGH`, quyết định góc của servo. Xung 1–2 ms tương ứng **duty cycle (tỉ lệ thời gian mức cao)** 5–10%. Servo có vòng điều khiển kín bên trong, ESP32 chỉ gửi vị trí mong muốn và không đọc được góc thật.

### 2.2. Độ phân giải

Với N bit, một chu kỳ được chia thành `2^N` bước:

```text
một bước = 20.000 µs / 2^N
N = 10  ->  19,5 µs   (lớn hơn dead band 10 µs)
N = 16  ->   0,3 µs   (nhỏ hơn dead band)
```

Module dùng 16 bit để sai số làm tròn không đáng kể. Độ chính xác thật của servo vẫn bị giới hạn bởi dead band.

### 2.3. Đổi xung sang duty

Tỉ lệ số bước mức cao bằng tỉ lệ thời gian mức cao:

```text
D / 2^N = t / T
D = t × 2^N / T

t = 1.000 µs:  D = 1.000 × 65.536 / 20.000 = 3.276,8  ->  3.276
```

Trong đó `t` là độ rộng xung, `T` là chu kỳ, `D` là giá trị ghi vào `ledcWrite`. Code nhân trước rồi chia sau, vì phép chia số nguyên `1000 / 20000` cho kết quả `0`. Tử số lớn nhất là 131.072.000, vẫn nằm trong `uint32_t`.

### 2.4. Đổi góc sang xung

Hai điểm được chọn là đóng (0°, 1.000 µs) và mở (90°, 1.500 µs). Giả sử quan hệ tuyến tính:

```text
t(θ) = t_closed + θ × (t_open - t_closed) / θ_max

θ = 45°:  t = 1.000 + 45 × 500 / 90 = 1.250 µs
```

Công thức ngược, dùng trong `Roof_Get_Angle`:

```text
θ = (t - t_closed) × θ_max / (t_open - t_closed)
```

Code cộng thêm nửa mẫu số trước khi chia để làm tròn. Ví dụ góc 30° cho xung 1.166 µs, tính ngược được 29,88, làm tròn thành 30. Một độ tương ứng khoảng 5,6 µs, nên dead band 10 µs tương đương khoảng 1,8°.

## 3. API

Bảng sau liệt kê các hàm công khai trong `RoofServo.h`:

| Hàm | Việc làm |
| --- | --- |
| `Roof_Init(pin, channel)` | Cấu hình LEDC, đưa mái về vị trí đóng, trả `false` nếu lỗi |
| `Roof_Set_Angle(degrees)` | Đặt góc, giá trị trên 90 bị giới hạn về 90 |
| `Roof_Set_Pulse_Us(pulseUs)` | Đặt trực tiếp độ rộng xung, giới hạn 1.000–2.000 µs |
| `Roof_Get_Pulse_Us()` | Trả độ rộng xung đã đặt |
| `Roof_Get_Angle()` | Tính góc từ độ rộng xung đã đặt |

Hàm `Roof_Set_Pulse_Us` dùng khi hiệu chỉnh. Xung trên 1.500 µs cho góc lớn hơn 90°, tối đa 180°.

## 4. Cách hoạt động

Sơ đồ sau cho thấy đường đi từ lệnh đến chuyển động:

```text
Roof_Set_Angle(θ)
    │ giới hạn góc, đổi góc sang xung
    ▼
Roof_Set_Pulse_Us(t)
    │ giới hạn xung, đổi xung sang duty
    ▼
ledcWrite(channel, D)
    │ phần cứng LEDC tự phát xung 50 Hz
    ▼
Servo SG90
```

## 5. Cách dùng

Ví dụ quay lần lượt ba góc, đặt trong `src/main.cpp`:

```cpp
#include <Arduino.h>
#include "pins.h"
#include "RoofServo.h"

void setup() {
    Serial.begin(115200);
    if (!Roof_Init(PIN_SERVO, 0)) {
        Serial.println("Roof init failed");
    }
}

void loop() {
    const uint8_t angles[] = {0, 45, 90};
    for (uint8_t i = 0; i < 3; i++) {
        Roof_Set_Angle(angles[i]);
        Serial.printf("angle=%u pulse=%u us\n", Roof_Get_Angle(), Roof_Get_Pulse_Us());
        delay(1000);
    }
}
```

## 6. Kiểm thử

Test viết bằng Unity, nằm ở [test_main.cpp](../../test/test_roof/test_main.cpp):

```bash
pio test -f test_roof
```

Bảng sau cho biết mỗi test kiểm tra điều gì:

| Test | Kiểm tra |
| --- | --- |
| `test_init_closed` | Sau khi khởi tạo, xung 1.000 µs và duty khoảng 3.276 |
| `test_open_90` | Góc 90° cho xung 1.500 µs và duty khoảng 4.915 |
| `test_angle_clamped` | Góc 200 bị giới hạn về 90 |
| `test_pulse_clamped` | Xung ngoài dải bị giới hạn về 1.000 hoặc 2.000 µs |

Test đọc lại duty bằng `ledcRead` sau khi chờ hơn một chu kỳ. Test pass không chứng minh servo quay đúng góc.

## 7. Hiệu chỉnh và giới hạn

- `ROOF_CLOSED_US` và `ROOF_OPEN_US` là giá trị khởi điểm suy từ datasheet, cần đo góc thật rồi chỉnh. Đổi hai số này thì sửa cả giá trị mong đợi trong test.
- Lần chạy đầu nên để trục tự do. Nếu servo rè hoặc nóng thì ngắt nguồn và thu hẹp dải xung.
- Module không biết servo đã đến vị trí hay bị kẹt.
- Code dùng API `ledcSetup` và `ledcAttachPin` của Arduino core 2.x, core 3.x đã đổi API.

## 8. Câu hỏi tự ôn

1. Pulse width và duty cycle khác nhau thế nào?
2. Vì sao chọn 16 bit mà không phải 10 bit?
3. Vì sao phải nhân trước khi chia?
4. Vì sao test pass mà servo vẫn có thể quay sai góc?
5. Vì sao servo cần nguồn riêng nhưng vẫn phải chung GND?
