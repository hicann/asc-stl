# `asc::std::span (Tensor)`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

Implicitly construct a dynamic-extent span over a compatible GM or UB tensor, preserving its address space and element constness.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class Tensor, class Access = __span_detail::tensor_access<Tensor>,
        enable_if_t<is_convertible_v<typename Access::element_type (*)[], element_type (*)[]>, int> = 0>
    constexpr span(const Tensor& tensor) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `tensor` | Contiguous GM or UB tensor supplying the underlying storage. |

## Constraints

- A rank-one tensor requires unit stride. A non-unit static stride is rejected at compile time. A non-unit runtime stride or a negative extent yields an empty span.
- Higher ranks require scalar extents and strides in contiguous row-major order. Singleton axes may have arbitrary strides. A zero extent preserves the start address and yields a zero length. Padding, transposed or other noncontiguous layouts, negative extents, and an overflowing element count yield empty spans.
- Fixed-extent destinations, nested layouts, other memory spaces such as L1, and nibble-addressed packed elements are excluded at compile time. Read-only elements retain their const qualification.
- `asc::as_tensor(src)` accepts static- and dynamic-extent GM/UB spans. It returns an official one-dimensional, unit-stride tensor with the same start, length and element access. Both conversions reuse the original storage.

## Example

### Example use

This single-core kernel extracts a row from a contiguous GM matrix into a separate output buffer with room for `columns` elements. For input `[[1,2],[3,4],[5,6]]`, selecting row 1 returns `[3,4]`.

```cpp
#include <asc/memory>
#include <tensor_api/tensor.h>

extern "C" __global__ __vector__ void extract_row(
    __gm__ const float* input, __gm__ float* output, unsigned rows, unsigned columns, unsigned row)
{
#if defined(__NPU_ARCH__)
    namespace te = asc::te;
    if (row >= rows || columns == 0) {
        return;
    }
    auto matrix = te::make_tensor(te::make_mem_ptr<te::location::gm>(input),
        te::make_shape(rows, columns), te::make_stride(columns, te::_1{}));
    asc::std::span elements = matrix;
    if (elements.empty()) {
        return;
    }
    auto selected = asc::as_tensor(elements.subspan(static_cast<asc::std::size_t>(row) * columns, columns));
    for (unsigned col = 0; col < columns; ++col) {
        output[col] = selected[te::make_coord(col)];
    }
#endif
}
```

[Full operator context](../indexed.md)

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

### Construct from a UB tensor

Update a channel gain. Writing elements modifies the original UB storage of tile.

```cpp
#include <asc/memory>
#include <tensor_api/tensor.h>

#if defined(__NPU_ARCH__)
__aicore__ inline void set_channel(__ubuf__ float* channels, unsigned n, unsigned i, float gain)
{
    auto tile = asc::as_tensor(asc::std::span<__ubuf__ float>(channels, n));
    asc::std::span<__ubuf__ float> elements = tile;
    if (i < elements.size()) elements[i] = gain;
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../include/asc/std/span)
- [Tensor views and indexed UB access](../indexed.md)
