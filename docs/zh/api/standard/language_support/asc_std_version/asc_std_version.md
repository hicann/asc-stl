# 头文件asc/std/version

下表中的 18 个能力开关用 `0` 或 `1` 表示接口子集是否可用。标准特性修订宏使用年月值，不能只凭 `asc_stl_lib_has_` 前缀判断宏的含义。例如，`asc_stl_lib_has_unique_object_representations` 在支持该特性时定义为 `201606L`，否则未定义。

各项修订值和定义条件见[标准库特性修订检测](../../../../guide/std_feature_test.md)。产品发布日期由 `<asc/version>` 中的 `asc_stl_lib_version` 提供。

## 使用方式

```cpp
#include <asc/std/version>
```

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc_stl_lib_has_source_location](has_source_location.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_unreachable](has_unreachable.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_type_identity](has_type_identity.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_endian](has_endian.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_is_constant_evaluated](has_is_constant_evaluated.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_concept_predicates](has_concept_predicates.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_native_concepts](has_native_concepts.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_span](has_span.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_to_array](has_to_array.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_mdspan](has_mdspan.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_submdspan](has_submdspan.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_expected](has_expected.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_optional_reference](has_optional_reference.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_inplace_vector](has_inplace_vector.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_philox](has_philox.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_allocate_at_least](has_allocate_at_least.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_format_to_n_result](has_format_to_n_result.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc_stl_lib_has_format](has_format.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |

[标准特性版本宏 asc_stl_lib_*](feature_test_macros.md)

当前设备编译配置下，18 个能力开关中有两个随语言模式变化。C++17 中 `asc_stl_lib_has_native_concepts` 与 `asc_stl_lib_has_format` 均为 0，C++20 中均为 1。其余 16 个开关在这两种模式下均为 1。

- [类型、调用与元组的修订宏](type_revision_macros.md)
- [算法、数值与工具的修订宏](algorithm_revision_macros.md)
- [依赖编译条件的修订宏](conditional_revision_macros.md)

## 修订宏速查

下表按宏名排序。链接指向说明该宏的接口页，其中列出示例的输出位置。

| 公开宏 | 定义时的修订值 |
| --- | --- |
| [asc_stl_lib_addressof_constexpr](conditional_revision_macros.md) | `201603L` |
| [asc_stl_lib_apply](type_revision_macros.md) | `201603L` |
| [asc_stl_lib_as_const](algorithm_revision_macros.md) | `201510L` |
| [asc_stl_lib_bit_cast](conditional_revision_macros.md) | `201806L` |
| [asc_stl_lib_bitops](algorithm_revision_macros.md) | `201907L` |
| [asc_stl_lib_bool_constant](type_revision_macros.md) | `201505L` |
| [asc_stl_lib_bounded_array_traits](type_revision_macros.md) | `201902L` |
| [asc_stl_lib_byte](algorithm_revision_macros.md) | `201603L` |
| [asc_stl_lib_clamp](algorithm_revision_macros.md) | `201603L` |
| [asc_stl_lib_constexpr_numeric](algorithm_revision_macros.md) | `201911L` |
| [asc_stl_lib_endian](algorithm_revision_macros.md) | `201907L` |
| [asc_stl_lib_exchange_function](algorithm_revision_macros.md) | `201304L` |
| [asc_stl_lib_gcd_lcm](algorithm_revision_macros.md) | `201606L` |
| [asc_stl_lib_has_unique_object_representations](conditional_revision_macros.md) | `201606L` |
| [asc_stl_lib_int_pow2](algorithm_revision_macros.md) | `202002L` |
| [asc_stl_lib_integer_comparison_functions](algorithm_revision_macros.md) | `202002L` |
| [asc_stl_lib_integer_sequence](algorithm_revision_macros.md) | `201304L` |
| [asc_stl_lib_integral_constant_callable](type_revision_macros.md) | `201304L` |
| [asc_stl_lib_invoke](type_revision_macros.md) | `201411L` |
| [asc_stl_lib_invoke_r](type_revision_macros.md) | `202106L` |
| [asc_stl_lib_is_aggregate](conditional_revision_macros.md) | `201703L` |
| [asc_stl_lib_is_constant_evaluated](conditional_revision_macros.md) | `201811L` |
| [asc_stl_lib_is_final](conditional_revision_macros.md) | `201402L` |
| [asc_stl_lib_is_invocable](type_revision_macros.md) | `201703L` |
| [asc_stl_lib_is_nothrow_convertible](type_revision_macros.md) | `201806L` |
| [asc_stl_lib_is_null_pointer](type_revision_macros.md) | `201309L` |
| [asc_stl_lib_is_scoped_enum](type_revision_macros.md) | `202011L` |
| [asc_stl_lib_is_swappable](type_revision_macros.md) | `201603L` |
| [asc_stl_lib_launder](conditional_revision_macros.md) | `201606L` |
| [asc_stl_lib_logical_traits](type_revision_macros.md) | `201510L` |
| [asc_stl_lib_make_from_tuple](type_revision_macros.md) | `201606L` |
| [asc_stl_lib_make_reverse_iterator](algorithm_revision_macros.md) | `201402L` |
| [asc_stl_lib_not_fn](type_revision_macros.md) | `201603L` |
| [asc_stl_lib_raw_memory_algorithms](algorithm_revision_macros.md) | `201606L` |
| [asc_stl_lib_remove_cvref](type_revision_macros.md) | `201711L` |
| [asc_stl_lib_robust_nonmodifying_seq_ops](algorithm_revision_macros.md) | `201304L` |
| [asc_stl_lib_sample](algorithm_revision_macros.md) | `201603L` |
| [asc_stl_lib_shift](algorithm_revision_macros.md) | `201806L` |
| [asc_stl_lib_source_location](conditional_revision_macros.md) | `201907L` |
| [asc_stl_lib_ssize](algorithm_revision_macros.md) | `201902L` |
| [asc_stl_lib_to_address](algorithm_revision_macros.md) | `201711L` |
| [asc_stl_lib_to_array](algorithm_revision_macros.md) | `201907L` |
| [asc_stl_lib_to_underlying](algorithm_revision_macros.md) | `202102L` |
| [asc_stl_lib_tuple_element_t](type_revision_macros.md) | `201402L` |
| [asc_stl_lib_tuples_by_type](type_revision_macros.md) | `201304L` |
| [asc_stl_lib_type_identity](type_revision_macros.md) | `201806L` |
| [asc_stl_lib_unreachable](algorithm_revision_macros.md) | `202202L` |
| [asc_stl_lib_unwrap_ref](type_revision_macros.md) | `201811L` |
| [asc_stl_lib_void_t](type_revision_macros.md) | `201411L` |
