# asc::std::float_round_style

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

Header: `<asc/std/limits>`.

`asc::std::float_round_style` lists the rounding categories used by floating-point operations.

Standard semantics reference: [cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits).

## Declaration

```cpp
namespace asc::std {
enum float_round_style {
    round_indeterminate = -1, round_toward_zero = 0, round_to_nearest = 1,
    round_toward_infinity = 2, round_toward_neg_infinity = 3
};
}
```

## Constraints

- This is an unscoped enum with the complete set of enumerator definitions; the enumeration constants are in the asc::std namespace.
- numeric_limits reports the representation or rounding characteristics of the queried type; the enumeration values themselves do not change the hardware floating-point state.

## Example

### SIMT programming · check a single rounding step

A precision checker receives `count` precomputed nonnegative absolute errors in units of the destination format's ULP, the spacing between adjacent representable values. The check applies to a single rounding to nearest in the normal range. Use `float_round_style` to check the target type's declared rounding style at compile time and `round_error()` for the threshold. Each thread writes one failure flag.

```cpp
#include <asc/std/cstddef>
#include <asc/std/limits>

__global__ void check_rounding_error(const float* error_ulp, unsigned* failed, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::float_round_style style = asc::std::numeric_limits<float>::round_style;
    static_assert(style == asc::std::round_to_nearest, "this bound assumes rounding to nearest");
    failed[i] = error_ulp[i] > asc::std::numeric_limits<float>::round_error();
}
```

Use separate contiguous input and output arrays and a one-dimensional grid covering all elements. With `[0, 0.25, 0.5, 0.75]` and a threshold of `0.5` ULP, the flags are `[0, 0, 0, 1]`. The operation under test must itself use rounding to nearest.

## Related APIs

- [API list for this header](asc_std_limits.md)
