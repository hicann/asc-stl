# 头文件asc/std/numbers

提供圆周率、自然常数等标准数学常量

## 使用方式

```cpp
#include <asc/std/numbers>
```

13 个数学常量各包含三项声明。每个常量都有一个独立取整的双精度命名对象，以及位于 `asc::std` 和 `asc::std::numbers` 的两个单精度变量模板。两种语言模式 C++17、C++20 均支持这些声明。单精度模板只接受 `float`。950 的 AI Core 可在编译期读取命名 double 并写出整数结果；设备运行时 FP64 乘法受编译器限制。 [公开声明](../../../../../../include/asc/std/numbers) · [常量精度核对](../../../../../../test/cases/asc/std/numbers/constants.pass.cpp)

[pi_v](pi_v.md) 展示相位单位换算，[ln2](numbers_ln2.md) 将熵从比特换成奈特，[inv_sqrt3](numbers_inv_sqrt3.md) 则将均匀噪声的半宽换算为标准差。各页给出按索引取样和连续向量块两种数据布局。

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
