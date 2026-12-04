# asc::std::ranges::swap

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

Header: `<asc/std/concepts>`.

`asc::std::ranges::swap` is a customization point object that swaps two values: it prefers a `swap` found via ADL, then element-by-element swapping of equal-length arrays, and finally a move swap using `exchange`.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

The callable object `swap` belongs to `asc::std::ranges`. Calling `swap(left, right)` exchanges the two arguments in place and returns `void`.

```cpp
namespace asc::std::ranges {
inline constexpr __swap_detail::__fn swap{};
}
```

When the type’s associated namespace provides an applicable `swap`, both arguments are forwarded to it. Equal-length arrays are accepted by reference if their elements can be swapped. The fallback accepts two modifiable lvalues of the same type and uses move construction and move assignment.

## Constraints

- A swap findable via ADL is preferred; whether the arguments are usable and the exception specification follow that customized call.
- Equal-length arrays are then supported for element-by-element swapping; finally, move swap is used for same-type lvalues that are move constructible and assignable from rvalues.
- The participating objects must remain valid for the entire call; the swap does not extend their lifetime, and the exception specification depends on the actual operation selected.

## Example

For a single-core launch, `out` must hold at least 9 `int` values. One call name handles three cases. Two ints exchange values and equal-length arrays swap corresponding elements. For Box, lookup finds swap in the type's own namespace. The final flag 1 confirms that the custom operation ran. Expected output: `[2, 1, 5, 6, 3, 4, 8, 7, 1]`.

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

namespace swap_demo {
struct Box { int value; bool used_custom_swap = false; };
CANN_ASC_STL_API void swap(Box& a, Box& b) noexcept
{
    int saved = a.value;
    a.value = b.value;
    b.value = saved;
    a.used_custom_swap = b.used_custom_swap = true;
}
}

extern "C" __global__ __vector__ void example_concepts_ranges_swap(__gm__ int* out)
{
    int a = 1, b = 2;
    s::ranges::swap(a, b);
    int first[] = {3, 4}, second[] = {5, 6};
    s::ranges::swap(first, second);
    swap_demo::Box left{7}, right{8};
    s::ranges::swap(left, right);
    out[0] = a;
    out[1] = b;
    out[2] = first[0];
    out[3] = first[1];
    out[4] = second[0];
    out[5] = second[1];
    out[6] = left.value;
    out[7] = right.value;
    out[8] = left.used_custom_swap;
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
