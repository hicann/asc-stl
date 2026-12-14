# asc::std::expm1l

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

`asc::std::expm1l` is provided by `<asc/std/cmath>`; it is the Host long double e^x-1 and the suffix-l alias.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double expm1l(long double value) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Exponent value (dimensionless) for computing e^x - 1; effective precision is retained even when the input is close to 0. |

## Return Value

The return type is determined per prototype (`long double`). Returns e raised to the input power minus 1, improving accuracy near zero.

## Constraints

- Host long double e^x-1; suffix-l alias.

## Example

### Host programming: Compute relative gains from small log increments

Generate the operator reference on the Host. Example input [-0.125, 0, 0.25] yields approximately [-0.1175, 0, 0.28403].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_expm1l(const long double* input, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(asc::std::expm1l(x));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(-0.125), T(0), T(0.25)};
    const T expected[] = {T(-0.1175030974154), T(0), T(0.28402541668774)};
    T output[3];
    calculate_expm1l(input, output, 3);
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
