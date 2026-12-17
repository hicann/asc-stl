# `asc::gather`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

Read src at each element index into the corresponding output position.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T, class Index>
__aicore__ status gather(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> src, asc::std::span<__ubuf__ const Index> indices) noexcept;

template <class T, class Index>
__simd_callee__ vector_value<T> gather(
    asc::std::span<__ubuf__ const T> src, vector_value<Index> indices, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `dst` | Destination view or accumulator. |
| `src` | Register or view supplying input elements. |
| `indices` | Element indices, measured in elements. Sorting writes original positions here. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

Check success() on the returned status before consuming the destination.

Return the vector register containing the result.

## Constraints

In AIV control code, `gather` performs `dst[i] = src[indices[i]]` and `scatter` performs `dst[indices[i]] = src[i]`. Use dynamic-extent UB spans and integer indices. An undersized gather destination or scatter source yields `insufficient_storage`. Out-of-range indices or duplicate scatter destinations yield `invalid_argument`. On these errors the destination retains its contents. Check the returned `status` with `success()`. Call `wait_memory<asc::memory_space::global>()` or `wait_memory<asc::memory_space::unified_buffer>()` to wait for accesses to the corresponding space.

## Example

This UB helper permutes channels using separate input, output, and index regions. An RGB input and the index table `{2, 1, 0}` produce BGR output.

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::status reorder_channels(__ubuf__ float* dst, __ubuf__ const float* src,
    __ubuf__ const unsigned* order, unsigned channels)
{
    return asc::gather(asc::std::span(dst, channels), asc::std::span(src, channels),
        asc::std::span(order, channels));
}
#endif
```

[Full operator context](../indexed.md)

### VF register overload

Load the staged channel map into a register and process 1 to 64 channels. The map permutes [0,n). Use separate, 32-byte aligned UB regions for input, output and indices.

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void reorder_tile(__ubuf__ const float* samples, __ubuf__ const unsigned* map,
    __ubuf__ float* output, unsigned n)
{
    const auto active = asc::first_n_mask<float>(n);
    asc::std::span<__ubuf__ const float> src(samples, n);
    asc::std::span<__ubuf__ float> dst(output, n);
    const auto index = asc::load_vector(asc::std::span<__ubuf__ const unsigned>(map, n), 0, 1, active);
    const auto reordered = asc::gather(src, index, active);
    asc::store_vector(dst, 0, 1, reordered, active);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/indexed_access.h)
- [Tensor views and indexed UB access](../indexed.md)
- [Indexed and strided register loads and stores](../registers.md)
- [Tensor API · load_gather](https://asc.gitcode.com/api/SIMD-API/tensor_api/reg_vector_compute/register_load/load_gather.html)
