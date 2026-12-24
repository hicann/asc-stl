# `asc::inclusive_scan`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Compute inclusive prefix sums along the axis.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class Output, class Input>
__aicore__ execution_status inclusive_scan(Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `dst` | Destination view or accumulator. |
| `src` | Register or view supplying input elements. |
| `axis` | Zero-based axis number. |
| `workspace` | Unnamed trailing UB byte view. |

## Return value

The UB overload returns `execution_status`. Use the output when `success()` is true. On failure, inspect `code()`. Different input and output ranks return `invalid_argument`. For rank one or two, an invalid axis or mismatched shape also returns `invalid_argument`. Other matching ranks return `unsupported`. Failure leaves the output unchanged.

## Constraints

`inclusive_scan` accumulates in the destination element type and includes the current item. For example, scanning `[2,3,4]` produces `[2,5,9]`.

## Example

Convert row counts into cumulative end offsets. [2,3,4] gives [2,5,9].

Process a tile already staged in UB from the AIV control side.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ float* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, n);
    auto src = asc::std::span(samples, n);
    return asc::inclusive_scan(dst, src, 0, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/scan.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
