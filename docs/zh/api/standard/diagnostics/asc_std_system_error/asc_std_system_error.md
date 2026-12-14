# 头文件asc/std/system_error

提供轻量错误枚举 errc，以及查询一个类型是否已登记为错误码或错误条件的两个类模板。

## 使用方式

```cpp
#include <asc/std/system_error>
```

[定宽字段解析](errc.md) 展示如何逐项上报部分解析与数值越界。两个类型查询示例分别用于[自定义采样错误码](is_error_code_enum.md)与[按错误条件筛选重试项](is_error_condition_enum.md)。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::errc](errc.md) | 枚举 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_error_code_enum](is_error_code_enum.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_error_condition_enum](is_error_condition_enum.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
