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

- String arguments require valid non-null pointers. Empty strings are valid. Library assertions check for null pointers. The caller must ensure valid storage and termination.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The search leaves the string unchanged. A successful result points into that string and remains usable only while its storage is valid.

## Example

### SIMT programming: Normalize filter labels

Launch a one-dimensional grid covering `count` records, one record per active thread. Use separate 12-byte input and output slots; each input is terminated. Use the const overload to find `"op:"` and copy its suffix. The mutable overload locates the first `"old"` in the copy so it can be replaced with three characters of equal length. `["op:old","op:new","raw"]` yields `["new","new","raw"]`.

```cpp
#include <asc/std/cstring>

__global__ void normalize_filter_labels(const char* specs, char* filters, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto spec = specs + 12 * i;
    const char* prefix = asc::std::strstr(spec, "op:");
    auto filter = filters + 12 * i;
    asc::std::strcpy(filter, prefix == nullptr ? spec : prefix + 3);
    char* old = asc::std::strstr(filter, "old");
    if (old != nullptr) {
        asc::std::memcpy(old, "new", 3);
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
