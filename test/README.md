# Hướng dẫn viết và chạy test với PlatformIO và Unity

Thư mục `test/` chứa **unit test (kiểm thử đơn vị)** cho mọi module của dự án, chạy bằng PlatformIO Test Runner và framework Unity. Mỗi unit test kiểm tra một phần code nhỏ, như một hàm hoặc một module, để phát hiện lỗi sớm.

## 1. Cấu trúc thư mục test

Sơ đồ dưới đây minh họa cách đặt các bộ test:

```text
test/
├── README.md
├── test_pump/            # test trên ESP32
│   └── test_main.cpp
├── test_fan/             # test trên ESP32
│   └── test_main.cpp
└── test_native_logic/    # test logic thuần trên máy tính
    └── test_main.cpp
```

Các quy tắc đặt thư mục và code:

- Thư mục test phải bắt đầu bằng `test_`
- Mỗi thư mục là một chương trình test độc lập, dùng `setup()` và `loop()` trên ESP32 hoặc `main()` trên máy tính
- Dự án đặt tên `test_` kèm tên module cho test trên board, `test_native_` kèm tên module cho test trên máy tính
- Code cần test đặt trong `lib/`, vì mặc định `src/` không được build khi test
- Thư viện trong `lib/` không phụ thuộc vào header của `include/`, chân được truyền vào qua tham số

## 2. Hai loại môi trường test

Bảng so sánh test trên board (embedded) và test trên máy tính (native):

| Tiêu chí | Embedded | Native |
| --- | --- | --- |
| Nơi chạy | ESP32 | Máy tính |
| Cần board | Có | Không |
| Test được | Chân vào ra (GPIO), ngoại vi, driver | Luật điều khiển, tính toán, xử lý dữ liệu |
| Tốc độ | Chậm vì phải nạp firmware | Nhanh |
| Yêu cầu | Cáp USB | Trình biên dịch GCC |

Trên Windows, GCC được cài qua bộ công cụ MinGW-w64.

## 3. Lệnh thường dùng

Chạy các lệnh sau trong terminal PlatformIO Core CLI (giao diện dòng lệnh):

```bash
# Chạy tất cả bộ test
pio test

# Chỉ chạy bộ test của một module
pio test -f test_pump

# Chỉ chạy một môi trường
pio test -e esp32doit-devkit-v1

# In chi tiết khi có lỗi
pio test -v

# Chỉ biên dịch, không cần board
pio test --without-uploading --without-testing
```

> ⚠️ **Lưu ý.** Chạy test trên board sẽ ghi đè firmware. Test xong phải nạp lại chương trình chính.

## 4. Mẫu test cho module mới

Tạo tệp `test_main.cpp` trong thư mục test của module, rồi bắt đầu từ mẫu sau:

```cpp
#include <Arduino.h>
#include <unity.h>

void setUp() {
    // Đưa module về trạng thái ban đầu, chạy trước mỗi test
}

void tearDown() {
    // Đưa phần cứng về trạng thái an toàn, chạy sau mỗi test
}

void test_init_sets_safe_state() {
    TEST_IGNORE_MESSAGE("Chua viet test");
}

void setup() {
    delay(2000);    // Chờ cổng Serial sẵn sàng
    UNITY_BEGIN();
    RUN_TEST(test_init_sets_safe_state);
    UNITY_END();
}

void loop() {}
```

Khi viết test thật, thêm `#include` cho header của module và `pins.h`.

## 5. Quy trình viết test

1. Ghi ra yêu cầu, tức module phải làm gì.
2. Liệt kê trường hợp bình thường, giá trị biên và đầu vào sai.
3. Cho mỗi test kiểm tra một hành vi và đặt tên theo hành vi đó, ví dụ `test_angle_above_90_is_clamped`.
4. Viết theo ba bước Arrange (chuẩn bị), Act (gọi hàm) và Assert (kiểm tra).
5. Cố ý làm sai code để chắc chắn test báo `FAILED`, rồi sửa lại.
6. Commit với thông điệp dạng `test: add pump unit tests`.

> 📌 **Ý chốt.** Giá trị mong đợi lấy từ yêu cầu, không chép theo cách code đang chạy.

## 6. Assert thường dùng

Bảng các lệnh kiểm tra hay gặp của Unity:

