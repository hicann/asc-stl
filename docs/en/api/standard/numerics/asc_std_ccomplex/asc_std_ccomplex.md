# Header asc/std/ccomplex

## Product Support

The kernel example on this page targets Ascend 950PR.

## Description

In C++17 and C++20, this header includes `<asc/std/complex>`. The complex type, its members and its operators come from that header.

## Usage

```cpp
#include <asc/std/ccomplex>
```

## Constraints

The implementation supports `asc::std::complex<float>`. Each component is a `float`, and an omitted component is initialized to zero. See the individual operations for their supported device modes.

## Example

Run on one AI Core with room for eight `int` values at `out` in global memory. Construction with no arguments gives 0+0i. One float gives −2+0i. Two floats specify the real and imaginary parts of 3+4i. Its conjugate is 3−4i and their product is 25+0i. Multiplying by the scalar 2 on either side gives 6+8i. The final two slots read the real and imaginary components respectively. Expected output: `[1, -2, 0, -4, 25, 0, 6, 8]`.

```cpp
#include <asc/std/ccomplex>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ccomplex_asc_std_ccomplex(__gm__ int* out)
{
    using Complex = s::complex<float>;
    const Complex origin{};
    const Complex real_only(-2.0f);
    const Complex z(3.0f, 4.0f);
    const Complex conjugate = s::conj(z);
    const Complex product = z * conjugate;
    out[0] = origin.real() == 0.0f && origin.imag() == 0.0f;
    out[1] = static_cast<int>(real_only.real());
    out[2] = static_cast<int>(real_only.imag());
    out[3] = static_cast<int>(conjugate.imag());
    out[4] = static_cast<int>(product.real());
    out[5] = static_cast<int>(product.imag());
    out[6] = static_cast<int>((z * 2.0f).real());
    out[7] = static_cast<int>((2.0f * z).imag());
}
```

## Related APIs

[Construction](../asc_std_complex/complex_complex.md), [conjugation](../asc_std_complex/conj.md), [multiplication overloads](../asc_std_complex/operator_dereference.md), [complete interface list](../asc_std_complex/asc_std_complex.md)
