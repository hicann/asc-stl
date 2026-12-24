# `asc::reduce_product`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Multiply elements along the selected axis. An empty product is one.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T, class Input, class Output>
__aicore__ execution_status reduce_product(Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `dst` | Destination view or accumulator. |
| `src` | Register or view supplying input elements. |
| `axis` | Zero-based axis number. |
| `workspace` | Unnamed trailing UB byte view. |

## Return value

The UB overload returns `execution_status`. Use the output when `success()` is true. On failure, inspect `code()`. An out-of-range axis, a destination of rank other than one, or an incorrect output length returns `invalid_argument`. With a valid axis and destination rank, an input rank above two returns `unsupported`. Failure leaves the output unchanged. An empty reduction axis produces `1` at each output position.

## Constraints

Complete input transfers before accessing UB and keep active element addresses inside their views.

## Example

Reduce one feature row [3,1,4,2], yielding 24.

Process a tile already staged in UB from the AIV control side.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ float* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    return asc::reduce_product<float>(dst, src, 0, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/axis_reduce.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
