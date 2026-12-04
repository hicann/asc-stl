# Header asc/std/ctgmath

## Product Support

The kernel example on this page targets Ascend 950PR.

## Description

`<asc/std/ctgmath>` includes both `<asc/std/cmath>` and `<asc/std/complex>`. The real and complex operations are declared in those two headers. This include path is available in C++17 and C++20.

## Usage

```cpp
#include <asc/std/ctgmath>
```

## Constraints

Both `abs(float)` and `abs(const complex<float>&)` return `float`. The complex overload requires SIMT mode on the device. `norm` returns the squared magnitude and `conj` returns a conjugate of type `complex<float>`.

## Example

Run one SIMT thread with room for seven `int` values at `out` in global memory. For −2, `abs` gives 2 and `norm` gives 4. The squared magnitude of 3+4i is 25. The two `conj` calls give −2+0i and 3−4i. The final slot holds the complex magnitude (5), rounded to an integer. Expected output: `[2, 4, 25, -2, 0, -4, 5]`.

```cpp
#include <asc/std/ctgmath>

namespace s = asc::std;

extern "C" __global__ void example_ctgmath_asc_std_ctgmath(int* out)
{
    const float scalar = -2.0f;
    const s::complex<float> z(3.0f, 4.0f);
    const auto real_conjugate = s::conj(scalar);
    const auto complex_conjugate = s::conj(z);
    out[0] = static_cast<int>(s::abs(scalar));
    out[1] = static_cast<int>(s::norm(scalar));
    out[2] = static_cast<int>(s::norm(z));
    out[3] = static_cast<int>(real_conjugate.real());
    out[4] = static_cast<int>(real_conjugate.imag());
    out[5] = static_cast<int>(complex_conjugate.imag());
    out[6] = static_cast<int>(s::abs(z) + 0.5f);
}
```

## Related APIs

[Real math interfaces](../asc_std_cmath/asc_std_cmath.md), [norm overloads](../asc_std_complex/norm.md), [conj overloads](../asc_std_complex/conj.md), [complex interface list](../asc_std_complex/asc_std_complex.md)
