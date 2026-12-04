# asc::std::llabs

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

Include  `<asc/std/cstdlib>`. `asc::std::llabs` takes a `long long` integer and returns its absolute value as `long long`.

## Function Prototype

```cpp
namespace asc::std {
constexpr long long llabs(long long value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The signed integer value whose absolute value is to be taken, of type long long; the result has no valid representation when it is the minimum negative value. |

## Return Value

| Return type | Description |
| --- | --- |
| `long long` | Returns the absolute value of a signed integer of the corresponding width. |

## Constraints

Exclude the most negative `long long` value. Its absolute value exceeds the maximum of `long long`.

## Example

`out` points to global memory with room for 5 `int` values. llabs takes and returns long long. A negative value changes sign, while zero and positive values are preserved. The magnitude must fit in long long. The final checks use the float and double abs overloads available from the same header. The double comparison is evaluated at compile time. Expected output: `[7, 0, 7, 1, 1]`.

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

constexpr bool double_case = s::abs(-2.5) == 2.5;

extern "C" __global__ __vector__ void example_cstdlib_llabs(__gm__ int* out)
{
    out[0] = static_cast<int>(s::llabs(-7LL));
    out[1] = static_cast<int>(s::llabs(0LL));
    out[2] = static_cast<int>(s::llabs(7LL));
    out[3] = s::abs(-2.5f) == 2.5f;
    out[4] = double_case;
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
