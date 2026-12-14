# asc::std::byte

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

Header: `<asc/std/cstddef>`.

`asc::std::byte` defines a single-byte value type without arithmetic meaning.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
enum class byte : unsigned char {};
}
```

## Constraints

byte is a scoped enumeration with unsigned char as its underlying type. Use bitwise operations or call to_integer explicitly to obtain an integer value.

## Example

### SIMT programming: Decode a pixel flag byte

Each pixel has a raw status byte. Bit 0 marks a valid pixel and bit 1 marks saturation. A thread reads one pixel as `asc::std::byte` and writes 1 only if it is valid and unsaturated. Input `[0x01, 0x03, 0x00, 0x81]` produces `[1, 0, 0, 1]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void decode_pixel_flags(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::byte flags{input[i]};
    const asc::std::byte relevant = flags & asc::std::byte{0x03};
    output[i] = relevant == asc::std::byte{0x01} ? 1 : 0;
}
```

### SIMD programming: Select tiles for copying with a single byte

Launch up to eight cores, one per tile of eight unsigned values. The input and zero-initialized output are separately allocated and 32-byte aligned. The control code interprets `selected` as a bitmap. Only cores with a set bit copy their tile. With three cores and `0x05`, tiles 0 and 2 receive the input values and tile 1 stays zero.

```cpp
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_selected_tiles(__gm__ unsigned* input, __gm__ unsigned* output,
                                              unsigned char selected)
{
    asc_init();
    const unsigned tile = block_idx;
    const asc::std::byte enabled{selected};
    if (tile >= 8 || (enabled & (asc::std::byte{1} << tile)) == asc::std::byte{}) {
        return;
    }
    constexpr unsigned width = 8;
    __ubuf__ unsigned row[width];
    asc_copy_gm2ub(row, input + tile * width, sizeof(row));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * width, row, sizeof(row));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
