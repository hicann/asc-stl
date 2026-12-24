# `asc::reduce_mean`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Compute the arithmetic mean of a nonempty input. Integer view results truncate toward zero.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T, class Input, class Output>
__aicore__ execution_status reduce_mean(Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
__simd_callee__ vector_value<T> reduce_mean(vector_value<T> input, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `dst` | Destination view or accumulator. |
| `src` | Register or view supplying input elements. |
| `axis` | Zero-based axis number. |
| `workspace` | Unnamed trailing UB byte view. |
| `input` | Register or view supplying input elements. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

The UB overload returns `execution_status`. Use the output when `success()` is true. On failure, inspect `code()`. An out-of-range axis, a destination of rank other than one, or an incorrect output length returns `invalid_argument`. With a valid axis and destination rank, an input rank above two returns `unsupported`. Failure leaves the output unchanged. A zero-length reduction axis also returns `invalid_argument` when a result is required.

The register reduction result is in lane zero.

## Constraints

**Register reductions.** Read the result from lane 0 even when input lane 0 was masked. `reduce_sum` clears the remaining lanes and yields zero for an empty mask. `reduce_min/max` put the extremum in lane 0 and the raw bits of its first input index in lane 1 (read floating-point lane 1 as an unsigned integer of the same width). Other lanes are zero. For an empty mask, the minimum is the integer upper bound or positive infinity, the maximum is the integer lower bound or negative infinity, and there is no valid index. `reduce_mean` requires at least one active lane. Read its mean from lane 0 only.

Explicit `T` determines input conversion and accumulation. For `[200,200]`, `reduce_mean<uint8_t>` wraps the sum to 144 and returns 72. With `uint32_t` it returns 200. Integral means use the actual axis length as divisor and truncate negative quotients toward zero. `inclusive_scan` accumulates in the destination element type and includes the current element: `[2,3,4]` yields `[2,5,9]`.

## Example

Reduce one feature row [3,1,4,2], yielding 2.5.

### VF

Process 1 to 64 consecutive elements in a VF, masking the tail with active.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ float* output,
    __ubuf__ const float* x_tile,
    unsigned n)
{
    const auto active = asc::first_n_mask<float>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(x_tile, n), 0, 1, active);
    const auto result = asc::reduce_mean(x, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf float>(output, 1), 0, 1, result, asc::first_n_mask<float>(1));
}
#endif
```

### UB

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
    return asc::reduce_mean<float>(dst, src, 0, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/axis_reduce.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
