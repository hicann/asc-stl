# SIZE_MAX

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

Header: `<asc/std/cstdint>`.

`SIZE_MAX` is an integer constant expression for the maximum representable value of `size_t`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This macro is provided by the platform header; the public header preserves its spelling and value and does not introduce an alternative macro name.

```cpp
#include <asc/std/cstdint>
```

## Constraints

When computing a buffer size, `count * sizeof(T)` exceeds the range of `size_t` if `count > SIZE_MAX / sizeof(T)`.

## Example

The kernel writes 2 integers to `out` in global memory. The macro SIZE_MAX supplies the upper bound for size_t. This is the largest unsigned size_t value. Converting −1 to size_t gives the same value, and adding one to the maximum wraps to zero. Expected output: `[1, 1]`.

```cpp
#include <asc/std/cstdint>
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_size_max(__gm__ int* out)
{
    constexpr s::size_t high = SIZE_MAX;
    out[0] = high == static_cast<s::size_t>(-1);
    out[1] = static_cast<s::size_t>(high + 1u) == 0;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
