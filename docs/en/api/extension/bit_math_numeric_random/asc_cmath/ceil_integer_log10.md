# asc::ceil_integer_log10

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

Returns the ceiling of the decimal logarithm for positive integers. For x greater than one, computes the floor for x−1 and adds one. Otherwise returns zero.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T> constexpr unsigned ceil_integer_log10(T x) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `T` | `T` is `signed char`, `short`, `int`, `long`, `long long` or the corresponding unsigned type. |
| `x` | Positive integer input. For example, 100 gives 2. |

## Return Value

Returns the base-10 logarithm rounded up as `unsigned`.

## Constraints

Available on Host and in 950 scalar device code. T must be a supported standard integer other than bool.

Supply `x > 0`. An invalid constant expression is rejected at compile time. Define `asc_stl_lib_enable_assertions` for runtime checks.

## Example

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::ceil_integer_log10(100) == 2 && asc::ceil_integer_log10(101) == 3;
}
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
