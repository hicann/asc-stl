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

### SIMT · Flag floating-point residual outliers

Residuals are stored in quarter units. Convert to floating point and flag magnitudes exceeding 1.5. One thread per entry maps `[-7,-6,6,9]` to `[1,0,0,1]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void flag_outlier_residuals(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const float residual = static_cast<float>(input[i]) * 0.25f;
    output[i] = asc::std::fabs(residual) > 1.5f;
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
