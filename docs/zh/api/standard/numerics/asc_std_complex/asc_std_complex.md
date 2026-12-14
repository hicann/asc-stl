# 头文件asc/std/complex

提供复数类型、算术运算和复数数学函数

## 使用方式

```cpp
#include <asc/std/complex>
```

[conj](conj.md) 给出匹配滤波中的共轭系数，[polar](polar.md) 将幅相转换为 I/Q，[除法](operator_divide.md) 用激励频谱估计频率响应。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::abs](../asc_std_cmath/abs.md) | 函数 | C++17+ | Host、AI Core SIMT编程（复数重载） | Ascend 950 |
| [asc::std::acos（函数）](../asc_std_cmath/acos.md) | 函数 | C++17+ | 见各成员或重载说明 | Ascend 950 |
| [asc::std::acosh](../asc_std_cmath/acosh.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::asin](../asc_std_cmath/asin.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::asinh](../asc_std_cmath/asinh.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::atan](../asc_std_cmath/atan.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::atanh](../asc_std_cmath/atanh.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::cos](../asc_std_cmath/cos.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::cosh](../asc_std_cmath/cosh.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::exp](../asc_std_cmath/exp.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::literals::complex_literals::operator""if](literals_complex_literals_operator__if.md) | 函数 | `C++17+` | Host | Ascend 950 |
| [asc::std::log](../asc_std_cmath/log.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::log10](../asc_std_cmath/log10.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::pow](../asc_std_cmath/pow.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::sin](../asc_std_cmath/sin.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::sinh](../asc_std_cmath/sinh.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::sqrt](../asc_std_cmath/sqrt.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::tan](../asc_std_cmath/tan.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::tanh](../asc_std_cmath/tanh.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::arg](arg.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex](complex.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex::complex](complex_complex.md) | 构造函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex::imag](complex_imag.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex::`operator*=`](complex_operator_multiply_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex::`operator+=`](complex_operator_plus_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex::`operator-=`](complex_operator_minus_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex::`operator/=`](complex_operator_divide_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex::`operator=`](complex_operator_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex::real](complex_real.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::complex::value_type](complex_value_type.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::conj](conj.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::imag](imag.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::norm](norm.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator*`](operator_dereference.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator+`](operator_plus.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator-`（complex重载）（函数模板）](operator_minus.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator/`](operator_divide.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::polar](polar.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::proj](proj.md) | 函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::real](real.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator==`（complex）](operator_equal.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator!=`（complex）](operator_not_equal.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
