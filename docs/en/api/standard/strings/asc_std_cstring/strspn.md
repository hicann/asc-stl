# asc::std::strspn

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

`asc::std::strspn` counts the length of the leading characters that belong to the given character set.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] constexpr size_t strspn(const char* value, const char* accepted) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Address of the first byte of the narrow string to scan, null-terminated. |
| `accepted` | Input | Accepted character set, given as a null-terminated narrow string; only leading characters that belong to this set count toward the length. |

## Return Value

| Return type | Description |
| --- | --- |
| `size_t` | The number of leading characters in `value` that occur in `accepted`. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- Both value and accepted are null-terminated strings. The length counts consecutive characters from the start of value that belong to accepted. Duplicate entries do not enlarge the character set.

## Example

The kernel writes 3 integers to `out` in global memory. Both parameters are null-terminated const char* sequences. The allowed set contains the initial a and b but excludes 3. An empty allowed set cannot match the first character. An empty input has prefix length zero. Expected output: `[2, 0, 0]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strspn(__gm__ int* out)
{
    const char text[] = {'a', 'b', '3', 'a', '\0'};
    const char set[] = {'b', 'a', '\0'};
    const char empty[] = {'\0'};
    out[0] = static_cast<int>(s::strspn(text, set));
    out[1] = static_cast<int>(s::strspn(text, empty));
    out[2] = static_cast<int>(s::strspn(empty, set));
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
