# asc::std::array — `value_type`, `size_type`, `difference_type`, `reference`, `const_reference`, `pointer`, `const_pointer`, `iterator`, `const_iterator`, `reverse_iterator`, `const_reverse_iterator`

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

Both array specializations expose the same eleven type names. Use size_type for element counts and difference_type for signed distances between iterators into a nonempty array. Mutable iterators are pointers to T. Read-only iterators add const to T. The two reverse iterator types wrap their respective forward pointers.

## Declaration

```cpp
using value_type = T;
using size_type = size_t;
using difference_type = ptrdiff_t;
using reference = T&;
using const_reference = const T&;
using pointer = T*;
using const_pointer = const T*;
using iterator = pointer;
using const_iterator = const_pointer;
using reverse_iterator = asc::std::reverse_iterator<iterator>;
using const_reverse_iterator = asc::std::reverse_iterator<const_iterator>;
```

## Constraints

All aliases describe an element type or an iterator type. On an empty array these types can be named, but there is no element to dereference.

## Example

The kernel writes 8 integers to `out` in global memory. The first six checks cover all eleven aliases for int. The last two show that volatile on the element is preserved and that the empty specialization has the same const iterator type. Expected output `[1, 1, 1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/array>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_member_types(__gm__ int* out)
{
    using A = s::array<int, 3>;
    using V = s::array<volatile int, 1>;
    using Z = s::array<int, 0>;
    out[0] = s::is_same_v<A::value_type, int>;
    out[1] = s::is_same_v<A::size_type, s::size_t> && s::is_same_v<A::difference_type, s::ptrdiff_t>;
    out[2] = s::is_same_v<A::reference, int&> && s::is_same_v<A::const_reference, const int&>;
    out[3] = s::is_same_v<A::pointer, int*> && s::is_same_v<A::const_pointer, const int*>;
    out[4] = s::is_same_v<A::iterator, int*> && s::is_same_v<A::const_iterator, const int*>;
    out[5] = s::is_same_v<A::reverse_iterator, s::reverse_iterator<int*>> &&
             s::is_same_v<A::const_reverse_iterator, s::reverse_iterator<const int*>>;
    out[6] = s::is_same_v<V::reference, volatile int&> && s::is_same_v<V::const_pointer, const volatile int*>;
    out[7] = s::is_same_v<Z::const_iterator, A::const_iterator>;
}
```

## Related APIs

- [Header API list](asc_std_array.md)
