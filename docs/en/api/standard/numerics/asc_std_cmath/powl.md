# asc::std::powl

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

`asc::std::powl` is provided by `<asc/std/cmath>`; Host long double power, the suffix-l alias.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double powl(long double base, long double exponent) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `base` | Input | Scalar value controlling this operation; the valid values are determined jointly by the declaration and the constraints. |
| `exponent` | Input | Scalar value controlling this operation; the valid values are determined jointly by the declaration and the constraints. |

## Return Value

The return type is determined per prototype (`long double`). Returns the base raised to the exponent.

## Constraints

- Host long double power, suffix-l alias.

## Example

### Host programming: Compute power-law correction of nonnegative amplitudes

Generate the operator reference on the Host. Example input [0, 0.5, 2] yields approximately [0, 0.25, 4].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_powl(const long double* input, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(asc::std::powl(x,T(2)));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(0), T(0.5), T(2)};
    const T expected[] = {T(0), T(0.25), T(4)};
    T output[3];
    calculate_powl(input, output, 3);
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
