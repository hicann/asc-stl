# `asc::multiply_add`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Compute a × b + c in registers. The UB overload accumulates a × b into dst.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_value<T> multiply_add(
    vector_value<T> a, vector_value<T> b, vector_value<T> c, vector_mask active) noexcept;

template <class T>
__aicore__ void multiply_add(asc::std::span<asc_stl_lib_simt_ubuf T> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> a, asc::std::span<asc_stl_lib_simt_ubuf const T> b) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `a` | Operands paired at corresponding positions. |
| `b` | Operands paired at corresponding positions. |
| `c` | Third operand added to the product. |
| `active` | Mask selecting participating lanes at the input element width. |
| `dst` | Destination view or accumulator. |

## Return value

Return the vector register containing the result.

The UB overload returns `void` and writes the equally sized output. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

## Constraints

A `vector_value<T>` holds lanes numbered from zero. Element-wise arithmetic writes zero in masked lanes and comparisons clear the corresponding result bits. Register `multiply_add` computes `a*b+c`; `scaled_add` computes `dst+x*factor`.

Integer add, subtract and multiply retain the low bits of the element width. Integer divide requires a nonzero divisor and a representable quotient. Use the scalar `*_overflow` operations for checked integer results. UB `multiply_add` computes `dst[i] += a[i]*b[i]`, and `scaled_add` computes `dst[i] += x[i]*factor`. Both read the original destination and make no single-rounding FMA guarantee.

## Example

Apply channel-wise affine calibration. For the UB overload, initialize the output with bias before accumulating sample times gain.

### VF

Process 1 to 64 consecutive elements in a VF, masking the tail with active.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ float* output,
    __ubuf__ const float* x_tile,
    __ubuf__ const float* y_tile,
    __ubuf__ const float* bias_tile,
    unsigned n)
{
    const auto active = asc::first_n_mask<float>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(x_tile, n), 0, 1, active);
    const auto y = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(y_tile, n), 0, 1, active);
    const auto bias = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(bias_tile, n), 0, 1, active);
    const auto result = asc::multiply_add(x, y, bias, active);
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
    asc::multiply_add(dst, src, ref);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/accumulate.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
