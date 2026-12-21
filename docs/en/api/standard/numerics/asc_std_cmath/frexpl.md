# asc::std::frexpl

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

`asc::std::frexpl` is provided by `<asc/std/cmath>`; it is the Host long double significand/exponent decomposition and the suffix-l alias.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double frexpl(long double value, int* exponent) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Input value (dimensionless) to be decomposed into a normalized significand and exponent. |
| `exponent` | Output | Output parameter; the function writes the binary exponent to the object pointed to by this pointer, which must be valid (pointing to a writable `int`). |

## Return Value

The return type is determined per prototype (`long double`). Returns the significand and writes the binary exponent; the absolute value of the significand of a non-zero finite value lies in [0.5, 1).

## Constraints

- The output pointer must refer to writable storage. Host assertions diagnose null output pointers.
- Host long double significand/exponent decomposition; suffix-l alias.

## Example

### Host programming: Compute block-floating mantissas

Generate the operator reference on the Host. Example input [-8, 0, 6] yields approximately [-0.5, 0, 0.75].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_frexpl(const long double* input, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        int exponent;
        output[i] = static_cast<T>(asc::std::frexpl(x,&exponent));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(-8), T(0), T(6)};
    const T expected[] = {T(-0.5), T(0), T(0.75)};
    T output[3];
    calculate_frexpl(input, output, 3);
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
