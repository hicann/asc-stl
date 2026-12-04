# asc::std::memchr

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

`asc::std::memchr` finds a target byte within the specified byte range.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] const void* memchr(const void* value, int character, size_t count) noexcept;
}
```

```cpp
namespace asc::std {
[[nodiscard]] void* memchr(void* value, int character, size_t count) noexcept;
}
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | `const void*`. Start of a buffer with at least `count` readable bytes. |
| `character` | Input | Target byte value to find; compared byte by byte after interpretation as unsigned char. |
| `count` | Input | Number of bytes to search, that is, the buffer length, in bytes. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | `void*`. Start of a buffer with at least `count` readable bytes. |
| `character` | Input | Target byte value to find; compared byte by byte after interpretation as unsigned char. |
| `count` | Input | Number of bytes to search, that is, the buffer length, in bytes. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `const void *` | Returns a pointer to the matching position; returns a null pointer when there is no match. |
| Prototype 2 | `void *` | Returns a pointer to the matching position; returns a null pointer when there is no match. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- value addresses at least count readable bytes. A read-only input returns const void* and a writable input returns void*. A successful result points into that buffer and remains valid only while its storage is valid. A zero count yields no match.

## Example

The kernel writes 4 integers to `out` in global memory. The length is measured in bytes and a zero byte can match. A read-only input returns const void*, and a writable input returns void*. The last byte is 0xff. Limiting the search to three bytes excludes it, and a zero-length search examines nothing. Expected output: `[1, 1, 1, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_memchr(__gm__ int* out)
{
    unsigned char bytes[] = {0, 0x80, 0, 0xff};
    const void* input = bytes;
    const void* first = s::memchr(input, 0, 4);
    void* high = s::memchr(bytes, 0xff, 4);
    out[0] = first == bytes;
    out[1] = high == bytes + 3;
    out[2] = s::memchr(input, 0xff, 3) == nullptr;
    out[3] = s::memchr(input, 0, 0) == nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
