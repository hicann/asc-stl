# asc::std::lldiv_t::rem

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

Header: `<asc/std/cstdlib>`.

`asc::std::lldiv_t::rem` stores the remainder of the integer division result.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Declaration

Member of: [`asc::std::lldiv_t`](lldiv_t.md).

```cpp
long long rem;
```

## Constraints

Access the field by name. A nonzero remainder has the numerator’s sign.

## Example

`out` points to global memory with room for 3 `int` values. The function takes two long long values and returns a lldiv_t object. Both quot and rem have type long long. A nonzero remainder has the numerator’s sign. The remainders of 7/−3 and −7/3 are 1 and −1, respectively, and exact division has remainder zero. Expected output: `[1, -1, 0]`.

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdlib_lldiv_t_rem(__gm__ int* out)
{
    const s::lldiv_t r0 = s::lldiv(7LL, -3LL);
    const s::lldiv_t r1 = s::lldiv(-7LL, 3LL);
    const s::lldiv_t r2 = s::lldiv(6LL, 3LL);
    out[0] = static_cast<int>(r0.rem);
    out[1] = static_cast<int>(r1.rem);
    out[2] = static_cast<int>(r2.rem);
}
```

## Related APIs

- [`asc::std::lldiv_t`](lldiv_t.md)
- [API list for this header](asc_std_cstdlib.md)
