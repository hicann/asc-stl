# 头文件asc/std/charconv

提供不依赖区域设置的字符序列与数值转换

## 使用方式

```cpp
#include <asc/std/charconv>
```

当前仅支持整数与字符区间之间的转换。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::chars_format](chars_format.md) | 枚举 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::errc](errc.md) | 枚举 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::from_chars（函数）](from_chars_function.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::from_chars（函数模板）](from_chars_function_template.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::from_chars_result](from_chars_result.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::from_chars_result::operator bool](from_chars_result_operator_bool.md) | 转换函数 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::to_chars（函数）](to_chars_function.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::to_chars（函数模板）](to_chars_function_template.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::to_chars_result](to_chars_result.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::to_chars_result::operator bool](to_chars_result_operator_bool.md) | 转换函数 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::to_chars_result::`operator!=`](to_chars_result_operator_not_equal.md) | 非成员友元函数 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::to_chars_result::`operator==`](to_chars_result_operator_equal.md) | 非成员友元函数 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
