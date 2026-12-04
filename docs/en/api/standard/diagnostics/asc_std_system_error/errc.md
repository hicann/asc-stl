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

Run on one AI Core with room for six ints in global memory at out. The first four outputs read the zero value and the three named error conditions. The final two check equality with the success value and distinguish an invalid input from a range error. Expected output: `[0, 22, 34, 75, 1, 1]`.

```cpp
#include <asc/std/system_error>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_system_error_errc(__gm__ int* out)
{
    using E = s::errc;
    constexpr E conditions[] = {E{}, E::invalid_argument, E::result_out_of_range, E::value_too_large};
    for (int i = 0; i < 4; ++i) {
        out[i] = static_cast<int>(conditions[i]);
    }
    out[4] = conditions[0] == E{};
    out[5] = conditions[1] != conditions[2];
}
```

## Related APIs

[Error-condition trait](is_error_condition_enum.md), [errc in character conversions](../../text_processing/asc_std_charconv/errc.md), [header interface list](asc_std_system_error.md)
