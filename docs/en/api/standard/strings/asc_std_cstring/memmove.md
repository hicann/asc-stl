# asc::std::memmove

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

Header: `<asc/std/cstring>`.

`asc::std::memmove` copies the specified number of bytes between memory regions where overlapping is allowed.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
void* memmove(void* destination, const void* source, size_t count) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | Writable void* destination with room for at least count bytes. |
| `source` | Input | Readable const void* source with at least count bytes available. |
| `count` | Input | Number of bytes to operate on; not automatically converted according to the type size of the source or destination object. |

## Return Value

| Return type | Description |
| --- | --- |
| `void *` | Returns the starting pointer of the destination buffer. |

## Constraints

- For a nonzero count, library assertions check for non-null pointers. A zero count accesses no elements. The caller must provide valid storage for every access.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The source and destination ranges may overlap; both ranges must accommodate count bytes.

## Example

### SIMT programming: Insert or remove a prefix within a slot

Launch a one-dimensional grid covering `count` records, one record per active thread. Each five-byte slot holds a four-byte payload. A `0xAA` prefix is removed by shifting left; an unprefixed record has one spare trailing byte and gains the prefix by shifting right. In both moves, the ranges overlap by three bytes inside one slot. The overall input and output buffers are separate. `[170,1,2,3,4]` becomes `[1,2,3,4,0]`, and `[5,6,7,8,0]` becomes `[170,5,6,7,8]`.

```cpp
#include <asc/std/cstring>

__global__ void toggle_packet_prefix(const unsigned char* packets, unsigned char* normalized, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto input = packets + 5 * i;
    auto slot = normalized + 5 * i;
    asc::std::memcpy(slot, input, 5);
    if (slot[0] == 0xaa) {
        asc::std::memmove(slot, slot + 1, 4);
        slot[4] = 0;
    } else {
        asc::std::memmove(slot + 1, slot, 4);
        slot[0] = 0xaa;
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
