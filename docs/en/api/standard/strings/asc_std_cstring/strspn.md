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

- String arguments require valid non-null pointers. Empty strings are valid. Library assertions check for null pointers. The caller must ensure valid storage and termination.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- Both value and accepted are null-terminated strings. The length counts consecutive characters from the start of value that belong to accepted. Duplicate entries do not enlarge the character set.

## Example

### SIMT programming: Count leading whitespace to skip

Launch a one-dimensional grid covering `count` records, one record per active thread. Before parsing a label, count its initial spaces and tabs. Each label occupies a terminated eight-byte slot. Two spaces and one tab before `"X"` give 3. A leading `"X"` and an empty string give 0; three spaces give 3.

```cpp
#include <asc/std/cstring>

__global__ void count_padding_prefix(const char* labels, unsigned* skip_bytes, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto label = labels + 8 * i;
    skip_bytes[i] = static_cast<unsigned>(asc::std::strspn(label, " \t"));
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
