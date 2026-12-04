# 头文件asc/std/span

提供对已有连续元素序列的非拥有视图

## 使用方式

```cpp
#include <asc/std/span>
```

Kernel 调用与输出见 [span](span.md)。四个 int 的原生数组可通过数组引用、首指针与个数、首尾指针、首指针与自定义终点或连续范围构造视图。array 的可写和常量形式保留元素访问权限。固定长度和动态长度的 span 可查看同一存储，写入 6 后，readonly[1] 也读到 6。first、last、subspan 可用模板参数或运行时长度；偏移为 4 时只可取空尾段。视图与原始数组须在访问时均有效。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::dynamic_extent](dynamic_extent.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::as_bytes](as_bytes.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::as_writable_bytes](as_writable_bytes.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ranges::enable_borrowed_range](ranges_enable_borrowed_range.md) | 变量模板特化 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::ranges::enable_view](ranges_enable_view.md) | 变量模板特化 | `C++17+` | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span](span.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::element_type](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::value_type](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::size_type](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::difference_type](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::pointer](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::const_pointer](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::reference](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::const_reference](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::iterator](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::reverse_iterator](span_types.md) | 成员类型 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::data](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::front](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::back](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::operator\[\]](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::size](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::size_bytes](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::empty](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::begin](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::end](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::rbegin](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::rend](span_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::first](span_slices.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::last](span_slices.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::subspan](span_slices.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::extent](dynamic_extent.md) | 静态成员常量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::span::operator=](dynamic_extent.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
