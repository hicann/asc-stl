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

- String arguments require valid non-null pointers. Empty strings are valid. Library assertions check for null pointers. The caller must ensure valid storage and termination.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- value points to a readable, null-terminated sequence of char. The first null ends the scan and is excluded from the size_t length.

## Example

### SIMT programming: Measure label payloads

Launch a one-dimensional grid covering `count` records, one record per active thread. Compute label lengths for subsequent compact storage. Each eight-byte input slot contains its terminator. The returned count excludes that terminator and any trailing padding. `["rgb","","mask"]` produces `[3,0,4]`.

```cpp
#include <asc/std/cstring>

__global__ void measure_tensor_labels(const char* labels, asc::std::size_t* lengths, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto label = labels + 8 * i;
    lengths[i] = asc::std::strlen(label);
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
