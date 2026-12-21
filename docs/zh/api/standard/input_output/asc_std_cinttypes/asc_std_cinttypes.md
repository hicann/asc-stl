# 头文件asc/std/cinttypes

提供最大宽度整数的类型与运算，并提供两个十进制输出格式片段 PRIdMAX 和 PRIuMAX。

## 使用方式

```cpp
#include <asc/std/cinttypes>
```

本头文件仅补充尚未定义的 `PRIdMAX` 和 `PRIuMAX`。其他 `PRI` 和 `SCN` 宏由系统头提供。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [PRIdMAX](pridmax.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [PRIuMAX](priumax.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::imaxabs](imaxabs.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::imaxdiv](imaxdiv.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::imaxdiv_t](imaxdiv_t.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::intmax_t](intmax_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uintmax_t](uintmax_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
