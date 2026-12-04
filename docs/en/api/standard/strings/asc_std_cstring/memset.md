# asc::std::memset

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

`asc::std::memset` writes the specified number of bytes with the same byte value.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
void* memset(void* destination, int value, size_t count) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | Writable void* destination with room for at least count bytes. |
| `value` | Input | Byte value written to each byte; converted to unsigned char before being written. |
| `count` | Input | Number of bytes to operate on; not automatically converted according to the type size of the source or destination object. |

## Return Value

| Return type | Description |
| --- | --- |
| `void *` | Returns the starting pointer of the destination buffer. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The destination range must be writable and accommodate count bytes; value is first converted to unsigned char and then written byte by byte.

## Example

The kernel writes 5 integers to `out` in global memory. The fill value is an int. Conversion to an 8-bit unsigned byte turns 0x105 into 5. Only the two middle bytes are written. The second call has length zero and writes nothing. Expected output: `[1, 7, 5, 5, 10]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_memset(__gm__ int* out)
{
    unsigned char bytes[] = {7, 8, 9, 10};
    void* start = s::memset(bytes + 1, 0x105, 2);
    s::memset(bytes, 0, 0);
    out[0] = start == bytes + 1;
    for (int i = 0; i < 4; ++i) {
        out[i + 1] = bytes[i];
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
