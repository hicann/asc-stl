# `asc::load_vector`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

Active lane i loads the UB element at offset + i × stride.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_value<T> load_vector(
    asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, asc::std::ptrdiff_t stride, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `src` | Register or view supplying input elements. |
| `offset` | Element offset from the beginning of the view. |
| `stride` | Distance in elements between consecutive lane addresses. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

Return the vector register containing the result.

## Constraints

Complete input transfers before accessing UB and keep active element addresses inside their views.

## Example

### Example use

After the caller loads two interleaved float channels into UB, this VF selects the first channel. Each invocation processes up to one register of output pixels.

```cpp
#include <asc/memory>
#include <c_api/asc_simd.h>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void extract_first_channel(__ubuf__ const float* input, __ubuf__ float* output, unsigned pixels)
{
    asc::std::span<__ubuf__ const float> pairs(input, 2 * pixels);
    asc::std::span<__ubuf__ float> channel(output, pixels);
    auto active = asc::first_n_mask<float>(pixels);
    auto first = asc::load_vector(pairs, 0, 2, active);
    asc::store_vector(channel, 0, 1, first, active);
}
#endif
```

[Full operator context](../registers.md)

### Extract R from a two-channel image

Each AIV block handles up to 128 pixels. rg_tile describes the interleaved R and G components as (count, 2). r_tile is an independent one-dimensional output. Implicitly converting both tensors to span in control code preserves their UB addresses. Allocate separate GM buffers for 2 × pixels input floats and pixels output floats. Launch ceil(pixels / 128) blocks for nonempty input. MTE2 signals the vector pipe after loading and the vector pipe signals MTE3 before writeback. A tile of 67 pixels uses 64 lanes then 3 lanes.

```cpp
#include <asc/memory>
#include <c_api/asc_simd.h>
#include <tensor_api/tensor.h>

constexpr unsigned tile_pixels = 128;

#if defined(__NPU_ARCH__)
__simd_vf__ inline void extract_r_vf(__ubuf__ const float* input, __ubuf__ float* output, unsigned pixels)
{
    asc::std::span<__ubuf__ const float> pairs(input, 2 * pixels);
    asc::std::span<__ubuf__ float> red(output, pixels);
    constexpr unsigned lanes = 64;  // One 256-byte register of float on Ascend 950.
    for (unsigned i = 0; i < pixels; i += lanes) {
        const unsigned remaining = pixels - i;
        auto active = asc::first_n_mask<float>(remaining < lanes ? remaining : lanes);
        auto r = asc::load_vector(pairs, 2 * i, 2, active);
        asc::store_vector(red, i, 1, r, active);
    }
}
#endif

extern "C" __global__ __vector__ void extract_r(__gm__ float* input, __gm__ float* output, unsigned pixels)
{
#if defined(__NPU_ARCH__)
    namespace te = asc::te;
    const auto first = static_cast<unsigned long long>(block_idx) * tile_pixels;
    if (first >= pixels) return;
    const unsigned remaining = pixels - static_cast<unsigned>(first);
    const unsigned count = remaining < tile_pixels ? remaining : tile_pixels;

    auto rg_tile = te::make_tensor(te::make_mem_ptr<te::location::ub, float>(0),
        te::make_shape(count, 2), te::make_stride(2, te::_1{}));
    auto r_tile = te::make_tensor(te::make_mem_ptr<te::location::ub, float>(2 * tile_pixels * sizeof(float)),
        te::make_shape(count), te::make_stride(te::_1{}));
    asc::std::span pairs = rg_tile;
    asc::std::span red = r_tile;

    asc_copy_gm2ub(pairs.data(), input + 2 * first, pairs.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_vf_call<extract_r_vf>(pairs.data(), red.data(), count);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + first, red.data(), red.size_bytes());
#endif
}
```

[Full operator context](../registers.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/vector_access.h)
- [Indexed and strided register loads and stores](../registers.md)
- [Tensor API · load_gather](https://asc.gitcode.com/api/SIMD-API/tensor_api/reg_vector_compute/register_load/load_gather.html)
