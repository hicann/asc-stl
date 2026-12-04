# 头文件asc/std/limits

提供数值类型的最小值、最大值、精度和表示属性

## 使用方式

```cpp
#include <asc/std/limits>
```

按查询类型阅读 [numeric_limits](numeric_limits.md) 的成员表与 Kernel 示例；它同时说明整数、浮点数、未特化类型以及有条件启用的低精度格式。舍入方式和次正规数相关枚举列在下表。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::float_denorm_style](float_denorm_style.md) | 枚举 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::float_round_style](float_round_style.md) | 枚举 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numeric_limits](numeric_limits.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
