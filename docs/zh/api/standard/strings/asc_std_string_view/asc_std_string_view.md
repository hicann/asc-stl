# 头文件asc/std/string_view

提供对已有字符序列的非拥有只读视图

## 使用方式

```cpp
#include <asc/std/string_view>
```

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::basic_string_view](basic_string_view.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::basic_string_view::at](basic_string_view_at.md) | 成员函数 | C++17+ | Host（开启异常） | Ascend 950 |
| [asc::std::basic_string_view::copy](basic_string_view_copy.md) | 成员函数 | C++17+ | Host（开启异常） | Ascend 950 |
| [asc::std::basic_string_view::substr](basic_string_view_substr.md) | 成员函数 | C++17+ | Host（开启异常） | Ascend 950 |
| [asc::std::basic_string_view::compare](basic_string_view_compare.md) | 成员函数 | C++17+ | Host（位置重载需开启异常）、AI Core SIMD 和 SIMT（仅完整视图） | Ascend 950 |
| [asc::std::char_traits](char_traits.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::literals::string_view_literals](literals_string_view_literals.md) | 命名空间 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ranges::enable_borrowed_range](ranges_enable_borrowed_range.md) | 变量模板特化 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ranges::enable_view](ranges_enable_view.md) | 变量模板特化 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::string_view](string_view.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::u16string_view](u16string_view.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::u32string_view](u32string_view.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::u8string_view](u8string_view.md) | 类型别名 | C++20+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::wstring_view](wstring_view.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator==`（string_view）](operator_equal.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator!=`（string_view）](operator_not_equal.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator<`（string_view）](operator_less.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator<=`（string_view）](operator_less_equal.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator>`（string_view）](operator_greater.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`asc::std::operator>=`（string_view）](operator_greater_equal.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
