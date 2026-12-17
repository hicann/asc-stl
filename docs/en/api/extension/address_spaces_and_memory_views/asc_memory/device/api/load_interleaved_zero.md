# `asc::load_interleaved_zero`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

For 16/32-bit elements, load consecutive UB values into even lanes and zero odd lanes.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_value<T> load_interleaved_zero(
    asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `src` | Register or view supplying input elements. |
| `offset` | Element offset from the beginning of the view. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

Return the vector register containing the result.

## Constraints

Complete input transfers before accessing UB and keep active element addresses inside their views.

## Example

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ const float* samples, __ubuf__ float* output, unsigned n)
{
    const auto active = asc::first_n_mask<float>(2 * n);
    const auto x = asc::load_interleaved_zero(asc::std::span<__ubuf__ const float>(samples, n), 0, active);
    asc::store_vector(asc::std::span<__ubuf__ float>(output, 2 * n), 0, 1, x, active);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/vector_access.h)
- [Indexed and strided register loads and stores](../registers.md)
- [Tensor API · load_gather](https://asc.gitcode.com/api/SIMD-API/tensor_api/reg_vector_compute/register_load/load_gather.html)
