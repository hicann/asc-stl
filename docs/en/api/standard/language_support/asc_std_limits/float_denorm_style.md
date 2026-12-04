# asc::std::float_denorm_style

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

Header: `<asc/std/limits>`.

`asc::std::float_denorm_style` lists the subnormal representation categories of floating-point types.

Standard semantics reference: [cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits).

## Declaration

```cpp
namespace asc::std {
enum float_denorm_style {
    denorm_indeterminate = -1, denorm_absent = 0, denorm_present = 1
};
}
```

## Constraints

- This is an unscoped enum with the complete set of enumerator definitions; the enumeration constants are in the asc::std namespace.
- numeric_limits reports the representation or rounding characteristics of the queried type; the enumeration values themselves do not change the hardware floating-point state.

## Example

For a single-core launch, `out` must hold at least 6 `int` values. has_denorm describes whether float represents nonzero magnitudes smaller than its smallest positive normal value. The kernel checks the reported mode and compares the two type constants. The next three entries are the codes for indeterminate, absent and present. The last entry confirms that integers report no subnormal representation. Expected output: `[1, 1, -1, 0, 1, 1]`.

```cpp
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_limits_float_denorm_style(__gm__ int* out)
{
    const s::float_denorm_style mode = s::numeric_limits<float>::has_denorm;
    out[0] = mode == s::denorm_present;
    out[1] = s::numeric_limits<float>::denorm_min() < s::numeric_limits<float>::min();
    out[2] = static_cast<int>(s::denorm_indeterminate);
    out[3] = static_cast<int>(s::denorm_absent);
    out[4] = static_cast<int>(s::denorm_present);
    out[5] = s::numeric_limits<int>::has_denorm == s::denorm_absent;
}
```

## Related APIs

- [API list for this header](asc_std_limits.md)
