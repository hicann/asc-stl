# asc::std::lldiv_t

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

`asc::std::lldiv_t` stores the quotient and remainder of `long long` division.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Declaration

```cpp
namespace asc::std {
struct lldiv_t {
    long long quot;
    long long rem;
};
} // namespace asc::std
```

## Constraints

The declaration shows the members when the library supplies its own result structure. A hosted configuration can import the system type. Access both fields by name so the example works with either layout.

## Example

`out` points to global memory with room for 4 `int` values. The function takes two long long values and returns a lldiv_t object. Both quot and rem have type long long. For long long values, −7 divided by 3 has quotient −2 and remainder −1. A zero numerator yields zero in both fields. Expected output: `[-2, -1, 0, 0]`.

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdlib_lldiv_t(__gm__ int* out)
{
    const s::lldiv_t r0 = s::lldiv(-7LL, 3LL);
    const s::lldiv_t r1 = s::lldiv(0LL, 3LL);
    out[0] = static_cast<int>(r0.quot);
    out[1] = static_cast<int>(r0.rem);
    out[2] = static_cast<int>(r1.quot);
    out[3] = static_cast<int>(r1.rem);
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
