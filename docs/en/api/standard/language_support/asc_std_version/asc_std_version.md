# Header asc/std/version

Use a `CANN_ASC_STL_HAS_*` flag in `#if` to test whether a facility is available (1 or 0). A `CANN_ASC_STL_LIB_*` macro gives the supported standard revision as a year and month, such as `201907L`. It is undefined when the revision is unavailable. The compiler options `-std=c++17` and `-std=c++20` select the language mode. For the product release date, include `<asc/version>` and read `CANN_ASC_STL` in `YYYYMMDD` format.

See [standard library feature revisions](../../../../guide/std_feature_test.md) for all 49 mappings, revision requirements, conditions and withheld features. Host std retains its own __cpp_lib_* vocabulary.

## Usage

```cpp
#include <asc/std/version>
```

See [has_allocate_at_least](has_allocate_at_least.md) for a kernel call and its output. The flag is 1. LocalAllocator borrows space for three int values and only provides allocate(size_t). For a request of two elements the adapter calls that member and returns the original pointer and a count of two.

Include `<asc/std/version>` before selecting implementations and their headers. `CANN_ASC_STL_HAS_*` macros advertise a subset in the active configuration; use the year-month value of `CANN_ASC_STL_LIB_*` for minimum-revision checks. The examples apply these gates to real tile data.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [CANN_ASC_STL_HAS_SOURCE_LOCATION](has_source_location.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_UNREACHABLE](has_unreachable.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_TYPE_IDENTITY](has_type_identity.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_ENDIAN](has_endian.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED](has_is_constant_evaluated.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_CONCEPT_PREDICATES](has_concept_predicates.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_NATIVE_CONCEPTS](has_native_concepts.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_SPAN](has_span.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_TO_ARRAY](has_to_array.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_MDSPAN](has_mdspan.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_SUBMDSPAN](has_submdspan.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_EXPECTED](has_expected.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_OPTIONAL_REFERENCE](has_optional_reference.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_INPLACE_VECTOR](has_inplace_vector.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_PHILOX](has_philox.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST](has_allocate_at_least.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT](has_format_to_n_result.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CANN_ASC_STL_HAS_FORMAT](has_format.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |

[Standard feature revision macros CANN_ASC_STL_LIB_*](feature_test_macros.md)

Two of the 18 capability flags change with the language mode in the current device configuration. Both `CANN_ASC_STL_HAS_NATIVE_CONCEPTS` and `CANN_ASC_STL_HAS_FORMAT` are 0 in C++17 and 1 in C++20. The other 16 flags are 1 in both modes.

- [Type, callable and tuple revision macros](type_revision_macros.md)
- [Algorithm, numeric and utility revision macros](algorithm_revision_macros.md)
- [Conditional revision macros](conditional_revision_macros.md)

## Revision macro index

The links below lead to the entry that identifies the output slot for each macro.

| Public macro | Revision when defined |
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
