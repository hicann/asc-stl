# asc::std::strncat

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

`asc::std::strncat` appends at most the specified number of narrow characters.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
constexpr char* strncat(char* destination, const char* source, size_t count) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Input/Output | char* pointing to a writable, null-terminated string. Reserve space beyond its initial contents for the characters actually appended and one terminating null. |
| `source` | Input | const char* pointing to readable source characters. Supply a terminating null within the readable range or at least count readable characters. |
| `count` | Input | Maximum number of source characters, of type size_t. |

## Return Value

| Return type | Description |
| --- | --- |
| `char *` | Returns the starting pointer of the destination buffer. |

## Constraints

- The destination must point to a writable terminated string even for a zero count. Library assertions check the destination and, for a nonzero count, the source.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The ranges must not overlap. The count bounds only the characters appended from the source. The destination must also hold its original contents and the new terminating null.

## Example

### SIMT programming: Append a fixed-width field to a label

Launch a one-dimensional grid covering `count` records, one record per active thread. Each codec field provides exactly three readable bytes and may lack a terminator. Initialize the destination to `"T:"`, append up to three characters, then terminate. A six-byte output slot fits the longest result. The three-byte input fields `RGB`, `{'Y', '\0', '?'}` and `F16` produce the labels `T:RGB`, `T:Y` and `T:F16`, respectively.

```cpp
#include <asc/std/cstring>

__global__ void append_codec_field(const char* codecs, char* labels, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto field = codecs + 3 * i;
    auto label = labels + 6 * i;
    asc::std::strcpy(label, "T:");
    asc::std::strncat(label, field, 3);
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
