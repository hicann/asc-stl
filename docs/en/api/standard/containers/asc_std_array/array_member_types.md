# asc::std::array — `value_type`, `size_type`, `difference_type`, `reference`, `const_reference`, `pointer`, `const_pointer`, `iterator`, `const_iterator`, `reverse_iterator`, `const_reverse_iterator`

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

Both array specializations expose the same eleven type names. Use size_type for element counts and difference_type for signed distances between iterators into a nonempty array. Mutable iterators are pointers to T. Read-only iterators add const to T. The two reverse iterator types wrap their respective forward pointers.

## Declaration

```cpp
using value_type = T;
using size_type = size_t;
using difference_type = ptrdiff_t;
using reference = T&;
using const_reference = const T&;
using pointer = T*;
using const_pointer = const T*;
using iterator = pointer;
using const_iterator = const_pointer;
using reverse_iterator = asc::std::reverse_iterator<iterator>;
using const_reverse_iterator = asc::std::reverse_iterator<const_iterator>;
```

## Constraints

All aliases describe an element type or an iterator type. On an empty array these types can be named, but there is no element to dereference.

## Example

### SIMD programming

Interleave two input planes containing two tiles each. The map uses value_type for source tile indices, size_type for the output index and const_iterator for read-only access. The resulting tile order is 0, 2, 1, 3.

Each tile contains eight adjacent unsigned values. Launch four cores with separate 32-byte-aligned input and output buffers of 32 elements each.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void interleave_tile_banks(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    using Map = asc::std::array<unsigned, 4>;
    const Map order{{0, 2, 1, 3}};
    const Map::size_type index = tile;
    const Map::const_iterator first = order.cbegin();
    const Map::value_type source = first[index];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT programming

Each thread finds the largest channel of one RGB pixel. Pixel supplies the element and iterator types, and const_reference refers to the channel being inspected. Pixels (5, 1, 9) and (2, 8, 6) yield [9, 8].

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers.

```cpp
#include <asc/std/array>

__global__ void pixel_peak(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Pixel = asc::std::array<unsigned, 3>;
    const unsigned* p = input + 3 * i;
    const Pixel pixel{{p[0], p[1], p[2]}};
    Pixel::value_type peak = pixel.front();
    for (Pixel::const_iterator it = pixel.cbegin(); it != pixel.cend(); ++it) {
        Pixel::const_reference channel = *it;
        if (peak < channel) {
            peak = channel;
        }
    }
    output[i] = peak;
}
```

## Related APIs

- [Header API list](asc_std_array.md)
