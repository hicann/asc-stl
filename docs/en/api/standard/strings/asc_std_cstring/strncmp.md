# asc::std::strncmp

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

`asc::std::strncmp` compares at most the specified number of narrow characters.

Standard semantics reference: [cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] constexpr int strncmp(const char* left, const char* right, size_t count);
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | Address of the first byte of the left narrow string to compare, null-terminated; at most the first count characters are compared. |
| `right` | Input | Address of the first byte of the right narrow string to compare, null-terminated; at most the first count characters are compared. |
| `count` | Input | Maximum number of characters to compare. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Returns a comparison result less than, equal to, or greater than zero, indicating that the left sequence is less than, equal to, or greater than the right sequence, respectively. |

## Constraints

- Use plain pointers on the Host side and in AI Core SIMT programming.
- In AI Core SIMD programming, use plain pointers in the local or generic address space.
- At most count characters are compared, stopping early at a null character. An unterminated input needs at least count readable characters. A zero count returns 0.

## Example

The kernel writes 4 integers to `out` in global memory. The two const char* inputs point to ab and ac. Their second characters determine the order, so check only the sign of the result. A limit of one or zero characters hides the differing position. Expected output: `[1, 1, 0, 0]`.

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strncmp(__gm__ int* out)
{
    const char a[] = {'a', 'b', '\0'};
    const char b[] = {'a', 'c', '\0'};
    out[0] = s::strncmp(a, b, 2) < 0;
    out[1] = s::strncmp(b, a, 2) > 0;
    out[2] = s::strncmp(a, b, 1);
    out[3] = s::strncmp(a, b, 0);
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
