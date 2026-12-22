# asc::std::as_writable_bytes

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

`asc::std::as_writable_bytes` converts a writable span to a writable byte view without owning the storage.

Standard semantics reference: [cppreference `span`](https://en.cppreference.com/w/cpp/header/span).

## Function Prototype

```cpp
namespace asc::std {
template<class T, size_t Extent>
constexpr auto as_writable_bytes(span<T, Extent> value) noexcept
    -> span<byte, Extent == dynamic_extent ? dynamic_extent : Extent * sizeof(T)>;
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
| `value` | Input | The source span to convert; its element storage is reinterpreted as writable bytes (`span<byte>`), and writing through the byte view modifies the source elements. |

## Return Value

| Return type | Description |
| --- | --- |
| `span<byte, N>` | A byte view of the same storage, with length `value.size_bytes()`. |

## Constraints

The input `value` may have fixed or dynamic extent. In the return type, `N` is `Extent * sizeof(T)` for a fixed extent and `dynamic_extent` otherwise. The underlying storage must stay valid for as long as the byte view is used. This function does not participate in overload resolution for `const` or `volatile` elements.

## Example

### SIMD programming

Each core reads a padding value in [0, 255], writes it to all four bytes of a local unsigned object through a writable byte view, then broadcasts the resulting word over eight output elements. For inputs [0x7f, 0], the first row repeats 0x7f7f7f7f and the second is zero. The byte view refers to a local object in control code.

Launch one vector core per output row and set count to the number of output rows. Use separate, 32-byte-aligned GM input and output buffers.

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_padding(__ubuf__ unsigned* dst, unsigned value)
{
    unsigned active_count = 8;
    vector_bool mask = asc_update_mask_b32(active_count);
    vector_uint32_t v;
    asc_duplicate_scalar(v, value, mask);
    asc_storealign(dst, v, mask);
}

__global__ __vector__ void make_byte_padding(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    unsigned pattern[] = {0};
    const asc::std::span<unsigned, 1> word(pattern);
    auto bytes = asc::std::as_writable_bytes(word);
    const auto pad = static_cast<asc::std::byte>(input[row]);
    for (auto& b : bytes) {
        b = pad;
    }
    __ubuf__ unsigned staging[8];
    fill_padding(staging, pattern[0]);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, staging, sizeof(staging));
    asc_sync();
}
```

### SIMT programming

Each thread expands the four flag bytes of one packed word into byte masks. It copies the input word to its output slot, views that slot through a dynamic span, converts the span into a writable byte view, and replaces each nonzero byte with 0xff. Input [0x12003400, 0x00000001] yields [0xff00ff00, 0x000000ff].

Use a one-dimensional grid with at least `count` threads. Allocate separate input and output buffers large enough for all records.

```cpp
#include <asc/std/span>

__global__ void expand_flag_bytes(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = input[i];
    const asc::std::span<unsigned> word(output + i, 1);
    auto bytes = asc::std::as_writable_bytes(word);
    for (auto& b : bytes) {
        if (b != asc::std::byte{0}) {
            b = asc::std::byte{0xff};
        }
    }
}
```

### Read-only elements (expected compile failure)

For const elements, as_writable_bytes rejects the request for writable access to the object representation.

```cpp
#include <asc/std/span>

__global__ __vector__ void rejected_const_bytes(__gm__ unsigned* output)
{
    const unsigned value[] = {7};
    auto bytes = asc::std::as_writable_bytes(asc::std::span(value));
    output[0] = bytes.size();
}
```

## Related APIs

- [API list for this header](asc_std_span.md)
