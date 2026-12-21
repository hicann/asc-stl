# asc::unsigned_abs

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

Returns the magnitude of x in the matching unsigned type, including for the minimum signed input.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T> constexpr asc::std::make_unsigned_t<T> unsigned_abs(T x) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `T` | `T` is `signed char`, `short`, `int`, `long`, `long long` or the corresponding unsigned type. |
| `x` | Input integer, including the minimum value of its type. |

## Return Value

Returns the magnitude of `x` as `asc::std::make_unsigned_t<T>`.

## Constraints

Available on Host and in 950 scalar device code. T must be a supported standard integer other than bool.

## Example

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::unsigned_abs(-12) == 12u;
}
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
