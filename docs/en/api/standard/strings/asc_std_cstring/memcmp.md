# asc::std::memcmp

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

`asc::std::memcmp` compares two memory regions byte by byte.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] int memcmp(const void* left, const void* right, size_t count) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | Address of the first byte of the left byte buffer to compare; the readable range contains at least count bytes. |
| `right` | Input | Address of the first byte of the right byte buffer to compare; the readable range contains at least count bytes. |
| `count` | Input | Number of bytes to compare; both buffers must be readable for at least this length. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Returns a comparison result less than, equal to, or greater than zero, indicating that the left sequence is less than, equal to, or greater than the right sequence, respectively. |

## Constraints

- For a nonzero count, library assertions check for non-null pointers. A zero count accesses no elements. The caller must provide valid storage for every access.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- Both ranges are compared as unsigned bytes. Readable ranges may coincide or overlap. The first difference determines the sign. A zero count compares equal.

## Example

### SIMT programming: Compare three-byte sort keys

Launch a one-dimensional grid covering `count` records, one record per active thread. Each record holds two three-byte binary keys. Compare exactly three bytes and normalize the sign to −1, 0 or 1. `[1,0,128]` compares greater than `[1,0,127]`: comparison continues through zero and treats 128 as an unsigned byte. Equal keys yield 0.

```cpp
#include <asc/std/cstring>

__global__ void compare_binary_keys(const unsigned char* key_pairs, int* ordering, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto left = key_pairs + 6 * i;
    const int order = asc::std::memcmp(left, left + 3, 3);
    ordering[i] = (order > 0) - (order < 0);
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
