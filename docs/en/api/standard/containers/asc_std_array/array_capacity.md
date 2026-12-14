# asc::std::array — `empty`, `size`, `max_size`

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

All three queries depend only on the fixed template argument Size. size and max_size both return Size as size_type, even if none of the stored elements has been assigned individually. empty returns true exactly when Size is zero.

## Declaration

```cpp
constexpr bool empty() const noexcept;
constexpr size_type size() const noexcept;
constexpr size_type max_size() const noexcept;
```

## Constraints

The largest valid index for Size > 0 is size() - 1. For Size == 0 there is no valid index.

## Example

### SIMD programming

Duplicate each of two input channels. Four cores produce A, A, B, B. empty() detects an unconfigured map, size() gives its length, and max_size() checks its two entries at compile time.

Each tile contains eight consecutive unsigned values. Use separate 32-byte-aligned buffers and launch one core per output tile. MTE3 writes the tile after the input transfer completes.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void repeat_channels(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    constexpr asc::std::array<unsigned, 2> channels{{0, 1}};
    static_assert(channels.max_size() == 2);
    if (channels.empty() || tile / 2 >= channels.size()) {
        return;
    }
    const unsigned source = channels[tile / 2];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT programming

Each thread computes the integer mean of one RGB pixel. size() supplies the input stride and divisor. For channels in [0, 255], pixels (2, 4, 6) and (5, 8, 11) produce [4, 8].

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers.

```cpp
#include <asc/std/array>

__global__ void mean_rgb(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 3> rgb{};
    unsigned sum = 0;
    for (unsigned c = 0; c < rgb.size(); ++c) {
        rgb[c] = input[i * rgb.size() + c];
        sum += rgb[c];
    }
    output[i] = sum / rgb.size();
}
```

## Related APIs

- [Header API list](asc_std_array.md)
