# `asc::indexed_value::value`

## Product support

C++17 / C++20.

## Description

Hold the selected extremum.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
T value;
```

## Constraints

An out-of-range `part` for a wide product or width-changing cast returns an all-zero register. Wide multiplication preserves signedness, so signed −3 × 7 yields the 64-bit value −21. For packed pairs of 4-bit elements, the ratio uses the logical 4-bit width. See the individual CANN conversion for its packed layout.

`rounded_cast<To>(value)` defaults to nearest-even, so 2.5 and 3.5 convert to integers 2 and 4. The rounding selection applies only to floating-to-integer conversions. Directed rounding and nearest-even use single-precision CANN SIMT math. Use a `float` input to retain source precision. Supply a finite input whose rounded or truncated value fits the destination integer. NaN, infinity and out-of-range values have no saturation or error result. Register and UB `vector_cast` default to `nearest_even` and saturation `none`.

## Example

Process a tile already staged in UB from the AIV control side.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ asc::indexed_value<float>* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    return asc::argmax<float>(dst, src, 0, {});
}

__aicore__ inline auto read_peak(__ubuf__ const asc::indexed_value<float>* peaks, unsigned row)
{
    return peaks[row].value;
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/indexed_value.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
