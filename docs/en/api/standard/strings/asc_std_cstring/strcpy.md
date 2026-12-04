# asc::std::strcpy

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

`asc::std::strcpy` copies a narrow string terminated by a zero character.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
constexpr char* strcpy(char* destination, const char* source);
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | destination must be writable and accommodate at least strlen(source)+1 bytes, including the terminating null character. |
| `source` | Input | const char* pointing to a readable, null-terminated source string. |

## Return Value

| Return type | Description |
| --- | --- |
| `char *` | Returns the starting pointer of the destination buffer. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The ranges must not overlap. Reserve at least `strlen(source) + 1` characters in the destination, including the terminating null.

## Example

The kernel writes 4 integers to `out` in global memory. The source and destination do not overlap. The destination needs at least two chars for x and its terminator. The return value points to the destination, and the spare third element retains its question mark. Expected output: `[1, 1, 1, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strcpy(__gm__ int* out)
{
    const char src[] = {'x', '\0'};
    char dst[] = {'?', '?', '?'};
    char* result = s::strcpy(dst, src);
    out[0] = result == dst;
    out[1] = dst[0] == 'x';
    out[2] = dst[1] == '\0';
    out[3] = dst[2] == '?';
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
