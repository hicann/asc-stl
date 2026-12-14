# asc::std::errc


## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

The header `<asc/std/system_error>` exposes a scoped enumeration with the three named conditions below. Conversion results from `<asc/std/charconv>` use the same type.

| Enumerator | int value | Meaning |
| --- | ---: | --- |
| `invalid_argument` | 22 | The input cannot be interpreted in the requested form. |
| `result_out_of_range` | 34 | The result falls outside the range of the destination type. |
| `value_too_large` | 75 | The value is too large, for example when the output buffer cannot hold its text representation. |

## Declaration

```cpp
namespace asc::std {
enum class errc {
    invalid_argument = 22,
    result_out_of_range = 34,
    value_too_large = 75
};
}
```

## Constraints

In C++17 and C++20, values of the enumeration can be compared directly. Use an explicit conversion to store a value in an int status slot. Value-initializing `errc{}` gives zero, the success value used by character conversions.

## Example

### SIMT programming · parse fixed-width pixel fields

Each thread parses a three-byte ASCII field into an eight-bit pixel. The input occupies `3 × count` bytes, without terminators. `from_chars` returns an `errc`. The kernel also checks that the full field was consumed. Allocate `count` pixels and status entries and use a one-dimensional grid covering all fields.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>
#include <asc/std/system_error>

__global__ void parse_pixels(const char* fields, unsigned char* pixels, int* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = fields + 3 * i;
    const char* last = first + 3;
    unsigned char pixel = 0;
    const auto parsed = asc::std::from_chars(first, last, pixel);
    auto ec = parsed.ec;
    if (ec == asc::std::errc{} && parsed.ptr != last) {
        ec = asc::std::errc::invalid_argument;
    }
    pixels[i] = ec == asc::std::errc{} ? pixel : 0;
    status[i] = static_cast<int>(ec);
}
```

Fields `"012"`, `"12x"` and `"256"` produce pixels `[12, 0, 0]` and statuses `[0, 22, 34]`. Only two digits were consumed in the second field. The third exceeds 255.

## Related APIs

[Error-condition trait](is_error_condition_enum.md), [errc in character conversions](../../text_processing/asc_std_charconv/errc.md), [header interface list](asc_std_system_error.md)
