# asc::std::span member types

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

These nested aliases describe the element, counts, pointers, and traversal. The fixed and dynamic specializations expose slightly different sets.

## Declaration

```cpp
using element_type = T;
using value_type = remove_const_t<T>;
using size_type = size_t;
using difference_type = ptrdiff_t;
using pointer = T*;
using reference = T&;
using iterator = pointer;
using reverse_iterator = asc::std::reverse_iterator<iterator>;
```

The fixed-extent template additionally declares:

```cpp
using const_pointer = const T*;
using const_reference = const T&;
```

## Constraints

Use span<const T> to make elements read-only. A const view object over mutable int still permits writing through an element reference. This implementation’s value_type removes const and retains volatile.

## Example

Run on one AI Core with room for 8 int values at out in global memory. The checks cover element types, value_type qualifiers, size and difference types, pointers, references, the fixed-only aliases, and both iterator directions. Each true type comparison writes 1. Expected output: `[1, 1, 1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_span_types(__gm__ int* out)
{
    using F = s::span<int, 2>;
    using D = s::span<const int>;
    out[0] = s::is_same_v<F::element_type, int> && s::is_same_v<D::element_type, const int>;
    out[1] = s::is_same_v<D::value_type, int> && s::is_same_v<s::span<volatile int>::value_type, volatile int>;
    out[2] = s::is_same_v<F::size_type, s::size_t> && s::is_same_v<D::difference_type, s::ptrdiff_t>;
    out[3] = s::is_same_v<F::pointer, int*> && s::is_same_v<D::pointer, const int*>;
    out[4] = s::is_same_v<F::reference, int&> && s::is_same_v<D::reference, const int&>;
    out[5] = s::is_same_v<F::const_pointer, const int*> && s::is_same_v<F::const_reference, const int&>;
    out[6] = s::is_same_v<F::iterator, int*> && s::is_same_v<D::iterator, const int*>;
    out[7] = s::is_same_v<F::reverse_iterator, s::reverse_iterator<int*>>;
}
```

## Related APIs

- [asc::std::span](span.md)
- [API list for this header](asc_std_span.md)
