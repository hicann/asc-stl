# asc::std::log2l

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

`asc::std::log2l` is provided by `<asc/std/cmath>`; Host long double base-2 logarithm, the suffix-l alias.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double log2l(long double value) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Input value whose base-2 logarithm is to be computed (dimensionless); the domain is (0, +∞), ±0 returns -inf, and negative values return NaN. |

## Return Value

The return type is determined per prototype (`long double`). Returns the base-2 logarithm.

## Constraints

- Host long double base-2 logarithm, suffix-l alias.

## Example

### Host programming: Compute information content

Generate the operator reference on the Host. Example input [0.25, 0.5, 1] yields approximately [2, 1, -0].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_log2l(const long double* input, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(-asc::std::log2l(x));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(0.25), T(0.5), T(1)};
    const T expected[] = {T(2), T(1), -T(0.0)};
    T output[3];
    calculate_log2l(input, output, 3);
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
