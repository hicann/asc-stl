# asc::std::acos (function template)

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

The Host integer-compatibility overload of `asc::std::acos` promotes the integer to double, computes the arc cosine, and returns double, consistent with the behavior of integer calls to the standard `<cmath>`. Integer arguments on the device side are still computed through the float overload and return float.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
[[nodiscard]] constexpr double acos(Tp value) noexcept;
}
```

Available locations: Host.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Tp` | Numeric type; must satisfy the integer, floating-point, or mixed arithmetic selection conditions in the corresponding prototype. |

The unnamed default int template parameter is used for overload selection; the caller does not need to provide it.

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Integer input; the integers within the valid real domain are -1, 0, and 1. |

## Return Value

The return type is determined per prototype (`double`). Returns the arc cosine; real results lie in [0, π], in radians.

## Constraints

- May only be called on Host.
- Integer must be an integer type (including bool).
- Integer arguments are promoted to double, computed, and returned as double, aligning with the standard `<cmath>` behavior.

## Example

### Host programming: Compute angles from direction cosines

Generate the operator reference on the Host. Example input [-1, 0, 1] yields approximately [3.1416, 1.5708, 0].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_acos_function_template(const double* input, double* output, unsigned count)
{
    using T = double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(asc::std::acos(static_cast<int>(x)));
    }
}

bool verify_example()
{
    using T = double;
    const T input[] = {T(-1), T(0), T(1)};
    const T expected[] = {T(3.1415926535898), T(1.5707963267949), T(0)};
    T output[3];
    calculate_acos_function_template(input, output, 3);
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
