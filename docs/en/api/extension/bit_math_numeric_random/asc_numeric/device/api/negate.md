# `asc::negate`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Compute the additive inverse of each element.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_value<T> negate(vector_value<T> input, vector_mask active) noexcept;

template <class T>
__aicore__ void negate(asc::std::span<asc_stl_lib_simt_ubuf T> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `input` | Register or view supplying input elements. |
| `active` | Mask selecting participating lanes at the input element width. |
| `dst` | Destination view or accumulator. |
| `x` | Operands paired at corresponding positions. |
| `workspace` | Unnamed trailing UB byte view. |

## Return value

Return the vector register containing the result.

The UB overload returns `void` and writes the equally sized output. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

## Constraints

The UB inputs and destination must have equal lengths. The trailing byte span may be empty.

## Example

Reverse a residual’s sign, turning [2,-3] into [-2,3].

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
    const auto result = asc::negate(x, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf float>(output, n), 0, 1, result, active);
}
#endif
```

### UB

Process a tile already staged in UB from the AIV control side.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline void process_tile(__ubuf__ float* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, n);
    auto src = asc::std::span(samples, n);
    asc::negate(dst, src, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/elementwise.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
