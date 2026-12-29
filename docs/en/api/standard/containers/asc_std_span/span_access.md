# asc::std::span access, size, and iteration

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

A span observes contiguous elements. All these observers can be called on a const view.

## Declaration

```cpp
constexpr pointer data() const noexcept;
constexpr reference front() const noexcept;
constexpr reference back() const noexcept;
constexpr reference operator[](size_type index) const noexcept;
constexpr size_type size() const noexcept;
constexpr size_type size_bytes() const noexcept;
constexpr bool empty() const noexcept;
constexpr iterator begin() const noexcept;
constexpr iterator end() const noexcept;
constexpr reverse_iterator rbegin() const noexcept;
constexpr reverse_iterator rend() const noexcept;
```

## Constraints

For checked indexing in a host-only translation unit with exceptions enabled, use [`at`](span_at.md).

`front()` and `back()` require a nonempty view. `operator[]` requires `index < size()`. Library assertions check these conditions when enabled. Do not dereference `end()` or `rend()`.

## Example

### SIMD programming

Each core adds one to a row of eight unsigned values. The control code uses data() and size_bytes() for GM/UB transfers and size() for the vector mask. For input rows 0…7 and 8…15 the output rows are 1…8 and 9…16.

Launch one vector core per output row and set count to the number of output rows. Use separate, 32-byte-aligned GM input and output buffers.

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__simd_vf__ inline void add_one(__ubuf__ unsigned* data, unsigned elements)
{
    vector_bool mask = asc_update_mask_b32(elements);
    vector_uint32_t values;
    asc_loadalign(values, data);
    asc_add_scalar(values, values, 1u, mask);
    asc_storealign(data, values, mask);
}

__global__ __vector__ void add_row_bias(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const asc::std::span<__gm__ unsigned, 8> src(input + 8 * row, 8);
    __ubuf__ unsigned staging[8];
    const asc::std::span<__ubuf__ unsigned, 8> local(staging, 8);
    asc_copy_gm2ub(local.data(), src.data(), src.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    add_one(local.data(), local.size());
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, local.data(), local.size_bytes());
    asc_sync();
}
```

### SIMT programming

Each thread mirrors a row of three adjacent samples. rbegin() begins at the last input element and rend() marks the end of the traversal. begin() supplies the first writable output position. Input [1, 2, 3, 7, 8, 9] produces [3, 2, 1, 9, 8, 7].

Use a one-dimensional grid with at least `count` threads. Allocate separate input and output buffers large enough for all records.

```cpp
#include <asc/std/span>

__global__ void flip_scanlines(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::span<const unsigned, 3> src(input + 3 * i, 3);
    const asc::std::span<unsigned> dst(output + 3 * i, src.size());
    auto next = dst.begin();
    for (auto it = src.rbegin(); it != src.rend(); ++it) {
        *next++ = *it;
    }
}
```

## Related APIs

- [asc::std::span](span.md)
- [API list for this header](asc_std_span.md)
