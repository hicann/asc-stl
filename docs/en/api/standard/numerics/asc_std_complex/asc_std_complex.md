# Header asc/std/complex

Provides the complex number type, arithmetic operations, and complex math functions.

## Usage

```cpp
#include <asc/std/complex>
```

See [conj](conj.md) for matched-filter coefficients, [polar](polar.md) for magnitude and phase conversion to I/Q, and [division](operator_divide.md) for frequency-response estimation.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::abs](../asc_std_cmath/abs.md) | Function | C++17+ | Host, AI Core SIMT programming (complex overloads) | Ascend 950 |
| [asc::std::acos (function)](../asc_std_cmath/acos.md) | Function | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::std::acosh](../asc_std_cmath/acosh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::asin](../asc_std_cmath/asin.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::asinh](../asc_std_cmath/asinh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atan](../asc_std_cmath/atan.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atanh](../asc_std_cmath/atanh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::cos](../asc_std_cmath/cos.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::cosh](../asc_std_cmath/cosh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::exp](../asc_std_cmath/exp.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::complex_literals::operator""if](literals_complex_literals_operator__if.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::log](../asc_std_cmath/log.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::log10](../asc_std_cmath/log10.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::pow](../asc_std_cmath/pow.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::sin](../asc_std_cmath/sin.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::sinh](../asc_std_cmath/sinh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::sqrt](../asc_std_cmath/sqrt.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::tan](../asc_std_cmath/tan.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::tanh](../asc_std_cmath/tanh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::arg](arg.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex](complex.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex::complex](complex_complex.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex::imag](complex_imag.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex::`operator*=`](complex_operator_multiply_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex::`operator+=`](complex_operator_plus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex::`operator-=`](complex_operator_minus_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex::`operator/=`](complex_operator_divide_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex::`operator=`](complex_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex::real](complex_real.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::complex::value_type](complex_value_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::conj](conj.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::imag](imag.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::norm](norm.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator*`](operator_dereference.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator+`](operator_plus.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator-` (complex overload) (function template)](operator_minus.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator/`](operator_divide.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::polar](polar.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::proj](proj.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::real](real.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator==` (complex)](operator_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator!=` (complex)](operator_not_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
