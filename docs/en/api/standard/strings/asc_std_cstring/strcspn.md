# asc::std::strcspn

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

`asc::std::strcspn` counts the length of the leading characters that do not belong to the given character set.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] constexpr size_t strcspn(const char* value, const char* rejected) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Address of the first byte of the narrow string to scan, null-terminated. |
| `rejected` | Input | Rejected character set, given as a null-terminated narrow string; only leading characters that do not belong to this set count toward the length. |

## Return Value

| Return type | Description |
| --- | --- |
| `size_t` | The number of leading characters in `value` that do not occur in `rejected`. |

## Constraints

- String arguments require valid non-null pointers. Empty strings are valid. Library assertions check for null pointers. The caller must ensure valid storage and termination.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- Both value and rejected are null-terminated strings. The result is the length before the first rejected character, or the full string length if no character is rejected.

## Example

### SIMT programming: Find the end of a label field

Launch a one-dimensional grid covering `count` records, one record per active thread. Each eight-byte slot contains a terminated record. A colon or comma ends the first field. Record the number of initial bytes before the first delimiter, or the entire string length when none is present. `["x:4",",a","depth",""]` produces `[1,0,5,0]`.

```cpp
#include <asc/std/cstring>

__global__ void field_prefix_bytes(const char* records, unsigned* prefix_lengths, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto text = records + 8 * i;
    prefix_lengths[i] = static_cast<unsigned>(asc::std::strcspn(text, ":,"));
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
