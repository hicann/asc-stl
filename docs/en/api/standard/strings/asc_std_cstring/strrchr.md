# asc::std::strrchr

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

`asc::std::strrchr` finds the last occurrence of a target character in a narrow string.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] constexpr const char* strrchr(const char* value, int character);
}
```

```cpp
namespace asc::std {
[[nodiscard]] constexpr char* strrchr(char* value, int character);
}
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | `const char*`. Start of the null-terminated string. |
| `character` | Input | Target character value to find; participates in comparison after conversion to char. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | `char*`. Start of the null-terminated string. |
| `character` | Input | Target character value to find; participates in comparison after conversion to char. |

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

The kernel writes 4 integers to `out` in global memory. The character to find is passed as an int. Writable and read-only strings yield char* and const char* respectively. The last a is at index 2. Searching for the terminator succeeds, and the missing x returns a null pointer. Expected output: `[1, 1, 1, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strrchr(__gm__ int* out)
{
    char text[] = {'a', 'b', 'a', '\0'};
    const char* read = text;
    char* writable = s::strrchr(text, 'a');
    const char* readonly = s::strrchr(read, 'a');
    out[0] = writable == text + 2;
    out[1] = readonly == read + 2;
    out[2] = s::strrchr(read, '\0') == read + 3;
    out[3] = s::strrchr(read, 'x') == nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