| Assert | Dùng cho |
| --- | --- |
| `TEST_ASSERT_TRUE(c)`, `TEST_ASSERT_FALSE(c)` | Điều kiện đúng hoặc sai |
| `TEST_ASSERT_EQUAL(expected, actual)` | Số nguyên |
| `TEST_ASSERT_EQUAL_UINT8(expected, actual)` | Số 8 bit không dấu |
| `TEST_ASSERT_INT_WITHIN(delta, expected, actual)` | Số nguyên có sai số |
| `TEST_ASSERT_FLOAT_WITHIN(delta, expected, actual)` | Số thực như nhiệt độ, cường độ sáng |
| `TEST_ASSERT_EQUAL_STRING(expected, actual)` | Chuỗi |
| `TEST_ASSERT_NOT_NULL(p)` | Con trỏ khác rỗng |
| `TEST_FAIL_MESSAGE(msg)` | Đánh dấu test sai |
| `TEST_IGNORE_MESSAGE(msg)` | Bỏ qua test chưa viết |

Thêm `_MESSAGE` vào cuối tên assert để kèm lời giải thích, ví dụ `TEST_ASSERT_TRUE_MESSAGE(c, "Bom phai bat")`.

Một test được báo `PASSED` khi không assert nào sai. Assert đầu tiên sai sẽ dừng test đó. Test không có assert nào cũng được báo `PASSED`, nên không để thân test trống.

## 7. Gợi ý trường hợp test

Bảng gợi ý những điểm nên kiểm tra theo từng loại module:

| Module | Nên kiểm tra |
| --- | --- |
| Bơm, quạt | Trạng thái tắt sau khi khởi tạo, bật, tắt, mức chân đúng với `activeLevel` |
| Servo | Góc 0, góc 90, góc lớn hơn 90 |
| Nút nhấn | Dội phím chỉ tính một lần, nhấn ngắn và nhấn giữ |
| Cảm biến | Quy đổi giá trị ADC (bộ chuyển đổi tương tự sang số) ra phần trăm, giá trị ngoài dải |
| Luật tự động | Dưới ngưỡng, trên ngưỡng, đúng bằng ngưỡng, vùng trễ |

## 8. Cấu hình test native

Phần này dùng khi bắt đầu test logic trên máy tính. Thêm các dòng sau vào `platformio.ini`, giữ nguyên cấu hình đang có của môi trường ESP32:

```text
[platformio]
default_envs = esp32doit-devkit-v1

[env:esp32doit-devkit-v1]
; giữ các dòng hiện có, thêm dòng dưới
test_ignore = test_native_*

[env:native]
platform = native
test_filter = test_native_*
```

Module test trên máy tính không được dùng `Arduino.h`, nên cần tách phần tính toán khỏi phần đọc và ghi phần cứng. Tệp test native dùng hàm `main()`:

```cpp
#include <unity.h>

void setUp() {}
void tearDown() {}

void test_example() {
    TEST_ASSERT_EQUAL(4, 2 + 2);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_example);
    return UNITY_END();
}
```

## 9. Lỗi thường gặp

Bảng các hiện tượng hay gặp và chỗ cần kiểm tra:

| Hiện tượng | Kiểm tra |
| --- | --- |
| Không tìm thấy test | Tên thư mục đã bắt đầu bằng `test_` chưa |
| `multiple definition of setup` | Có tệp `.cpp` chứa `setup()` nằm trong `lib/` nhưng ngoài `examples/`, hoặc đang bật `test_build_src` |
| Không nhận kết quả từ board | Cổng COM có đang bị Serial Monitor chiếm không, thử nhấn nút `EN` |
| Nạp kẹt ở `Connecting...` | Giữ nút `BOOT` |
| Test native báo không có `gcc` | Đã cài MinGW-w64 và thêm vào biến `PATH` chưa |

## 10. Tài liệu chính thống

- [PlatformIO: tổng quan unit testing](https://docs.platformio.org/en/latest/advanced/unit-testing/index.html)
- [PlatformIO: Test Runner](https://docs.platformio.org/en/latest/advanced/unit-testing/runner.html)
- [PlatformIO: phân cấp thư mục test](https://docs.platformio.org/en/latest/advanced/unit-testing/structure/hierarchy.html)
- [PlatformIO: code dùng chung](https://docs.platformio.org/en/latest/advanced/unit-testing/structure/shared-code.html)
- [PlatformIO: cách tổ chức test nên dùng](https://docs.platformio.org/en/latest/advanced/unit-testing/structure/best-practices.html)
- [Unity: mã nguồn của ThrowTheSwitch](https://github.com/ThrowTheSwitch/Unity)
- [Unity: tra cứu các assert](https://github.com/ThrowTheSwitch/Unity/blob/master/docs/UnityAssertionsReference.md)
