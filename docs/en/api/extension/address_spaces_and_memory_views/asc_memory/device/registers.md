# Indexed and strided register loads and stores

## Product support

Ascend 950PR and 950DT.

## Description

Use an index register or a stride to access UB from a SIMD VF. The mask selects valid elements. Loads return a vector_value. Stores and barriers return void.

## Declaration

```cpp
namespace asc {
template <class T, class Index>
__simd_callee__ vector_value<T> gather(
    asc::std::span<__ubuf__ const T> src, vector_value<Index> indices, vector_mask active) noexcept;
template <class T, class Index>
__simd_callee__ void scatter(
    asc::std::span<__ubuf__ T> dst, vector_value<Index> indices, vector_value<T> value, vector_mask active) noexcept;
template <class T>
__simd_callee__ vector_value<T> load_vector(
    asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, asc::std::ptrdiff_t stride, vector_mask active) noexcept;
template <class T>
__simd_callee__ void store_vector(asc::std::span<__ubuf__ T> dst, asc::std::size_t offset, asc::std::ptrdiff_t stride,
    vector_value<T> value, vector_mask active) noexcept;
template <class T>
__simd_callee__ vector_value<T> load_interleaved_zero(
    asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, vector_mask active) noexcept;

template <class Dependency>
__simd_callee__ void vector_memory_barrier(Dependency kind) noexcept;
}  // namespace asc
```

## Constraints

Selected indices must be in range. Use the native index width and unique destination
indices for scatter. The register helpers require the `<asc/simd_types>` extension.
Strides and offsets count elements. Negative strides traverse the view in reverse.

### Tensor API selection

When you use the `asc_stl_experimental` CMake target, CMake runs a
[compile probe](../../../../../../../experimental/cmake/probe_te_indexed_access.asc)
with the ASC compiler. It includes `<tensor_api/experimental/vector_ops.h>` and
checks both `load_gather` and `store_scatter`. If the probe succeeds, the target
defines `asc_stl_lib_experimental_has_te_indexed_access=1` for ASC compilation.
Rerun CMake after changing the SDK or the extra include directories.

The headers default to the C API. If you use another build system, set this
macro to `1` for device compilation only after the same probe succeeds.

When using the current experimental headers with the Tensor API enabled,
include `<asc/numeric>` before `<asc/memory>` so the compiler can see the
declaration of `asc::as_tensor` when it parses the indexed access templates.

With the Tensor API enabled, `gather` and `scatter` use
`asc::te::experimental::load_gather` and `asc::te::experimental::store_scatter`
when the view starts at a 32-byte-aligned UB address and the element type is
a signed or unsigned 8-, 16- or 32-bit integer, `half`, `bfloat16_t` or `float`.
For other supported configurations, including a failed probe or an unaligned
subview, the functions use `asc_gather` and `asc_scatter`.

## Example

After the caller loads two interleaved float channels into UB, this VF selects the first channel. Each invocation processes up to one register of output pixels.

```cpp
#include <asc/numeric>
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

For input [R0,G0,R1,G1,R2,G2] and pixels equal to 3, the output is [R0,R1,R2].

## Extract R from a two-channel image

Each AIV block handles up to 128 pixels. rg_tile describes the interleaved R and G components as (count, 2). r_tile is an independent one-dimensional output. Implicitly converting both tensors to span in control code preserves their UB addresses. Allocate separate GM buffers for 2 × pixels input floats and pixels output floats. Launch ceil(pixels / 128) blocks for nonempty input. MTE2 signals the vector pipe after loading and the vector pipe signals MTE3 before writeback. A tile of 67 pixels uses 64 lanes then 3 lanes.

```cpp
#include <asc/numeric>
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

## Related APIs

- [Device interface list](../device_apis.md)

## Individual API reference

- [`gather`](api/gather.md)
- [`load_interleaved_zero`](api/load_interleaved_zero.md)
- [`load_vector`](api/load_vector.md)
- [`scatter`](api/scatter.md)
- [`store_vector`](api/store_vector.md)
- [`vector_memory_barrier`](api/vector_memory_barrier.md)
