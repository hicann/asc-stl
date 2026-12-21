# Header asc/std/linalg

Provides scaled, conjugated, transposed and conjugate-transposed views. Transformations apply on access. Keep the underlying storage alive while using a view. Execution support depends on the element type, accessor and math functions.

## Usage

```cpp
#include <asc/std/linalg>
```

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::linalg::conjugate_transposed](linalg_conjugate_transposed.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated](linalg_conjugated.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated_accessor](linalg_conjugated_accessor.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::access](linalg_conjugated_accessor_access.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::conjugated_accessor](linalg_conjugated_accessor_conjugated_accessor.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::data_handle_type](linalg_conjugated_accessor_data_handle_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::element_type](linalg_conjugated_accessor_element_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::nested_accessor](linalg_conjugated_accessor_nested_accessor.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::offset](linalg_conjugated_accessor_offset.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::offset_policy](linalg_conjugated_accessor_offset_policy.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::conjugated_accessor::reference](linalg_conjugated_accessor_reference.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::layout_transpose](linalg_layout_transpose.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::layout_transpose::mapping](linalg_layout_transpose_mapping.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::layout_transpose::nested_layout_type](linalg_layout_transpose_nested_layout_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled](linalg_scaled.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor](linalg_scaled_accessor.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor::access](linalg_scaled_accessor_access.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor::data_handle_type](linalg_scaled_accessor_data_handle_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor::element_type](linalg_scaled_accessor_element_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor::nested_accessor](linalg_scaled_accessor_nested_accessor.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor::offset](linalg_scaled_accessor_offset.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor::offset_policy](linalg_scaled_accessor_offset_policy.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor::reference](linalg_scaled_accessor_reference.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor::scaled_accessor](linalg_scaled_accessor_scaled_accessor.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::scaled_accessor::scaling_factor](linalg_scaled_accessor_scaling_factor.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::linalg::transposed](linalg_transposed.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
