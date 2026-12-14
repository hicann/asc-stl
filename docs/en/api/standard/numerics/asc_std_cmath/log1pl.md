# asc::std::log1pl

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

`asc::std::log1pl` is provided by `<asc/std/cmath>`; Host long double log(1+x), the suffix-l alias.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double log1pl(long double value) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Input value for computing ln(1 + x) (dimensionless); the domain is (-1, +∞), -1 returns -inf, values less than -1 return NaN, and precision is preserved for inputs close to 0. |

## Return Value

The return type is determined per prototype (`long double`). Returns the natural logarithm of 1 plus the input, improving precision for inputs close to zero.

## Constraints

- Host long double log(1+x), suffix-l alias.

## Example

### Host programming: Compute log-compressed nonnegative counts

Generate the operator reference on the Host. Example input [0, 0.125, 3] yields approximately [0, 0.11778, 1.3863].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_log1pl(const long double* input, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(asc::std::log1pl(x));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(0), T(0.125), T(3)};
    const T expected[] = {T(0), T(0.11778303565638), T(1.3862943611199)};
    T output[3];
    calculate_log1pl(input, output, 3);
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
