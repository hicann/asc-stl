# asc::std::uintmax_t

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

Include `<asc/std/cinttypes>` or `<asc/std/cstdint>`.

`asc::std::uintmax_t` can represent every value of every standard unsigned integer type on the target. On 950PR its underlying type is `unsigned long`.

## Declaration

The target compiler provides the underlying integer type.

```cpp
namespace asc::std {
using uintmax_t = __UINTMAX_TYPE__;
}
```

## Constraints

uintmax_t is unsigned and its arithmetic wraps modulo one more than its maximum value.

## Example

For a single-core launch, `out` must hold at least 2 `int` values. Unsigned uintmax_t wraps from zero to its maximum when one is subtracted, then back to zero when one is added. Expected output: `[1, 1]`.

```cpp
#include <asc/std/cinttypes>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cinttypes_uintmax_t(__gm__ int* out)
{
    using T = s::uintmax_t;
    const T v = static_cast<T>(0) - static_cast<T>(1);
    out[0] = (v > 0);
    out[1] = (v + 1 == 0);
}
```

## Related APIs

- [API list for this header](asc_std_cinttypes.md)
