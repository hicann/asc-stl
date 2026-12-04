# ULLONG_MAX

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

Header: `<asc/std/climits>`.

`ULLONG_MAX` is the inclusive upper bound of the integer type `unsigned long long` on this target.

Standard semantics reference: [cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits).

## Declaration

Use `ULLONG_MAX` without parentheses. On 950PR the expression has type `unsigned long long`.

## Constraints

Converting an integer to an unsigned type reduces it modulo the number of values that type can represent. Converting one past its maximum back to that type gives zero.

## Example

`out` points to global memory with room for 2 `int` values. ULLONG_MAX is the maximum of unsigned long long. Converting −1 to that unsigned type gives the same value. Adding one and converting back gives zero, so both checks write 1. Expected output in order: `[1, 1]`.

```cpp
#include <asc/std/climits>

extern "C" __global__ __vector__ void example_ullong_max(__gm__ int* out)
{
    using T = unsigned long long;
    const T largest = ULLONG_MAX;
    out[0] = largest == static_cast<T>(-1);
    out[1] = static_cast<T>(largest + 1u) == 0;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
