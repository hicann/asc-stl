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

- String arguments require valid non-null pointers. Empty strings are valid. Library assertions check for null pointers. The caller must ensure valid storage and termination.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The ranges must not overlap. Reserve at least `strlen(source) + 1` characters in the destination, including the terminating null.

## Example

### SIMT programming: Copy terminated feature names

Launch a one-dimensional grid covering `count` records, one record per active thread. Non-overlapping eight-byte slots hold feature names. Each input slot has a terminator within its eight bytes, so the equal-sized output slot holds the complete name and terminator. `["edge","x",""]` produces the same three strings. Bytes after the terminator are outside the name.

```cpp
#include <asc/std/cstring>

__global__ void copy_feature_names(const char* source, char* names, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto name = source + 8 * i;
    auto destination = names + 8 * i;
    asc::std::strcpy(destination, name);
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
