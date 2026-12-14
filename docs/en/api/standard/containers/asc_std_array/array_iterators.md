# asc::std::array — `begin`, `end`, `cbegin`, `cend`, `rbegin`, `rend`, `crbegin`, `crend`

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

Forward traversal starts at the first element. end and cend mark the position after the last. Reverse traversal starts at the last element and its end marker is reached after the first. The c-prefixed forms and calls on a const array give read-only access.

## Declaration

```cpp
constexpr iterator begin() noexcept;
constexpr const_iterator begin() const noexcept;
constexpr const_iterator cbegin() const noexcept;
constexpr iterator end() noexcept;
constexpr const_iterator end() const noexcept;
constexpr const_iterator cend() const noexcept;
constexpr reverse_iterator rbegin() noexcept;
constexpr const_reverse_iterator rbegin() const noexcept;
constexpr const_reverse_iterator crbegin() const noexcept;
constexpr reverse_iterator rend() noexcept;
constexpr const_reverse_iterator rend() const noexcept;
constexpr const_reverse_iterator crend() const noexcept;
```

## Constraints

A nonempty range supports iterator subtraction in its direction of traversal. For an empty array each begin compares equal to its matching end. Use equality to test this case and only dereference iterators that designate elements.

## Example

### SIMD programming

Reverse three tiles along the depth axis. Each core advances from the const reverse beginning of the tile map. crend() marks the end of the reversed range. The output order is back, middle, front.

Each tile contains eight consecutive unsigned values. Use separate 32-byte-aligned buffers and launch one core per output tile. MTE3 writes the tile after the input transfer completes.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void flip_tile_stack(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    const asc::std::array<unsigned, 3> order{{0, 1, 2}};
    if (tile >= order.crend() - order.crbegin()) {
        return;
    }
    const unsigned source = *(order.crbegin() + tile);
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT programming

Each thread mirrors a triplet of neighboring samples. It loads through mutable forward iterators and writes through const reverse iterators. end() and rend() mark the ends of their ranges. Input [2, 5, 9, 1, 3, 8] becomes [9, 5, 2, 8, 3, 1].

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers.

```cpp
#include <asc/std/array>

__global__ void mirror_triplets(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 3> window{};
    const auto base = i * window.size();
    const unsigned* src = input + base;
    for (auto it = window.begin(); it != window.end(); ++it) {
        *it = *src++;
    }
    const auto& read = window;
    unsigned* dst = output + base;
    for (auto it = read.rbegin(); it != read.rend(); ++it) {
        *dst++ = *it;
    }
}
```

## Related APIs

- [Header API list](asc_std_array.md)
