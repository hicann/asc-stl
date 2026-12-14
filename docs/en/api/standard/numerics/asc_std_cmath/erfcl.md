# asc::std::erfcl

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

`asc::std::erfcl` is provided by `<asc/std/cmath>`; it is the Host long double complementary error function and the suffix-l alias.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double erfcl(long double value) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Input value (dimensionless) of the complementary error function erfc(x) = 1 - erf(x); for large arguments it is more accurate than computing with 1 - erf(x). |

## Return Value

The return type is determined per prototype (`long double`). Returns the complementary error function value.

## Constraints

- Host long double complementary error function; suffix-l alias.

## Example

### Host programming: Compute upper Gaussian tail probabilities

Generate the operator reference on the Host. Example input [-1, 0, 2] yields approximately [0.84134, 0.5, 0.02275].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_erfcl(const long double* input, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(T(0.5)*asc::std::erfcl(x*T(0.7071067811865475244)));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(-1), T(0), T(2)};
    const T expected[] = {T(0.84134474606854), T(0.5), T(0.022750131948179)};
    T output[3];
    calculate_erfcl(input, output, 3);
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
