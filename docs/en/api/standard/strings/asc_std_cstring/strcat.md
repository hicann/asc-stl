# asc::std::strcat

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

`asc::std::strcat` appends a narrow string to the end of the destination string.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
constexpr char* strcat(char* destination, const char* source) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Input/Output | destination must already contain the terminating null character on entry; the capacity must be at least the original destination length + strlen(source) + 1. |
| `source` | Input | const char* pointing to a readable, null-terminated source string. |

## Return Value

| Return type | Description |
| --- | --- |
| `char *` | Returns the starting pointer of the destination buffer. |

## Constraints

- String arguments require valid non-null pointers. Empty strings are valid. Library assertions check for null pointers. The caller must ensure valid storage and termination.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The strings must not overlap. The destination must hold the characters of both strings plus the terminating null.

## Example

### SIMT programming: Build typed channel labels

Launch a one-dimensional grid covering `count` records, one record per active thread. Each six-byte input slot contains a terminated channel name of at most five characters. A ten-byte output slot has room for that name, the three-character suffix and the terminator. Copy the name to establish a terminated destination, then append `:U8`. `["Y","RGB",""]` becomes `["Y:U8","RGB:U8",":U8"]`. Source and destination do not overlap.

```cpp
#include <asc/std/cstring>

__global__ void add_layout_suffix(const char* names, char* tagged, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto name = names + 6 * i;
    auto label = tagged + 10 * i;
    asc::std::strcpy(label, name);
    asc::std::strcat(label, ":U8");
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
