# 头文件asc/std/format

提供类型安全的格式字符串解析和格式化功能

## 使用方式

```cpp
#include <asc/std/format>
```

[format_to](format_to.md) 返回实际结束指针，可继续追加字符。[format_to_n](format_to_n.md) 限制每条记录的写入长度，[formatted_size](formatted_size.md) 可预先计算完整容量。C++17 可独立使用[有界写入结果类型](format_to_n_result.md)，带类型格式串的调用从 C++20 起提供。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::basic_format_string](basic_format_string.md) | 类模板 | C++20+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::format_string](format_string.md) | 别名模板 | C++20+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::format_to](format_to.md) | 函数模板 | C++20+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::format_to_n](format_to_n.md) | 函数模板 | C++20+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::format_to_n_result](format_to_n_result.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::formatted_size](formatted_size.md) | 函数模板 | C++20+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
