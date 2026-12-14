# Algorithm, numeric and utility revision macros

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
| 0 | `CANN_ASC_STL_LIB_as_const` | `201510L` | `<asc/std/utility>` | Preserve lvalue identity and delete the const-rvalue overload |
| 1 | `CANN_ASC_STL_LIB_bitops` | `201907L` | `<asc/std/bit>` | Counting, rotation and zero boundaries for unsigned integers |
| 2 | `CANN_ASC_STL_LIB_byte` | `201603L` | `<asc/std/cstddef>` | byte enum, bitwise/shift operators and to_integer |
| 3 | `CANN_ASC_STL_LIB_clamp` | `201603L` | `<asc/std/algorithm>` | Default/custom comparison and a reference to the selected argument |
| 4 | `CANN_ASC_STL_LIB_constexpr_numeric` | `201911L` | `<asc/std/numeric>` | Constant evaluation for accumulation, inner product, reduction, scans, adjacent difference and iota |
| 5 | `CANN_ASC_STL_LIB_endian` | `201907L` | `<asc/std/bit>` | little/big/native enum values from the current target byte order |
| 6 | `CANN_ASC_STL_LIB_exchange_function` | `201304L` | `<asc/std/utility>` | Move the old value, assign the replacement and return the old value |
| 7 | `CANN_ASC_STL_LIB_gcd_lcm` | `201606L` | `<asc/std/numeric>` | Mixed integral types, signs, zero and common result type |
| 8 | `CANN_ASC_STL_LIB_int_pow2` | `202002L` | `<asc/std/bit>` | has_single_bit/bit_ceil/bit_floor/bit_width, including zero and boundaries |
| 9 | `CANN_ASC_STL_LIB_integer_comparison_functions` | `202002L` | `<asc/std/utility>` | Six signed/unsigned-safe comparisons and in_range |
| 10 | `CANN_ASC_STL_LIB_integer_sequence` | `201304L` | `<asc/std/utility>` | Integer/index sequences and generating aliases |
| 11 | `CANN_ASC_STL_LIB_make_reverse_iterator` | `201402L` | `<asc/std/iterator>` | Reverse iterator factory |
| 12 | `CANN_ASC_STL_LIB_raw_memory_algorithms` | `201606L` | `<asc/std/memory>` | Uninitialized move/default/value construction, destruction and rollback; excludes the 202411 constexpr revision |
| 13 | `CANN_ASC_STL_LIB_robust_nonmodifying_seq_ops` | `201304L` | `<asc/std/algorithm>` | Two-range equal/mismatch/is_permutation overloads |
| 14 | `CANN_ASC_STL_LIB_sample` | `201603L` | `<asc/std/algorithm>` | Input/forward dispatch and bounded uniform sampling |
| 15 | `CANN_ASC_STL_LIB_shift` | `201806L` | `<asc/std/algorithm>` | Classic shift_left/right with forward/bidirectional traversal; excludes 202202 ranges overloads |
| 16 | `CANN_ASC_STL_LIB_ssize` | `201902L` | `<asc/std/iterator>` | Signed sizes for containers and built-in arrays |
| 17 | `CANN_ASC_STL_LIB_to_address` | `201711L` | `<asc/std/memory>` | Raw pointers, pointer_traits customization and recursive operator-> |
| 18 | `CANN_ASC_STL_LIB_to_array` | `201907L` | `<asc/std/array>` | Copy/move built-in arrays, strip cv and reject multidimensional arrays |
| 19 | `CANN_ASC_STL_LIB_to_underlying` | `202102L` | `<asc/std/utility>` | constexpr/noexcept enum conversion to the exact underlying type |
| 20 | `CANN_ASC_STL_LIB_unreachable` | `202202L` | `<asc/std/utility>` | noreturn, noexcept unreachable marker |

## Constraints

These macros are defined in both C++17 and C++20. Include `<asc/std/version>` to query revisions and the corresponding feature header when using the API.

## Example

Clamp widths to [1,8] and round up to a power of two for tiling. Check both revisions before combining clamp and bit_ceil. See the table for the other algorithm revisions. Inputs [3, 0, 13] produce [4, 1, 8].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if defined(CANN_ASC_STL_LIB_clamp) && CANN_ASC_STL_LIB_clamp >= 201603L && defined(CANN_ASC_STL_LIB_int_pow2) && CANN_ASC_STL_LIB_int_pow2 >= 202002L
#include <asc/std/algorithm>
#include <asc/std/bit>
#endif

__global__ void select_algorithm_revision_macros(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int width = input[row];
#if defined(CANN_ASC_STL_LIB_clamp) && CANN_ASC_STL_LIB_clamp >= 201603L && defined(CANN_ASC_STL_LIB_int_pow2) && CANN_ASC_STL_LIB_int_pow2 >= 202002L
    const unsigned limited = static_cast<unsigned>(asc::std::clamp(width, 1, 8));
    output[row] = static_cast<int>(asc::std::bit_ceil(limited));
#else
    output[row] = width <= 1 ? 1 : width <= 2 ? 2 : width <= 4 ? 4 : 8;
#endif
}
```

## Related APIs

- [Using revision macros](feature_test_macros.md)
- [Header API list](asc_std_version.md)
