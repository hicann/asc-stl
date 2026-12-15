# `asc::rounded_cast`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Convert a scalar using the specified rounding policy.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class To, rounding_mode R = rounding_mode::nearest_even, class From>
To rounded_cast(From value) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `value` | Value at this position or scalar to broadcast or convert. |

## Return value

Return a scalar of type To. For floating-to-integer conversion, the rounded result must be representable in To.

## Constraints

`rounded_cast<To>(value)` defaults to nearest-even, so 2.5 and 3.5 convert to integers 2 and 4. The rounding selection applies only to floating-to-integer conversions. Directed rounding and nearest-even use single-precision CANN SIMT math. Use a `float` input to retain source precision. Supply a finite input whose rounded or truncated value fits the destination integer. NaN, infinity and out-of-range values have no saturation or error result. Register and UB `vector_cast` default to `nearest_even` and saturation `none`.

## Example

Round each nonnegative coordinate upward to obtain the right sample index for interpolation. The caller has bounded the coordinates to the sampled interval and the rounded results fit in int. Coordinates [0,1.25,2.75] produce [0,2,3].

```cpp
#include <asc/numeric>

__global__ void right_sample(const float* position, int* index, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) index[i] = asc::rounded_cast<int, asc::rounding_mode::toward_positive>(position[i]);
}
```

[Full operator context](../../../../../../guide/experimental/numeric.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/cast.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
