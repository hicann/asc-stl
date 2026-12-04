# asc::std::int64_t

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

`asc::std::int64_t` is an exactly 64-bit signed integer ranging from `-9223372036854775808` to `9223372036854775807`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This type is imported from the platform stdint.h, preserving its width and signedness properties.

```cpp
namespace asc::std {
using ::int64_t;
}
```

## Constraints

The platform must provide an integer type exactly 64 bits wide. The minimum-width alternative, `int_least64_t`, may be wider.

## Example

The kernel writes 3 integers to `out` in global memory. int64_t is an exactly 64-bit signed integer type. Multiply the size in bytes by CHAR_BIT to recover the width in bits. The minimum is negative, and adding the maximum to it gives −1. Expected output: `[64, 1, 1]`.

```cpp
#include <asc/std/cstdint>
#include <asc/std/climits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_int64_t(__gm__ int* out)
{
    using T = s::int64_t;
    constexpr T low = INT64_MIN;
    constexpr T high = INT64_MAX;
    out[0] = sizeof(T) * CHAR_BIT;
    out[1] = low < 0;
    out[2] = low + high == -1;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
