# asc::std::hypotl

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

`asc::std::hypotl` is provided by `<asc/std/cmath>`; it is the Host long double two-argument/three-argument hypotenuse and the suffix-l alias.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double hypotl(long double x, long double y) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

### Prototype 2

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double hypotl(
    long double x, long double y, long double z) noexcept;
}
```

Available locations: Host. The long double related overloads require Host to have support for this type enabled.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `x` | Input | Scalar value controlling this operation; valid values are determined jointly by the declaration and the constraints. |
| `y` | Input | Scalar value controlling this operation; valid values are determined jointly by the declaration and the constraints. |
| `z` | Input | Scalar value controlling this operation; valid values are determined jointly by the declaration and the constraints. |

## Return Value

The return type is determined per prototype (`long double`). Returns the square root of the sum of the squares of the inputs.

## Constraints

- Maintains the mathematical domain and pointer validity requirements in the parameters description; availability and language conditions are determined per prototype.

## Example

### Host programming: Compute two-dimensional gradient magnitudes

Generate the operator reference on the Host. Example input [0, 3, 4] with second inputs [−1, 2, 1] yields approximately [1, 3.6056, 4.1231].

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_hypotl(const long double* input, const long double* reference, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        const T y = reference[i];
        output[i] = static_cast<T>(asc::std::hypotl(x,y));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(0), T(3), T(4)};
    const T reference[] = {T(-1), T(2), T(1)};
    const T expected[] = {T(1), T(3.605551275464), T(4.1231056256177)};
    T output[3];
    calculate_hypotl(input, reference, output, 3);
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
