# asc::std::strstr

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

`asc::std::strstr` finds the first occurrence of a substring.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] constexpr const char* strstr(const char* value, const char* needle) noexcept;
}
```

```cpp
namespace asc::std {
[[nodiscard]] constexpr char* strstr(char* value, const char* needle) noexcept;
}
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | `const char*`. Start of the null-terminated string. |
| `needle` | Input | Substring to find, given as a null-terminated narrow string; returns value directly when it is an empty string. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | `char*`. Start of the null-terminated string. |
| `needle` | Input | Substring to find, given as a null-terminated narrow string; returns value directly when it is an empty string. |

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

The kernel writes 4 integers to `out` in global memory. Both input overloads find ba at index one, returning char* for the writable input and const char* for the read-only input. An empty needle matches at the start, and a missing nonempty needle gives a null pointer. Expected output: `[1, 1, 1, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strstr(__gm__ int* out)
{
    char text[] = {'a', 'b', 'a', 'b', '\0'};
    const char* read = text;
    const char needle[] = {'b', 'a', '\0'};
    const char empty[] = {'\0'};
    const char missing[] = {'x', '\0'};
    char* p = s::strstr(text, needle);
    const char* q = s::strstr(read, needle);
    out[0] = p == text + 1;
    out[1] = q == read + 1;
    out[2] = s::strstr(read, empty) == read;
    out[3] = s::strstr(read, missing) == nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
