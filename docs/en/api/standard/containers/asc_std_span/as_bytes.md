# asc::std::as_bytes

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

Header: `<asc/std/span>`.

`asc::std::as_bytes` converts a span to a read-only byte view without owning the storage.

Standard semantics reference: [cppreference `span`](https://en.cppreference.com/w/cpp/header/span).

## Function Prototype

```cpp
namespace asc::std {
template<class T, size_t Extent>
constexpr auto as_bytes(span<T, Extent> value) noexcept
    -> span<const byte, Extent == dynamic_extent ? dynamic_extent : Extent * sizeof(T)>;
}
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The element type of the span; the byte view length is computed from the element count and sizeof(T). |
| `Extent` | The compile-time element count of the span; when it is dynamic_extent, the byte view length is also dynamic. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The source span to convert; its element storage is reinterpreted as read-only bytes (`span<const byte>`), with no element copied. |

## Return Value

| Return type | Description |
| --- | --- |
| `span<const byte, N>` | A byte view of the same storage, with length `value.size_bytes()`. |

## Constraints

The input `value` may have fixed or dynamic extent. In the return type, `N` is `Extent * sizeof(T)` for a fixed extent and `dynamic_extent` otherwise. The underlying storage must stay valid for as long as the byte view is used.The input elements may be mutable or const, but must not be volatile.

## Example

### SIMD programming

Each input row contains a 32-bit descriptor word and an expected XOR checksum. Each core reads the descriptor into a local array and uses as_bytes to XOR its four representation bytes. A vector function fills eight unsigned mask entries with 1 for a match or 0 otherwise. Word 0x04030201 has checksum 4 in either byte order. For rows [0x04030201, 4] and [0x04030201, 0], the first eight outputs are 1 and the following eight are 0.

Launch one vector core per output row and set count to the number of output rows. Use separate, 32-byte-aligned GM input and output buffers.

```cpp
#include <asc/std/span>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_checksum_mask(__ubuf__ unsigned* dst, unsigned value)
{
    unsigned active_count = 8;
    vector_bool mask = asc_update_mask_b32(active_count);
    vector_uint32_t v;
    asc_duplicate_scalar(v, value, mask);
    asc_storealign(dst, v, mask);
}

__global__ __vector__ void verify_tile_headers(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const unsigned descriptor[] = {input[2 * row]};
    const auto bytes = asc::std::as_bytes(asc::std::span(descriptor));
    unsigned checksum = 0;
    for (auto b : bytes) {
        checksum ^= asc::std::to_integer<unsigned>(b);
    }
    __ubuf__ unsigned mask[8];
    fill_checksum_mask(mask, checksum == input[2 * row + 1] ? 1u : 0u);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, mask, sizeof(mask));
    asc_sync();
}
```

### SIMT programming

Each thread counts nonzero bytes in a packed 32-bit flag word through the byte view of a read-only dynamic span. Words 0x0000ff00 and 0x12003456 yield 1 and 3 respectively, independent of byte order.

Use a one-dimensional grid with at least `count` threads. Allocate separate input and output buffers large enough for all records.

```cpp
#include <asc/std/span>

__global__ void count_set_bytes(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::span<const unsigned> word(input + i, 1);
    const auto bytes = asc::std::as_bytes(word);
    unsigned nonzero = 0;
    for (auto b : bytes) {
        nonzero += b != asc::std::byte{0};
    }
    output[i] = nonzero;
}
```

## Related APIs

- [API list for this header](asc_std_span.md)
