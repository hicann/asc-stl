# asc::std::bitset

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

Header: `<asc/std/bitset>`.

`asc::std::bitset` stores a fixed number of bits inside the object and provides queries and bit operations.

Standard semantics reference: [cppreference `bitset`](https://en.cppreference.com/w/cpp/header/bitset).

## Declaration

```cpp
namespace asc::std {
template<size_t Size> class bitset;
} // namespace asc::std
```

## Constraints

- Default construction and construction from unsigned long long are supported.
- `operator[]` performs no bounds checking.
- Provides the full set of set, reset, flip, bitwise operations, shifts, state checks, counting, and capacity queries.

Host-only builds with exceptions support positional [`set`](bitset_set_position.md), [`reset`](bitset_reset_position.md), [`flip`](bitset_flip_position.md) and [`test`](bitset_test.md). Device code retains indexing and whole-set operations.

## Example

### SIMT

Each thread reads two unsigned words per row and uses the low eight bits, with bit zero representing channel zero. Count the channels that can be dispatched. Rows (15,6), (255,255), (0,1) yield [2, 8, 0].

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>

__global__ void channels_bitset(const unsigned* input, unsigned* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    Channels selected = requested & available;
    output[row] = static_cast<unsigned>(selected.count());
}
```

### SIMD

Each core intersects requested and available eight-channel masks and broadcasts the dispatchable count to eight consumer shards. (15,6), (255,255), (0,1) yield eight copies of 2, 8 and 0 respectively. Use 32-byte-aligned output.

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void write_counts(__ubuf__ unsigned* dst, unsigned active)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_uint32_t value;
    asc_duplicate_scalar(value, active, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void broadcast_channel_count(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    Channels selected = requested & available;
    __ubuf__ unsigned counts[8];
    write_counts(counts, static_cast<unsigned>(selected.count()));
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, counts, sizeof(counts));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_bitset.md)
