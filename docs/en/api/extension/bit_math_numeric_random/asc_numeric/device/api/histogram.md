# `asc::histogram`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Count inputs in each half-open bin, ignoring out-of-range values.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T, class Count = asc::std::uint32_t>
__aicore__ execution_status histogram(asc::std::span<asc_stl_lib_simt_ubuf Count> counts, asc::std::span<asc_stl_lib_simt_ubuf const T> values, asc::std::span<asc_stl_lib_simt_ubuf const T> edges) noexcept;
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

For example, let `bins` be a writable UB `uint32_t` pointer and let `values` and `edges` be read-only UB spans of `int`. The call `asc::histogram<int>({bins, 2}, values, edges)` uses the default count type. The cumulative overload accepts the same arguments.

**Boundaries and output.** Bin `i` covers `[edges[i], edges[i+1])`. Skip samples below the first edge or at or above the last. A sample equal to an interior edge goes into the bin on its right. With `edges=[0,10,20]` and `values=[-1,0,9,10,19,20,21]`, the ordinary histogram writes `[2,2]` and the cumulative histogram writes `[2,4]`. Valid calls zero the bins first, so empty samples yield all zeros.

## Example

Bin brightness values. Edges [0,2,4] with values [0,1,2,4] produce [2,1].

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
    return asc::histogram(dst, src, asc::std::span(edges, bins + 1));
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/statistics.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
