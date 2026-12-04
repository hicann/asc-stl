# 头文件asc/std/source_location

提供文件名、函数名、行号和列号等源码位置描述

## 使用方式

```cpp
#include <asc/std/source_location>
```

Kernel 调用与输出见 [source_location](source_location.md)。默认构造的对象把行号置为 0。current 接收两个名称指针和两个无符号整数；这里省去名称，显式记录第 27 行第 3 列。按值复制后，这两个数字保留下来。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::source_location](source_location.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::source_location::column](source_location_column.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::source_location::current](source_location_current.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::source_location::file_name](source_location_file_name.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::source_location::function_name](source_location_function_name.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::source_location::line](source_location_line.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::source_location::source_location](source_location_source_location.md) | 构造函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::source_location::operator=](source_location_operator_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::source_location::~source_location](source_location_destructor_source_location.md) | 析构函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
