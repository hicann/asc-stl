# `asc::multiply_wide`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Select the lower or upper half of the 32-bit inputs with part and compute full 64-bit products of the same signedness.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class To, class T>
__simd_callee__ vector_value<To> multiply_wide(
    vector_value<T> x, vector_value<T> y, unsigned part, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `x` | Operands paired at corresponding positions. |
| `y` | Operands paired at corresponding positions. |
| `part` | 0 selects the lower half and 1 selects the upper half. Other values return an all-zero register. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

Return the vector register containing the result.

## Constraints

Complete input transfers before accessing UB and keep active element addresses inside their views.

## Example

Form full products of 32-bit counts and weights. The helper returns the lower half as a register of up to 32 valid widened products.

Process 1 to 64 consecutive elements in a VF, masking the tail with active.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_callee__ inline asc::vector_value<asc::std::uint64_t> weighted_counts(
    __ubuf__ const unsigned* counts, __ubuf__ const unsigned* weights, unsigned n)
{
    const auto active = asc::first_n_mask<unsigned>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const unsigned>(counts, n), 0, 1, active);
    const auto w = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const unsigned>(weights, n), 0, 1, active);
    return asc::multiply_wide<asc::std::uint64_t>(x, w, 0, active);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/multiply_wide.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
