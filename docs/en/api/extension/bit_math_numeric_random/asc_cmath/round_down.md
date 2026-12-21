# asc::round_down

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

Returns the largest multiple no greater than value by subtracting its remainder. Requires a nonnegative value and a positive multiple.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T> constexpr T round_down(T value, T multiple) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `T` | `T` is `signed char`, `short`, `int`, `long`, `long long` or the corresponding unsigned type. |
| `value` | Nonnegative value to align. |
| `multiple` | Positive alignment unit of the same type as `value`. |

## Return Value

Returns `value - value % multiple` as `T`.

## Constraints

Available on Host and in 950 scalar device code. T must be a supported standard integer other than bool.

## Example

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::round_down(17, 6) == 12;
}
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
