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

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The strings must not overlap. The destination must hold the characters of both strings plus the terminating null.

## Example

The kernel writes 4 integers to `out` in global memory. The five-char writable destination initially holds a, and the read-only source holds bc. Appending gives abc followed by a terminator, leaving the fifth slot unchanged. The returned pointer is the start of dst. Expected output: `[1, 1, 1, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strcat(__gm__ int* out)
{
    char dst[5] = {'a', '\0', '?', '?', '?'};
    const char src[] = {'b', 'c', '\0'};
    char* result = s::strcat(dst, src);
    out[0] = result == dst;
    out[1] = dst[0] == 'a' && dst[1] == 'b';
    out[2] = dst[2] == 'c' && dst[3] == '\0';
    out[3] = dst[4] == '?';
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
