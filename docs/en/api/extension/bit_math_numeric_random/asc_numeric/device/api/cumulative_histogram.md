# `asc::cumulative_histogram`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Compute the inclusive prefix sum of histogram counts.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T, class Count = asc::std::uint32_t>
__aicore__ execution_status cumulative_histogram(
    asc::std::span<asc_stl_lib_simt_ubuf Count> counts, asc::std::span<asc_stl_lib_simt_ubuf const T> values, asc::std::span<asc_stl_lib_simt_ubuf const T> edges) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `counts` | One output counter per bin. |
| `values` | Register or view supplying input elements. |
| `edges` | Strictly increasing bin boundaries, one more than the bin count. |

## Return value

The UB overload returns `execution_status`. Use the output when `success()` is true. On failure, inspect `code()`. The function returns `invalid_argument` and preserves the original counts if there are fewer than two edges, the edges are not strictly increasing, `counts.size()` differs from `edges.size() - 1`, or the sample count exceeds the maximum value of `Count`. Otherwise it returns `success`.

## Constraints

`histogram(counts, values, edges)` writes the number of samples in each bin. `cumulative_histogram(counts, values, edges)` bins the same raw samples and writes the sum from bin 0 through the current bin. Both overwrite their output and can be called independently.

## Example

Build cumulative brightness counts. Edges [0,2,4] with values [0,1,2,4] give [2,3].

Process a tile already staged in UB from the AIV control side.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ unsigned* output,
    __ubuf__ const float* samples,
    __ubuf__ const float* edges,
    unsigned bins,
    unsigned n)
{
    auto dst = asc::std::span(output, bins);
    auto src = asc::std::span(samples, n);
    return asc::cumulative_histogram(dst, src, asc::std::span(edges, bins + 1));
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/statistics.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
