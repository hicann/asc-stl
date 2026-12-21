# 头文件asc/std/linalg

提供缩放、共轭、转置和共轭转置视图。视图在读取时应用变换，使用期间原始存储必须有效。执行位置取决于元素类型、访问器和所调用的数学函数。

## 使用方式

```cpp
#include <asc/std/linalg>
```

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::linalg::conjugate_transposed](linalg_conjugate_transposed.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated](linalg_conjugated.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated_accessor](linalg_conjugated_accessor.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::access](linalg_conjugated_accessor_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::conjugated_accessor](linalg_conjugated_accessor_conjugated_accessor.md) | 构造函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::data_handle_type](linalg_conjugated_accessor_data_handle_type.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::element_type](linalg_conjugated_accessor_element_type.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::nested_accessor](linalg_conjugated_accessor_nested_accessor.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::offset](linalg_conjugated_accessor_offset.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::offset_policy](linalg_conjugated_accessor_offset_policy.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::reference](linalg_conjugated_accessor_reference.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::layout_transpose](linalg_layout_transpose.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::layout_transpose::mapping](linalg_layout_transpose_mapping.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::layout_transpose::nested_layout_type](linalg_layout_transpose_nested_layout_type.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled](linalg_scaled.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor](linalg_scaled_accessor.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor::access](linalg_scaled_accessor_access.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor::data_handle_type](linalg_scaled_accessor_data_handle_type.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor::element_type](linalg_scaled_accessor_element_type.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor::nested_accessor](linalg_scaled_accessor_nested_accessor.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor::offset](linalg_scaled_accessor_offset.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor::offset_policy](linalg_scaled_accessor_offset_policy.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor::reference](linalg_scaled_accessor_reference.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor::scaled_accessor](linalg_scaled_accessor_scaled_accessor.md) | 构造函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::scaled_accessor::scaling_factor](linalg_scaled_accessor_scaling_factor.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::linalg::transposed](linalg_transposed.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
