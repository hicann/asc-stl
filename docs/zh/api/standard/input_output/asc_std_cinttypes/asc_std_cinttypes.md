# 头文件asc/std/cinttypes

提供最大宽度整数的类型与运算，并提供两个十进制输出格式片段 PRIdMAX 和 PRIuMAX。

## 使用方式

```cpp
#include <asc/std/cinttypes>
```

用 [imaxdiv](imaxdiv.md) 同时取得商与余数，字段定义见 [imaxdiv_t](imaxdiv_t.md)。如果此前没有定义，本头文件提供 [PRIdMAX](pridmax.md) 与 [PRIuMAX](priumax.md)。其他 `PRI` 输出格式和 `SCN` 输入格式若可用，则来自先前包含的系统头。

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
