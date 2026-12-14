# asc::std::atan2l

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

`asc::std::atan2l` is provided by `<asc/std/cmath>`; it is the Host long double two-argument arc tangent and the suffix-l alias.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double atan2l(long double y, long double x) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `y` | Input | Scalar value controlling this operation; valid values are determined jointly by the declaration and the constraints. |
| `x` | Input | Scalar value controlling this operation; valid values are determined jointly by the declaration and the constraints. |

## Return Value

The return type is determined per prototype (`long double`). Returns the arc tangent whose quadrant is determined from the signs of the two inputs, in radians.

## Constraints

- Host long double two-argument arc tangent; suffix-l alias.

## Example

### Host programming: Compute quadrant-aware phases from I/Q

Generate the operator reference on the Host. Example input [-1, 0, 1] with second inputs [−1, 2, 1] yields approximately [-2.3562, 0, 0.7854].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_atan2l(const long double* input, const long double* reference, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        const T y = reference[i];
        output[i] = static_cast<T>(asc::std::atan2l(x,y));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(-1), T(0), T(1)};
    const T reference[] = {T(-1), T(2), T(1)};
    const T expected[] = {T(-2.3561944901923), T(0), T(0.78539816339745)};
    T output[3];
    calculate_atan2l(input, reference, output, 3);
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
