# 头文件asc/std/version

本头文件提供两种查询。`CANN_ASC_STL_HAS_*` 的值为 0 或 1，可在 `#if` 中判断某项功能能否使用。`CANN_ASC_STL_LIB_*` 以年月表示实现的标准修订，例如 `201907L`；尚未达到该修订时，宏未定义。编译器的 `-std=c++17` 或 `-std=c++20` 选择语言模式。若要查询产品发布日期，请包含 `<asc/version>`，读取格式为 `YYYYMMDD` 的 `CANN_ASC_STL`。

完整名称映射、49项修订、定义条件和未报告原因见[标准库特性修订检测](../../../../guide/std_feature_test.md)。HAS 宏仍为0或1；宿主标准库由其自己的 `__cpp_lib_*` 描述。

## 使用方式

```cpp
#include <asc/std/version>
```

Kernel 调用与输出见 [has_allocate_at_least](has_allocate_at_least.md)。此宏取 1，可使用分配器适配函数。LocalAllocator 从调用者预留的 3 个 int 中借出空间，只提供 allocate(size_t)。请求 2 个元素时，库调用它并返回原指针和请求数量 2。

先包含 `<asc/std/version>`，然后在预处理阶段根据宏选择实现和依赖头。`CANN_ASC_STL_HAS_*` 表示该配置中的子集，`CANN_ASC_STL_LIB_*` 的年月值用于最低修订检查。以实际分块数据验证各路径的输出。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [CANN_ASC_STL_HAS_SOURCE_LOCATION](has_source_location.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_UNREACHABLE](has_unreachable.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_TYPE_IDENTITY](has_type_identity.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_ENDIAN](has_endian.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED](has_is_constant_evaluated.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_CONCEPT_PREDICATES](has_concept_predicates.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_NATIVE_CONCEPTS](has_native_concepts.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_SPAN](has_span.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_TO_ARRAY](has_to_array.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_MDSPAN](has_mdspan.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_SUBMDSPAN](has_submdspan.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_EXPECTED](has_expected.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_OPTIONAL_REFERENCE](has_optional_reference.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_INPLACE_VECTOR](has_inplace_vector.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_PHILOX](has_philox.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST](has_allocate_at_least.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT](has_format_to_n_result.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CANN_ASC_STL_HAS_FORMAT](has_format.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |

[标准特性版本宏 CANN_ASC_STL_LIB_*](feature_test_macros.md)

当前设备编译配置下，18 个能力开关中有两个随语言模式变化。C++17 中 `CANN_ASC_STL_HAS_NATIVE_CONCEPTS` 与 `CANN_ASC_STL_HAS_FORMAT` 均为 0，C++20 中均为 1。其余 16 个开关在这两种模式下均为 1。

- [类型、调用与元组的修订宏](type_revision_macros.md)
- [算法、数值与工具的修订宏](algorithm_revision_macros.md)
- [依赖编译条件的修订宏](conditional_revision_macros.md)

## 修订宏速查

下表按宏名排序。链接指向说明该宏的接口页，其中列出示例的输出位置。

| 公开宏 | 定义时的修订值 |
| --- | --- |
| [CANN_ASC_STL_LIB_addressof_constexpr](conditional_revision_macros.md) | `201603L` |
| [CANN_ASC_STL_LIB_apply](type_revision_macros.md) | `201603L` |
| [CANN_ASC_STL_LIB_as_const](algorithm_revision_macros.md) | `201510L` |
| [CANN_ASC_STL_LIB_bit_cast](conditional_revision_macros.md) | `201806L` |
| [CANN_ASC_STL_LIB_bitops](algorithm_revision_macros.md) | `201907L` |
| [CANN_ASC_STL_LIB_bool_constant](type_revision_macros.md) | `201505L` |
| [CANN_ASC_STL_LIB_bounded_array_traits](type_revision_macros.md) | `201902L` |
| [CANN_ASC_STL_LIB_byte](algorithm_revision_macros.md) | `201603L` |
| [CANN_ASC_STL_LIB_clamp](algorithm_revision_macros.md) | `201603L` |
| [CANN_ASC_STL_LIB_constexpr_numeric](algorithm_revision_macros.md) | `201911L` |
| [CANN_ASC_STL_LIB_endian](algorithm_revision_macros.md) | `201907L` |
| [CANN_ASC_STL_LIB_exchange_function](algorithm_revision_macros.md) | `201304L` |
| [CANN_ASC_STL_LIB_gcd_lcm](algorithm_revision_macros.md) | `201606L` |
| [CANN_ASC_STL_LIB_has_unique_object_representations](conditional_revision_macros.md) | `201606L` |
| [CANN_ASC_STL_LIB_int_pow2](algorithm_revision_macros.md) | `202002L` |
| [CANN_ASC_STL_LIB_integer_comparison_functions](algorithm_revision_macros.md) | `202002L` |
| [CANN_ASC_STL_LIB_integer_sequence](algorithm_revision_macros.md) | `201304L` |
| [CANN_ASC_STL_LIB_integral_constant_callable](type_revision_macros.md) | `201304L` |
| [CANN_ASC_STL_LIB_invoke](type_revision_macros.md) | `201411L` |
| [CANN_ASC_STL_LIB_invoke_r](type_revision_macros.md) | `202106L` |
| [CANN_ASC_STL_LIB_is_aggregate](conditional_revision_macros.md) | `201703L` |
| [CANN_ASC_STL_LIB_is_constant_evaluated](conditional_revision_macros.md) | `201811L` |
| [CANN_ASC_STL_LIB_is_final](conditional_revision_macros.md) | `201402L` |
| [CANN_ASC_STL_LIB_is_invocable](type_revision_macros.md) | `201703L` |
| [CANN_ASC_STL_LIB_is_nothrow_convertible](type_revision_macros.md) | `201806L` |
| [CANN_ASC_STL_LIB_is_null_pointer](type_revision_macros.md) | `201309L` |
| [CANN_ASC_STL_LIB_is_scoped_enum](type_revision_macros.md) | `202011L` |
| [CANN_ASC_STL_LIB_is_swappable](type_revision_macros.md) | `201603L` |
| [CANN_ASC_STL_LIB_launder](conditional_revision_macros.md) | `201606L` |
| [CANN_ASC_STL_LIB_logical_traits](type_revision_macros.md) | `201510L` |
| [CANN_ASC_STL_LIB_make_from_tuple](type_revision_macros.md) | `201606L` |
| [CANN_ASC_STL_LIB_make_reverse_iterator](algorithm_revision_macros.md) | `201402L` |
| [CANN_ASC_STL_LIB_not_fn](type_revision_macros.md) | `201603L` |
| [CANN_ASC_STL_LIB_raw_memory_algorithms](algorithm_revision_macros.md) | `201606L` |
| [CANN_ASC_STL_LIB_remove_cvref](type_revision_macros.md) | `201711L` |
| [CANN_ASC_STL_LIB_robust_nonmodifying_seq_ops](algorithm_revision_macros.md) | `201304L` |
| [CANN_ASC_STL_LIB_sample](algorithm_revision_macros.md) | `201603L` |
| [CANN_ASC_STL_LIB_shift](algorithm_revision_macros.md) | `201806L` |
| [CANN_ASC_STL_LIB_source_location](conditional_revision_macros.md) | `201907L` |
| [CANN_ASC_STL_LIB_ssize](algorithm_revision_macros.md) | `201902L` |
| [CANN_ASC_STL_LIB_to_address](algorithm_revision_macros.md) | `201711L` |
| [CANN_ASC_STL_LIB_to_array](algorithm_revision_macros.md) | `201907L` |
| [CANN_ASC_STL_LIB_to_underlying](algorithm_revision_macros.md) | `202102L` |
| [CANN_ASC_STL_LIB_tuple_element_t](type_revision_macros.md) | `201402L` |
| [CANN_ASC_STL_LIB_tuples_by_type](type_revision_macros.md) | `201304L` |
| [CANN_ASC_STL_LIB_type_identity](type_revision_macros.md) | `201806L` |
| [CANN_ASC_STL_LIB_unreachable](algorithm_revision_macros.md) | `202202L` |
| [CANN_ASC_STL_LIB_unwrap_ref](type_revision_macros.md) | `201811L` |
| [CANN_ASC_STL_LIB_void_t](type_revision_macros.md) | `201411L` |
