# `asc::reduce_xor_sum`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Sum the pairwise bitwise XOR values into dst[0].

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__aicore__ execution_status reduce_xor_sum(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `dst` | Destination view or accumulator. |
| `x` | Operands paired at corresponding positions. |
| `y` | Operands paired at corresponding positions. |
| `workspace` | Unnamed trailing UB byte view. |

## Return value

The UB overload returns `execution_status`. Use the output when `success()` is true. On failure, inspect `code()`. `reduce_xor_sum` reduces two ranges to one result and follows the reduction status convention. Unequal input lengths or `dst.size() != 1` return `invalid_argument` without changing the destination. Two empty inputs and a one-element destination write zero and return `success`.

## Constraints

Accumulate `Σ(x[i] ^ y[i])` in `T` and write the result to `dst[0]`.

## Example

Compare integer fields. [1,3] and [0,1] produce XOR values [1,2] and a total of 3.

Process a tile already staged in UB from the AIV control side.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ unsigned* output,
    __ubuf__ const unsigned* samples,
    __ubuf__ const unsigned* reference,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    auto ref = asc::std::span(reference, n);
    return asc::reduce_xor_sum(dst, src, ref, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/statistics.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
