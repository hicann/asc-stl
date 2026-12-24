# `asc::argmax`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Return the first maximum index along the axis. An indexed_value output also retains its value.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T, class Input, class Output>
__aicore__ execution_status argmax(Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `dst` | Destination view or accumulator. |
| `src` | Register or view supplying input elements. |
| `axis` | Zero-based axis number. |
| `workspace` | Unnamed trailing UB byte view. |

## Return value

The UB overload returns `execution_status`. Use the output when `success()` is true. On failure, inspect `code()`. An out-of-range axis, a destination of rank other than one, or an incorrect output length returns `invalid_argument`. With a valid axis and destination rank, an input rank above two returns `unsupported`. Failure leaves the output unchanged. A zero-length reduction axis also returns `invalid_argument` when a result is required.

## Constraints

Reductions write to a rank-one view. A scan preserves the input shape. `argmin` and `argmax` write either an index or an `indexed_value<T>` pair, selecting the first occurrence on ties.

When a result is required, the integer index type must represent every position on the reduction axis. For example, `uint8_t` can represent indices 0 through 255 for an axis of length 256. At length 257, the function returns `invalid_argument` and leaves the output unchanged, even if the extremum occurs first.

For rank one, only `axis=0` is valid and the destination must be rank one with length 1. For an `M×N` matrix, axis 0 fixes a column and visits the rows, producing `N` outputs. Axis 1 fixes a row and visits the columns, producing `M` outputs. Invalid axes or destination shapes return `invalid_argument`. The index from `argmin/argmax` starts at zero within each line. For example, row-wise argmax on `[[8,3],[2,9]]` gives `[0,1]`.

## Example

Reduce one feature row [3,1,4,2], yielding 2.

Process a tile already staged in UB from the AIV control side.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ unsigned* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    return asc::argmax<float>(dst, src, 0, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/axis_reduce.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
