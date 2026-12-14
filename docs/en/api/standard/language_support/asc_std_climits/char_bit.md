# CHAR_BIT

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

Header: `<asc/std/climits>`.

`CHAR_BIT` is the number of bits in one C++ byte. sizeof(char) is always one, and this target has eight bits per byte.

Standard semantics reference: [cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits).

## Declaration

Use `CHAR_BIT` without parentheses. On 950PR the expression has type `int`.

## Constraints

`sizeof` counts bytes. Multiply `sizeof(T)` by `CHAR_BIT` to get the number of bits.

## Example

### SIMT programming: Unpack a mask

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Unpack a mask to one 0 or 1 per position, least-significant bit first within each byte. `packed` holds at least `ceil(count / CHAR_BIT)` bytes and `active` holds `count` entries. With `CHAR_BIT == 8` on 950PR, `[0x85, 0x02]` and `count = 10` produce `[1,0,1,0,0,0,0,1,0,1]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void unpack_mask_bits(const unsigned char* packed, unsigned* active, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto byte = packed[i / CHAR_BIT];
    active[i] = (byte >> (i % CHAR_BIT)) & 1u;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
