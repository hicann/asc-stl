# asc::std::fabs, asc::std::fabsf, asc::std::fabsl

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

Include `<asc/std/cstdlib>` to compute floating-point absolute values with `fabs` and `fabsf`.

## Function Prototype

```cpp
namespace asc::std {
template<class T, enable_if_t<__is_extended_arithmetic_v<T>, int> = 0>
[[nodiscard]] constexpr auto fabs(T x) noexcept;
[[nodiscard]] constexpr float fabsf(float x) noexcept;
#if CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE()
[[nodiscard]] constexpr long double fabsl(long double x) noexcept;
#endif
}
```

## Parameters

`x` is the value whose absolute value is required. `fabsf` takes a `float`. `fabs` deduces its argument type and also accepts the supported extended floating-point types. Host builds with `long double` enabled additionally provide `fabsl(long double)`.

## Return Value

The floating-point result has the input type. For an integral argument on the host, fabs returns double.

## Constraints

Device compilation rejects an integral argument to `fabs` because this form widens the result to `double`. For `int`, `long` or `long long`, use `abs` to obtain an integer result of the same type.

## Example

`out` points to global memory with room for 3 `int` values. Instantiate the template with float and double, and call the separate fabsf entry with float. The double check is evaluated at compile time. Expected output: `[1, 1, 1]`.

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

constexpr bool double_fabs_ok = s::fabs(-2.5) == 2.5;

extern "C" __global__ __vector__ void example_cstdlib_fabs(__gm__ int* out)
{
    out[0] = s::fabs(-1.25f) == 1.25f;
    out[1] = s::fabsf(-3.5f) == 3.5f;
    out[2] = double_fabs_ok;
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
