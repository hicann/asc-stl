# `asc::indexed_value::index`

## Product support

C++17 / C++20.

## Description

Hold the zero-based index along the reduced axis.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
asc::std::size_t index;
```

## Constraints

**Register reductions.** Read the result from lane 0 even when input lane 0 was masked. `reduce_sum` clears the remaining lanes and yields zero for an empty mask. `reduce_min/max` put the extremum in lane 0 and the raw bits of its first input index in lane 1 (read floating-point lane 1 as an unsigned integer of the same width). Other lanes are zero. For an empty mask, the minimum is the integer upper bound or positive infinity, the maximum is the integer lower bound or negative infinity, and there is no valid index. `reduce_mean` requires at least one active lane. Read its mean from lane 0 only.

Reductions write to a rank-one view. A scan preserves the input shape. `argmin` and `argmax` write either an index or an `indexed_value<T>` pair, selecting the first occurrence on ties.

For rank one, only `axis=0` is valid and the destination must be rank one with length 1. For an `M×N` matrix, axis 0 fixes a column and visits the rows, producing `N` outputs. Axis 1 fixes a row and visits the columns, producing `M` outputs. Invalid axes or destination shapes return `invalid_argument`. The index from `argmin/argmax` starts at zero within each line. For example, row-wise argmax on `[[8,3],[2,9]]` gives `[0,1]`.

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
    return peaks[row].index;
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/indexed_value.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
