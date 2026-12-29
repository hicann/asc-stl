# Header asc/std/version

The 18 subset flags in the API list are defined as `0` or `1`. Standard feature
revision macros use year and month values. The `asc_stl_lib_has_` prefix alone
does not distinguish the two. For example, `asc_stl_lib_has_unique_object_representations`
is defined as `201606L` when supported and is otherwise undefined.

See the [feature inventory](../../../../guide/std_feature_test.md) for revision
values and conditions. The `asc_stl_lib_version` macro in `<asc/version>` gives
the product release date.

## Usage

```cpp
#include <asc/std/version>
```

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc_stl_lib_has_source_location](has_source_location.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_unreachable](has_unreachable.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_type_identity](has_type_identity.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_endian](has_endian.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_is_constant_evaluated](has_is_constant_evaluated.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_concept_predicates](has_concept_predicates.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_native_concepts](has_native_concepts.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_span](has_span.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_to_array](has_to_array.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_mdspan](has_mdspan.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_submdspan](has_submdspan.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_expected](has_expected.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_optional_reference](has_optional_reference.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_inplace_vector](has_inplace_vector.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_philox](has_philox.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_allocate_at_least](has_allocate_at_least.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_format_to_n_result](has_format_to_n_result.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_has_format](has_format.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |

[Standard feature revision macros asc_stl_lib_*](feature_test_macros.md)

Two of the 18 capability flags change with the language mode in the current device configuration. Both `asc_stl_lib_has_native_concepts` and `asc_stl_lib_has_format` are 0 in C++17 and 1 in C++20. The other 16 flags are 1 in both modes.

- [Type, callable and tuple revision macros](type_revision_macros.md)
- [Algorithm, numeric and utility revision macros](algorithm_revision_macros.md)
- [Conditional revision macros](conditional_revision_macros.md)

## Revision macro index

The links below lead to the entry that identifies the output slot for each macro.

| Public macro | Revision when defined |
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
