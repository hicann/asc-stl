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

- String arguments require valid non-null pointers. Empty strings are valid. Library assertions check for null pointers. The caller must ensure valid storage and termination.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The search leaves the string unchanged. A successful result points into that string and remains usable only while its storage is valid.

## Example

### SIMT programming: Extract tensor stems from hierarchical labels

Launch a one-dimensional grid covering `count` records, one record per active thread. Each 12-byte slot contains a terminated hierarchical label. The const overload locates the last slash; copy the suffix to a separate output slot. The mutable overload locates the last dot so the extension can be removed from the result string. `["a/b/c.x","idx.bin","name"]` produces `["c","idx","name"]`.

```cpp
#include <asc/std/cstring>

__global__ void extract_tensor_stems(const char* paths, char* stems, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto path = paths + 12 * i;
    const char* slash = asc::std::strrchr(path, '/');
    auto stem = stems + 12 * i;
    asc::std::strcpy(stem, slash == nullptr ? path : slash + 1);
    char* dot = asc::std::strrchr(stem, '.');
    if (dot != nullptr) {
        *dot = '\0';
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
