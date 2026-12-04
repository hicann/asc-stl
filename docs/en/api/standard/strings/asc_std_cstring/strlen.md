# asc::std::strlen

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

`asc::std::strlen` computes the length of a narrow string up to but not including the terminating zero character.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] constexpr size_t strlen(const char* value);
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Address of the first byte of the narrow string to measure, null-terminated. |

## Return Value

| Return type | Description |
| --- | --- |
| `size_t` | Returns the number of characters before the terminating zero character, excluding the terminating character. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- value points to a readable, null-terminated sequence of char. The first null ends the scan and is excluded from the size_t length.

## Example

The kernel writes 3 integers to `out` in global memory. The const char* must point to a null-terminated sequence. The first null terminator is excluded from the length. Starting at the null itself gives zero, and starting at c gives one. Expected output: `[2, 0, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strlen(__gm__ int* out)
{
    const char text[] = {'a', 'b', '\0', 'c', '\0'};
    out[0] = static_cast<int>(s::strlen(text));
    out[1] = static_cast<int>(s::strlen(text + 2));
    out[2] = static_cast<int>(s::strlen(text + 3));
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
