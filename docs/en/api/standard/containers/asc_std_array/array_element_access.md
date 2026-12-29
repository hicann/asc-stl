# asc::std::array — `operator[]`, `front`, `back`, `data`, `elements`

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

For a nonempty array, index counts from zero. front and back refer to indices 0 and Size - 1. A mutable array returns a reference or pointer through which a mutable element can be changed. A const array adds const to the element type. This implementation exposes the storage member elements for Size > 0. data() returns a null pointer for Size == 0.

## Declaration

```cpp
// Size > 0
T elements[Size];

// array<T, Size> and array<T, 0>
constexpr reference operator[](size_type index) noexcept;
constexpr const_reference operator[](size_type index) const noexcept;
constexpr reference front() noexcept;
constexpr const_reference front() const noexcept;
constexpr reference back() noexcept;
constexpr const_reference back() const noexcept;
constexpr pointer data() noexcept;
constexpr const_pointer data() const noexcept;
```

## Constraints

Call operator[] only with index < Size and call front or back only on a nonempty array. For checked indexing in a host-only translation unit with exceptions enabled, use [`at`](array_at.md). An array with volatile elements preserves volatile on access. The member functions have no overload for a volatile-qualified container object.

## Example

### SIMD programming

Pad two input tiles by replicating their borders. The control code sets the first and last map entries through mutable front() and back(), then uses a const subscript to look up the source. The four tiles are left, left, right, right.

Each tile contains eight consecutive unsigned values. Use separate 32-byte-aligned buffers and launch one core per output tile. MTE3 writes the tile after the input transfer completes.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void replicate_border_tiles(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    asc::std::array<unsigned, 4> map{{0, 0, 1, 0}};
    map.front() = map[1];
    map.back() = map[2];
    const auto& read = map;
    const unsigned source = read[tile];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT programming

Each thread loads one RGB pixel through mutable data(), then uses const front(), subscript and back() to write BGR. Input [1, 2, 3, 4, 5, 6] yields [3, 2, 1, 6, 5, 4]. data() points to the first element of the nonempty array’s elements storage.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers.

```cpp
#include <asc/std/array>

__global__ void swap_rb(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 3> pixel{};
    const auto base = i * pixel.size();
    for (unsigned c = 0; c < pixel.size(); ++c) {
        pixel.data()[c] = input[base + c];
    }
    const auto& channels = pixel;
    output[base] = channels.back();
    output[base + 1] = channels[1];
    output[base + 2] = channels.front();
}
```

## Related APIs

- [Header API list](asc_std_array.md)
