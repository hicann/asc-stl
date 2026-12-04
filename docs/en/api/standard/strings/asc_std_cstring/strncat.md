# asc::std::strncat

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

`asc::std::strncat` appends at most the specified number of narrow characters.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
constexpr char* strncat(char* destination, const char* source, size_t count) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Input/Output | char* pointing to a writable, null-terminated string. Reserve space beyond its initial contents for the characters actually appended and one terminating null. |
| `source` | Input | const char* pointing to readable source characters. Supply a terminating null within the readable range or at least count readable characters. |
| `count` | Input | Maximum number of source characters, of type size_t. |

## Return Value

| Return type | Description |
| --- | --- |
| `char *` | Returns the starting pointer of the destination buffer. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The ranges must not overlap. The count bounds only the characters appended from the source. The destination must also hold its original contents and the new terminating null.

## Example

The kernel writes 5 integers to `out` in global memory. The five-char writable destination initially holds a, and the read-only source holds bc. A limit of one appends b and a terminator. A limit of zero preserves the existing string and the sentinel beyond it. The returned pointer is the start of dst. The final source contains two readable characters x and y with no terminator. The limit is exactly two, and the last destination slot holds the appended null. Expected output: `[1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strncat(__gm__ int* out)
{
    char dst[5] = {'a', '\0', '?', '?', '?'};
    const char src[] = {'b', 'c', '\0'};
    char* result = s::strncat(dst, src, 1);
    out[0] = result == dst;
    out[1] = dst[0] == 'a' && dst[1] == 'b';
    out[2] = dst[2] == '\0';
    s::strncat(dst, src, 0);
    out[3] = dst[2] == '\0' && dst[3] == '?';
    const char raw[] = {'x', 'y'};
    s::strncat(dst, raw, 2);
    out[4] = dst[2] == 'x' && dst[3] == 'y' && dst[4] == '\0';
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
