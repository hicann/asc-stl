# asc::std::source_location::line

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

Header: `<asc/std/source_location>`.

`asc::std::source_location::line` returns the line of the source location.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

Member of: [`asc::std::source_location`](source_location.md).

```cpp
[[nodiscard]] constexpr uint_least32_t line() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `uint_least32_t` | Returns the line of the source location. |

## Constraints

A default-constructed location returns zero. The third argument to `current` sets the line number. If omitted, a compiler with a line-number builtin records the line of the call.

## Example

### SIMT · Identify the source line for a histogram clipping rule

Input counts are nonnegative. Each row produces a count and a diagnostic line. `[4, 255, 300]` gives counts `[4, 255, 255]` and lines `[0, 0, L]`, where `L` is the line defining `upper_limit`. Cover `count` records with a one-dimensional grid and use separate buffers.

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void trace_clipped_bins(const int* values, unsigned* bins, unsigned* lines, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto upper_limit = asc::std::source_location::current();
    const bool clipped = values[i] > 255;
    bins[i] = static_cast<unsigned>(clipped ? 255 : values[i]);
    lines[i] = clipped ? upper_limit.line() : 0;
}
```

### SIMD · Write diagnostics for a tile outside its input range

Each vector core validates one eight-element tile and transfers a 32-byte record containing the tile index, width, total input length and diagnostic line. The final four words are zero. Allocate `32 × count` bytes at a 32-byte-aligned address and launch `count` cores. For 12 elements in two scheduled tiles the first four words are `[0, 8, 12, 0]` and `[1, 8, 12, L]`, where `L` identifies the range-check marker.

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void emit_tile_range(__gm__ unsigned* records, unsigned elements, unsigned count)
{
    asc_init();
    const auto tile = static_cast<unsigned>(block_idx);
    if (tile >= count) {
        return;
    }
    constexpr auto range_check = asc::std::source_location::current();
    __ubuf__ unsigned entry[8];
    entry[0] = tile;
    entry[1] = 8;
    entry[2] = elements;
    entry[3] = tile >= elements / 8 ? range_check.line() : 0;
    for (unsigned j = 4; j < 8; ++j) {
        entry[j] = 0;
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(records + 8 * static_cast<asc::std::size_t>(tile), entry, sizeof(entry));
    asc_sync();
}
```

## Related APIs

- [`asc::std::source_location`](source_location.md)
- [API list for this header](asc_std_source_location.md)
