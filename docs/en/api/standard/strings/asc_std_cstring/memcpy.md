# asc::std::memcpy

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

`asc::std::memcpy` copies the specified number of bytes between non-overlapping memory regions.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
template<int = 0> void* memcpy(void* destination, const void* source, size_t count) noexcept;
} // namespace asc::std
```

Device code uses the function template shown above and can call `asc::std::memcpy(dst, src, count)` directly. Hosted builds using GCC 9 or earlier import the system `::memcpy` and use the ordinary function call syntax.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| Unnamed int parameter | Defaults to 0, participates only in template overload ranking, and does not represent the type of the object to copy; the caller usually does not need to provide it. |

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
- Both ranges must be valid and disjoint. Copying continues past zero bytes until `count` bytes have been copied. Use `memmove` when the ranges may overlap.

## Example

The kernel writes 5 integers to `out` in global memory. Copy three bytes from a const void* source into a separate writable buffer, including the embedded zero. The result is the start of the destination. Calling the same template with explicit <> and a count of zero leaves the final destination byte at 4. Expected output: `[1, 6, 0, 9, 4]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_memcpy(__gm__ int* out)
{
    const unsigned char src[] = {6, 0, 9};
    unsigned char dst[] = {1, 2, 3, 4};
    void* result = s::memcpy(dst, src, 3);
    s::memcpy<>(dst + 3, src, 0);
    out[0] = result == dst;
    for (int i = 0; i < 4; ++i) {
        out[i + 1] = dst[i];
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
