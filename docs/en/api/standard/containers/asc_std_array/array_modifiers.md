# asc::std::array — `fill`, `swap`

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

fill assigns value to every element and returns void. Member swap exchanges corresponding elements of two arrays of identical type and extent. Existing pointers into an array stay with that array and see its new values.

## Declaration

```cpp
// array<T, Size>, Size > 0
constexpr void fill(const T& value);
constexpr void swap(array& other) noexcept(is_nothrow_swappable_v<T>);

// array<T, 0>
constexpr void fill(const T& value) noexcept;
constexpr void swap(array& other) noexcept;

// namespace asc::std
template<class T, size_t Size, enable_if_t<Size == 0 || is_nothrow_swappable_v<T>, int> = 0>
constexpr void swap(array<T, Size>& left, array<T, Size>& right) noexcept(noexcept(left.swap(right)));
```

## Constraints

For positive extents the dedicated free swap overload participates when T is nothrow-swappable. For zero extent it participates regardless of that trait. Both empty member operations are no-ops on non-const element types and reject const elements when called.

## Example

### SIMD programming

Four input planes form two pairs. The first pair keeps its order. The last two cores use member swap to select the reversed map for their pair. Output planes come from input planes 0, 1, 3 and 2.

Each tile contains eight consecutive unsigned values. Use separate 32-byte-aligned buffers and launch one core per output tile. MTE3 writes the tile after the input transfer completes.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void select_plane_layout(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    asc::std::array<unsigned, 2> order{{0, 1}};
    asc::std::array<unsigned, 2> reverse{{1, 0}};
    const unsigned pair = tile / 2;
    if (pair == 1) {
        order.swap(reverse);
    }
    const unsigned source = pair * 2 + order[tile % 2];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT programming

Each thread paints one RGB pixel according to a binary flag. fill initializes the background to black. For a set flag, the free swap moves the foreground color into the output pixel. Flags [1, 0] produce [8, 16, 32, 0, 0, 0].

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers.

```cpp
#include <asc/std/array>

__global__ void paint_masked_rgb(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 3> pixel{};
    pixel.fill(0);
    if (input[i] != 0) {
        asc::std::array<unsigned, 3> foreground{{8, 16, 32}};
        asc::std::swap(pixel, foreground);
    }
    for (unsigned c = 0; c < pixel.size(); ++c) {
        output[i * pixel.size() + c] = pixel[c];
    }
}
```

## Related APIs

- [Header API list](asc_std_array.md)
