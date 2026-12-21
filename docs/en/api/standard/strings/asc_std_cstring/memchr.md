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

- For a nonzero count, library assertions check for non-null pointers. A zero count accesses no elements. The caller must provide valid storage for every access.
- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- value addresses at least count readable bytes. A read-only input returns const void* and a writable input returns void*. A successful result points into that buffer and remains valid only while its storage is valid. A zero count yields no match.

## Example

### SIMT programming: Find a frame marker and normalize the payload

Launch a one-dimensional grid covering `count` records, one record per active thread. A record is eight bytes and `0xFF` introduces its payload. The const overload scans all eight bytes, including zeros. Copy up to four following bytes to a separate output, then use the mutable overload to clear the first carriage return and everything after it. A missing marker produces four zeros. `[7,0,255,5,13,13,9,3]` produces `[5,0,0,0]`.

```cpp
#include <asc/std/cstring>

__global__ void canonicalize_packets(const unsigned char* packets, unsigned char* payloads, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto packet = packets + 8 * i;
    auto payload = payloads + 4 * i;
    asc::std::memset(payload, 0, 4);
    const auto marker = static_cast<const unsigned char*>(asc::std::memchr(packet, 0xff, 8));
    if (marker == nullptr) {
        return;
    }
    const auto available = static_cast<asc::std::size_t>((packet + 8) - (marker + 1));
    const auto copied = available < 4 ? available : 4;
    asc::std::memcpy(payload, marker + 1, copied);
    auto end = static_cast<unsigned char*>(asc::std::memchr(payload, 0x0d, copied));
    if (end != nullptr) {
        asc::std::memset(end, 0, static_cast<asc::std::size_t>(payload + 4 - end));
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
