# FP_LLOGBNAN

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

Header: `<asc/std/cmath>`.

`FP_LLOGBNAN` is a compatibility numeric macro; the current header does not provide an llogb function.

The Host math library supplies this macro. The CANN 9.2.2 device headers for 950PR do not define it.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Declaration

The concrete integer value of the macro is defined by the math implementation. Use the macro name to identify the corresponding NaN exponent result; do not rely on a fixed numeric value.

```cpp
#include <asc/std/cmath>

constexpr auto nan_exponent = FP_LLOGBNAN;
```

## Constraints

- This macro is provided as a compatibility numeric constant; it must not be taken to imply that the header also declares an llogb function.

- Availability and the exact value depend on the Host math library. Check for the macro before use.
- The macro value is LONG_MIN or LONG_MAX, as determined by the current math implementation.

## Example

### Host programming: Compute exponent status masks for exceptional magnitudes

Generate the operator reference on the Host. Example input [NaN, 0.5, 8] yields approximately [-32, -1, 3].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_fp_llogbnan(const float* input, float* output, unsigned count)
{
    using T = float;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        const bool exceptional = asc::std::isnan(x);
        const long exponent_code = exceptional ? FP_LLOGBNAN : asc::std::ilogb(x);
        output[i] = static_cast<T>(exponent_code == FP_LLOGBNAN ? T(-32) : static_cast<T>(exponent_code));
    }
}

bool verify_example()
{
    using T = float;
    const T input[] = {std::numeric_limits<T>::quiet_NaN(), T(0.5), T(8)};
    const T expected[] = {T(-32), T(-1), T(3)};
    T output[3];
    calculate_fp_llogbnan(input, output, 3);
    for (unsigned i = 0; i < 3; ++i) {
        if (!(asc::std::abs(output[i] - expected[i]) <= T(1e-6))) {
            return false;
        }
    }
    return true;
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
