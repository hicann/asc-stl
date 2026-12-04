# asc::std::strpbrk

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

`asc::std::strpbrk` finds the first character that belongs to the given character set.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] constexpr const char* strpbrk(const char* value, const char* accepted) noexcept;
}
```

```cpp
namespace asc::std {
[[nodiscard]] constexpr char* strpbrk(char* value, const char* accepted) noexcept;
}
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | `const char*`. Start of the null-terminated string. |
| `accepted` | Input | Accepted character set, given as a null-terminated narrow string; a hit on any character in it counts as a successful find. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | `char*`. Start of the null-terminated string. |
| `accepted` | Input | Accepted character set, given as a null-terminated narrow string; a hit on any character in it counts as a successful find. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `const char *` | Returns a pointer to the matching position; returns a null pointer when there is no match. |
| Prototype 2 | `char *` | Returns a pointer to the matching position; returns a null pointer when there is no match. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The search leaves the string unchanged. A successful result points into that string and remains usable only while its storage is valid.

## Example

The kernel writes 3 integers to `out` in global memory. Find the earliest character in the input that belongs to the set. The set lists c before b, but b occurs first in the input. Both overloads preserve input constness. An empty set has no match. Expected output: `[1, 1, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strpbrk(__gm__ int* out)
{
    char text[] = {'a', 'b', 'c', '\0'};
    const char* read = text;
    const char any[] = {'c', 'b', '\0'};
    const char empty[] = {'\0'};
    char* p = s::strpbrk(text, any);
    const char* q = s::strpbrk(read, any);
    out[0] = p == text + 1;
    out[1] = q == read + 1;
    out[2] = s::strpbrk(read, empty) == nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
