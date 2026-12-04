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

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The ranges must not overlap. Exactly `count` characters are written. If none of the first `count` source characters is null, the copy has no added terminator.

## Example

The kernel writes 6 integers to `out` in global memory. The destination has room for five chars. A limit of one copies only x without a terminator. A limit of four copies xy and pads the rest of those four positions with zeros. The fifth position is untouched. A zero-count copy preserves the first and last destination characters. Expected output: `[1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strncpy(__gm__ int* out)
{
    const char src[] = {'x', 'y', '\0'};
    char dst[] = {'?', '?', '?', '?', '?'};
    char* result = s::strncpy(dst, src, 1);
    out[0] = result == dst;
    out[1] = dst[0] == 'x' && dst[1] == '?';
    s::strncpy(dst, src, 4);
    out[2] = dst[0] == 'x' && dst[1] == 'y';
    out[3] = dst[2] == '\0' && dst[3] == '\0';
    out[4] = dst[4] == '?';
    s::strncpy(dst, src, 0);
    out[5] = dst[0] == 'x' && dst[4] == '?';
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
