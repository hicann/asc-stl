# `asc::rounding_mode`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. Host code also works without CANN. C++17 / C++20.

## Description

Select how to round when narrowing floating-point values. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
enum class rounding_mode {
    nearest_even = 0, toward_zero = 1, toward_positive = 2, toward_negative = 3
};
```

## Parameters

| Name | Meaning |
| --- | --- |
| `nearest_even` | Round to nearest, choosing an even low bit on ties. This is the default. |
| `toward_zero` | Round toward zero by dropping excess precision. |
| `toward_positive` | Round toward positive infinity, including for negative inputs. |
| `toward_negative` | Round toward negative infinity, including for positive inputs. |

## Result

This is the second template argument of `numeric_convert` and the third argument of the support query. `0x1.002p0f` is halfway between two FP16 values. Nearest-even, toward-zero and downward rounding give `0x3c00`. Upward rounding gives `0x3c01`.

## Constraints

The experimental header accepts four directions for FP16 and BF16 destinations. E8M0 accepts nearest even, toward zero and toward positive infinity. Other conversions use nearest even.

## Example

Write lower and upper FP16 bounds for each finite sample. Each output holds `count` entries.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void round_bounds(const float* src, asc::std::uint16_t* lower,
    asc::std::uint16_t* upper, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using r = asc::rounding_mode;
    lower[i] = asc::to_bits(asc::numeric_convert<asc::float16, r::toward_negative>(src[i]));
    upper[i] = asc::to_bits(asc::numeric_convert<asc::float16, r::toward_positive>(src[i]));
}
```

## See also

[`saturation_mode`](saturation_mode.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
