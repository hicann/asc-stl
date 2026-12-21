# asc::mul_hi (signed overload)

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

Returns the upper half of the full signed product. Corrects the unsigned high product for the signs of the two inputs.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T> constexpr T mul_hi(T a, T b) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `T` | Signed standard integer type. |
| `a`, `b` | Signed factors of the same type. |

## Return Value

Returns the signed high half of the full product as `T`. For example, `mul_hi(-1, 1)` gives `-1`.

## Constraints

Available on Host and in 950 scalar device code. T must be a supported signed integer.

## Example

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::mul_hi(-2, 3) == -1 && asc::mul_hi(-2, -3) == 0;
}
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
- [asc::mul_hi](mul_hi.md)
