# 头文件asc/std/cstdlib

本头提供整数商余数、绝对值和仅供 Host 调用的对齐分配函数。

## 使用方式

```cpp
#include <asc/std/cstdlib>
```

[div 的 Kernel 示例](div.md)覆盖 int、long、long long 三种参数类型，并给出零除数由本实现替换为 1 时的结果。

`abs` 在本头中提供 `int`、`long`、`long long` 及适用的浮点重载。参见 [整数示例](labs.md)、[浮点示例](llabs.md) 和 [各重载的执行位置](../../numerics/asc_std_cmath/abs.md)。`aligned_alloc` 的声明仅在 Host 编译时可见。

该头也引入 [size_t](../../language_support/asc_std_cstddef/size_t.md)，用于表示字节数和对齐量。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::abs](abs.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::fabs](fabs.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::fabsf](fabs.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::fabsl](fabs.md) | 函数 | C++17+ | 启用 long double 的 Host | Ascend 950 |
| [asc::std::aligned_alloc](aligned_alloc.md) | 函数 | `C++17+` | 仅 Host | Ascend 950 |
| [asc::std::div](div.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::div_t](div_t.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::div_t::quot](div_t_quot.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::div_t::rem](div_t_rem.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::labs](labs.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ldiv](ldiv.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ldiv_t](ldiv_t.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ldiv_t::quot](ldiv_t_quot.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ldiv_t::rem](ldiv_t_rem.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::llabs](llabs.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::lldiv](lldiv.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::lldiv_t](lldiv_t.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::lldiv_t::quot](lldiv_t_quot.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::lldiv_t::rem](lldiv_t_rem.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
