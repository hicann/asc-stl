# asc::std::tgammal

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

`asc::std::tgammal` is provided by `<asc/std/cmath>`; the Host long double Γ(x), with the suffix l as an alias.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double tgammal(long double value) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Input value (dimensionless) for which the Gamma function is to be computed; non-positive integers (including ±0) are poles, returning ±inf or NaN according to the sign. |

## Return Value

The return type is determined per prototype (`long double`). Returns the Gamma function value.

## Constraints

- Keeps the mathematical domain and pointer validity requirements in the Parameters section; available locations and language conditions are determined per prototype.

## Example

### Host programming: Compute normalization terms for Gamma densities

Generate the operator reference on the Host. Example input [1, 2, 5] yields approximately [1, 1, 24].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_tgammal(const long double* input, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(asc::std::tgammal(x));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(1), T(2), T(5)};
    const T expected[] = {T(1), T(1), T(24)};
    T output[3];
    calculate_tgammal(input, output, 3);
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
