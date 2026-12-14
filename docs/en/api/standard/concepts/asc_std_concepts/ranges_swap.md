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

### SIMT programming: Canonicalize interval endpoints

A one-dimensional grid processes paired integer inputs. Swap two thread-local values at the call site.

```cpp
#include <asc/std/concepts>

namespace concept_ranges_swap {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    if (x > y) {
        asc::std::ranges::swap(x, y);
    }
    return x;
}
}

__global__ void apply_ranges_swap(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_ranges_swap::select(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
