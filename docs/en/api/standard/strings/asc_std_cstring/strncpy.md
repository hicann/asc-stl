# asc::std::strncpy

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

`asc::std::strncpy` copies a narrow string with the specified width and pads according to the standard rule.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
constexpr char* strncpy(char* destination, const char* source, size_t count);
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | destination must be writable and accommodate at least count characters. Zeroes are padded when the source is shorter; no terminating null character is appended when the source length reaches count. |
| `source` | Input | const char* pointing to readable source characters. Supply a terminating null within the readable range or at least count readable characters. |
| `count` | Input | Maximum number of source characters, of type size_t. |

## Return Value

| Return type | Description |
| --- | --- |
| `char *` | Returns the starting pointer of the destination buffer. |

## Constraints

- For a nonzero count, library assertions check for non-null pointers. A zero count accesses no elements. The caller must provide valid storage for every access.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The ranges must not overlap. Exactly `count` characters are written. If none of the first `count` source characters is null, the copy has no added terminator.

## Example

### SIMT programming: Encode four-byte label fields

Launch a one-dimensional grid covering `count` records, one record per active thread. Inputs are terminated eight-byte slots, and outputs are separate fixed four-byte fields. Short names are zero-padded. Longer names fill the field with their first four bytes and may leave it unterminated. `"AB"`, `"depth"` and `""` yield `{A,B,0,0}`, `{d,e,p,t}` and `{0,0,0,0}`. Consumers read four bytes.

```cpp
#include <asc/std/cstring>

__global__ void pack_fixed_labels(const char* names, char* fields, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto name = names + 8 * i;
    asc::std::strncpy(fields + 4 * i, name, 4);
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
