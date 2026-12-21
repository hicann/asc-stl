# 头文件asc/std/numbers

提供圆周率、自然常数等标准数学常量

## 使用方式

```cpp
#include <asc/std/numbers>
```

命名常量为 `double`，变量模板仅接受 `float`。Ascend 950 AI Core 上的运行时双精度乘法受编译器限制。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::e_v](e_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::egamma_v](egamma_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::inv_pi_v](inv_pi_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::inv_sqrt3_v](inv_sqrt3_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::inv_sqrtpi_v](inv_sqrtpi_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ln10_v](ln10_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ln2_v](ln2_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::log10e_v](log10e_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::log2e_v](log2e_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::e](numbers_e.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::e_v](numbers_e_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::egamma](numbers_egamma.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::egamma_v](numbers_egamma_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::inv_pi](numbers_inv_pi.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::inv_pi_v](numbers_inv_pi_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::inv_sqrt3](numbers_inv_sqrt3.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::inv_sqrt3_v](numbers_inv_sqrt3_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::inv_sqrtpi](numbers_inv_sqrtpi.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::inv_sqrtpi_v](numbers_inv_sqrtpi_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::ln10](numbers_ln10.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::ln10_v](numbers_ln10_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::ln2](numbers_ln2.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::ln2_v](numbers_ln2_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::log10e](numbers_log10e.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::log10e_v](numbers_log10e_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::log2e](numbers_log2e.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::log2e_v](numbers_log2e_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::phi](numbers_phi.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::phi_v](numbers_phi_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::pi](numbers_pi.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::pi_v](numbers_pi_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::sqrt2](numbers_sqrt2.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::sqrt2_v](numbers_sqrt2_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numbers::sqrt3](numbers_sqrt3.md) | 变量 | C++17+ | Host；AI Core SIMD/SIMT 编译期常量 | Ascend 950 |
| [asc::std::numbers::sqrt3_v](numbers_sqrt3_v.md) | 变量模板 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::phi_v](phi_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::pi_v](pi_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::sqrt2_v](sqrt2_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::sqrt3_v](sqrt3_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
