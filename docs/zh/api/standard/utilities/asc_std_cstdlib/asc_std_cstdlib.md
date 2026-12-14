# 头文件asc/std/cstdlib

本头提供整数商余数、绝对值和仅供 Host 调用的对齐分配函数。

## 使用方式

```cpp
#include <asc/std/cstdlib>
```

[div](div.md) 用商、余数定位像素，[fabs](fabs.md) 按浮点残差生成掩码。Host 侧可用 [aligned_alloc](aligned_alloc.md) 准备对齐的分块缓冲区。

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
