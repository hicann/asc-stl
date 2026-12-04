# asc::std::size_t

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

Include `<asc/std/cstring>`.

`asc::std::size_t` is the unsigned result type of sizeof. The count passed to memcpy, memmove and memset is in bytes. The count returned by strlen excludes the terminating null.

## Declaration

```cpp
namespace asc::std {
using size_t = decltype(sizeof(0));
}
```

## Constraints

Check representability before converting wider or signed values. The underlying integer type depends on the target.

## Example

The kernel writes 3 integers to `out` in global memory. The three chars are a, b and a terminator. Store both the total byte count and the string length in size_t. Copying only the latter leaves the last destination character unchanged. Expected output: `[3, 2, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_size_t(__gm__ int* out)
{
    const char src[] = {'a', 'b', '\0'};
    char dst[] = {'?', '?', '?'};
    const s::size_t bytes = sizeof(src);
    const s::size_t length = s::strlen(src);
    s::memcpy(dst, src, length);
    out[0] = static_cast<int>(bytes);
    out[1] = static_cast<int>(length);
    out[2] = dst[0] == 'a' && dst[1] == 'b' && dst[2] == '?';
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
