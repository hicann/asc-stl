# `asc::scatter`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

Write each input into the indexed element of dst.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T, class Index>
__aicore__ status scatter(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> src, asc::std::span<__ubuf__ const Index> indices) noexcept;

template <class T, class Index>
__simd_callee__ void scatter(
    asc::std::span<__ubuf__ T> dst, vector_value<Index> indices, vector_value<T> value, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `dst` | Destination view or accumulator. |
| `src` | Register or view supplying input elements. |
| `indices` | Element indices, measured in elements. Sorting writes original positions here. |
| `value` | Value at this position or scalar to broadcast or convert. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

Check success() on the returned status before consuming the destination.

Returns void. The operation acts through its writable arguments or memory ordering.

## Constraints

In AIV control code, `gather` performs `dst[i] = src[indices[i]]` and `scatter` performs `dst[indices[i]] = src[i]`. Use dynamic-extent UB spans and integer indices. An undersized gather destination or scatter source yields `insufficient_storage`. Out-of-range indices or duplicate scatter destinations yield `invalid_argument`. On these errors the destination retains its contents. Check the returned `status` with `success()`. Call `wait_memory<asc::memory_space::global>()` or `wait_memory<asc::memory_space::unified_buffer>()` to wait for accesses to the corresponding space.

Selected indices must be in range. Use the native index width and unique destination indices for scatter. For a supported type and a 32-byte-aligned UB address, a successful SDK compile probe enables Tensor API load_gather and store_scatter. Other supported configurations use asc_gather and asc_scatter. Strides and offsets count elements. Negative strides traverse the view in reverse. The register helpers require the asc/simd_types extension.

## Example

Use the scalar scatter overload when each source channel has a destination index. With src=[R,G,B] and to=[2,0,1], dst receives [G,B,R]. Use three independent UB regions. A duplicate or out-of-range destination returns invalid_argument and preserves dst.

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::status map_channels(__ubuf__ float* dst, __ubuf__ const float* src,
                                           __ubuf__ const unsigned* to, unsigned channels)
{
    return asc::scatter(asc::std::span(dst, channels), asc::std::span(src, channels),
                        asc::std::span(to, channels));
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
    const auto values = asc::load_vector(src, 0, 1, active);
    asc::scatter(dst, index, values, active);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/indexed_access.h)
- [Tensor views and indexed UB access](../indexed.md)
- [Indexed and strided register loads and stores](../registers.md)
