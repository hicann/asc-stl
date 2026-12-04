# asc::std::memmove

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

`asc::std::memmove` copies the specified number of bytes between memory regions where overlapping is allowed.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
void* memmove(void* destination, const void* source, size_t count) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | Writable void* destination with room for at least count bytes. |
| `source` | Input | Readable const void* source with at least count bytes available. |
| `count` | Input | Number of bytes to operate on; not automatically converted according to the type size of the source or destination object. |

## Return Value

| Return type | Description |
| --- | --- |
| `void *` | Returns the starting pointer of the destination buffer. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- The source and destination ranges may overlap; both ranges must accommodate count bytes.

## Example

The kernel writes 9 integers to `out` in global memory. The four-byte array contains both source and destination. First shift three bytes one position right, returning b+1, then shift them left. Both copies overlap and each preserves the source bytes as they were at the start of that call. A zero-length move returns the destination. Moving the entire range onto itself also preserves the data. Expected output: `[1, 1, 2, 3, 1, 2, 3, 1, 1]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_memmove(__gm__ int* out)
{
    unsigned char b[] = {1, 2, 3, 4};
    void* shifted = s::memmove(b + 1, b, 3);
    out[0] = shifted == b + 1;
    out[1] = b[1]; out[2] = b[2]; out[3] = b[3];
    s::memmove(b, b + 1, 3);
    out[4] = b[0]; out[5] = b[1]; out[6] = b[2];
    void* untouched = s::memmove(b, b + 1, 0);
    out[7] = untouched == b && b[0] == 1;
    out[8] = s::memmove(b, b, sizeof(b)) == b && b[3] == 3;
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
