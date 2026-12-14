# Type, callable and tuple revision macros

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Each macro reports the standard revision implemented for one feature. Compare its year and month with the minimum revision your code requires.

## Declaration

These macros take no arguments. A defined macro expands to a long integer constant with an L suffix.

| Output index | Public macro | Revision | Feature header | What it covers |
| --- | --- | --- | --- | --- |
| 0 | `CANN_ASC_STL_LIB_apply` | `201603L` | `<asc/std/tuple>` | Index expansion and INVOKE; excludes the 202506 metaprogramming additions |
| 1 | `CANN_ASC_STL_LIB_bool_constant` | `201505L` | `<asc/std/type_traits>` | integral_constant alias for Boolean constants |
| 2 | `CANN_ASC_STL_LIB_bounded_array_traits` | `201902L` | `<asc/std/type_traits>` | Bounded and unbounded array traits and variable templates |
| 3 | `CANN_ASC_STL_LIB_integral_constant_callable` | `201304L` | `<asc/std/type_traits>` | constexpr call operator on integral constants |
| 4 | `CANN_ASC_STL_LIB_invoke` | `201411L` | `<asc/std/functional>` | Ordinary callables and member pointers with objects, pointers and reference_wrapper |
| 5 | `CANN_ASC_STL_LIB_invoke_r` | `202106L` | `<asc/std/functional>` | Constrained result conversion, void discard and noexcept |
| 6 | `CANN_ASC_STL_LIB_is_invocable` | `201703L` | `<asc/std/type_traits>` | INVOKE result, invocability/nothrow traits and variable templates |
| 7 | `CANN_ASC_STL_LIB_is_nothrow_convertible` | `201806L` | `<asc/std/type_traits>` | Implicit conversion exception query, including void and invalid conversions |
| 8 | `CANN_ASC_STL_LIB_is_null_pointer` | `201309L` | `<asc/std/type_traits>` | nullptr_t query, including cv qualifiers |
| 9 | `CANN_ASC_STL_LIB_is_scoped_enum` | `202011L` | `<asc/std/type_traits>` | Scoped enum query, safe for non-enums |
| 10 | `CANN_ASC_STL_LIB_is_swappable` | `201603L` | `<asc/std/type_traits>` | Bidirectional ADL swap, exception queries, non-swappable and void inputs |
| 11 | `CANN_ASC_STL_LIB_logical_traits` | `201510L` | `<asc/std/type_traits>` | conjunction/disjunction/negation with lazy short-circuiting |
| 12 | `CANN_ASC_STL_LIB_make_from_tuple` | `201606L` | `<asc/std/tuple>` | Direct construction from forwarded tuple elements |
| 13 | `CANN_ASC_STL_LIB_not_fn` | `201603L` | `<asc/std/functional>` | Stored callable, four cv/ref call forms and failure cases; excludes 202306 stateless forms |
| 14 | `CANN_ASC_STL_LIB_remove_cvref` | `201711L` | `<asc/std/type_traits>` | Remove references and top-level cv while preserving array shape |
| 15 | `CANN_ASC_STL_LIB_tuple_element_t` | `201402L` | `<asc/std/tuple>` | tuple_element alias and cv propagation |
| 16 | `CANN_ASC_STL_LIB_tuples_by_type` | `201304L` | `<asc/std/utility>`, `<asc/std/tuple>` | Type-based pair/tuple access with unique-type constraints and cv/ref preservation |
| 17 | `CANN_ASC_STL_LIB_type_identity` | `201806L` | `<asc/std/type_traits>` | Non-deduced type wrapper and alias |
| 18 | `CANN_ASC_STL_LIB_unwrap_ref` | `201811L` | `<asc/std/type_traits>` | reference_wrapper unwrapping and decay combination |
| 19 | `CANN_ASC_STL_LIB_void_t` | `201411L` | `<asc/std/type_traits>` | Map any valid type pack to void |

## Constraints

These macros are defined in both C++17 and C++20. Include `<asc/std/version>` to query revisions and the corresponding feature header when using the API.

## Example

Derive a writable accumulator type from the read-only input reference and double each row width. Select this implementation by its minimum revision. Inputs [1, 3, 7] produce [2, 6, 14].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if defined(CANN_ASC_STL_LIB_remove_cvref) && CANN_ASC_STL_LIB_remove_cvref >= 201711L
#include <asc/std/type_traits>
#endif

__global__ void select_type_revision_macros(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int& width = input[row];
#if defined(CANN_ASC_STL_LIB_remove_cvref) && CANN_ASC_STL_LIB_remove_cvref >= 201711L
    using Count = asc::std::remove_cvref_t<decltype(width)>;
    Count doubled = width;
    doubled += width;
    output[row] = doubled;
#else
    output[row] = width + width;
#endif
}
```

## Related APIs

- [Using revision macros](feature_test_macros.md)
- [Header API list](asc_std_version.md)
