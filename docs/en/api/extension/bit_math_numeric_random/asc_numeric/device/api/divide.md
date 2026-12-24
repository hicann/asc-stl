# `asc::divide`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Divide x by y at each position. Integer divisors must be nonzero and the quotient representable.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_value<T> divide(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
__aicore__ void divide(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `x` | Operands paired at corresponding positions. |
| `y` | Operands paired at corresponding positions. |
| `active` | Mask selecting participating lanes at the input element width. |
| `dst` | Destination view or accumulator. |
| `workspace` | Unnamed trailing UB byte view. |

## Return value

Return the vector register containing the result.

The UB overload returns `void` and writes the equally sized output. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

## Constraints

The UB inputs and destination must have equal lengths. The trailing byte span may be empty. Integer division requires nonzero divisors and representable quotients.

## Example

Normalize by a reference amplitude. Inputs [8,6] divided by [4,3] give [2,2].

### VF

Process 1 to 64 consecutive elements in a VF, masking the tail with active.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ float* output,
    __ubuf__ const float* x_tile,
    __ubuf__ const float* y_tile,
    unsigned n)
{
    const auto active = asc::first_n_mask<float>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(x_tile, n), 0, 1, active);
    const auto y = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(y_tile, n), 0, 1, active);
    const auto result = asc::divide(x, y, active);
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
    __ubuf__ const float* reference,
    unsigned n)
{
    auto dst = asc::std::span(output, n);
    auto src = asc::std::span(samples, n);
    auto ref = asc::std::span(reference, n);
    asc::divide(dst, src, ref, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/elementwise.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
