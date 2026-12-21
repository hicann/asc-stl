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

- String arguments require valid non-null pointers. Empty strings are valid. Library assertions check for null pointers. The caller must ensure valid storage and termination.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The search leaves the string unchanged. A successful result points into that string and remains usable only while its storage is valid.

## Example

### SIMT programming: Extract the first axis name

Launch a one-dimensional grid covering `count` records, one record per active thread. Each eight-byte input slot contains a terminated axis description. The const overload locates a colon or semicolon and skips the prefix. After copying to a separate output slot, use the mutable overload to terminate the first axis at a comma or slash. `["n:w,h","x","a;b"]` yields `["w","x","b"]`.

```cpp
#include <asc/std/cstring>

__global__ void split_axis_pair(const char* records, char* axes, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto record = records + 8 * i;
    const char* start = asc::std::strpbrk(record, ":;");
    auto axis = axes + 8 * i;
    asc::std::strcpy(axis, start == nullptr ? record : start + 1);
    char* end = asc::std::strpbrk(axis, ",/");
    if (end != nullptr) {
        *end = '\0';
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
