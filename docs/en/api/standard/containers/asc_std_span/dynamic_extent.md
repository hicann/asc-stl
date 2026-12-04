# asc::std::dynamic_extent, asc::std::span::extent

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

dynamic_extent marks an extent determined at runtime. extent belongs to the span type. size() gives the actual element count of each dynamic view.

## Declaration

```cpp
namespace asc::std {
inline constexpr size_t dynamic_extent = static_cast<size_t>(-1);
}

// span<T, Extent>
static constexpr size_type extent = Extent;
// span<T, dynamic_extent>
static constexpr size_type extent = dynamic_extent;

// Implicit special members of both specializations
constexpr span(const span&) noexcept = default;
constexpr span(span&&) noexcept = default;
constexpr span& operator=(const span&) noexcept = default;
constexpr span& operator=(span&&) noexcept = default;
```

## Constraints

An extent of zero denotes a fixed empty view. dynamic_extent is the maximum size_t and is a sentinel, never a count of elements to read. Copying or assigning a view copies its view state. The backing array determines element lifetime.

## Example

Run on one AI Core with room for 7 int values at out in global memory. Two arrays of the same length admit the same fixed type. Copying and assigning a dynamic view from an lvalue and rvalue rebind it. The example checks addresses and counts after each operation and also assigns a fixed view. The fixed view is also copy-constructed, move-constructed and move-assigned. Its destination still points into the original array. Expected output: `[1, 1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_dynamic_extent(__gm__ int* out)
{
    int a[] = {2, 3};
    int b[] = {7, 11};
    s::span<int, 2> fixed(a);
    s::span<int> first(fixed);
    s::span<int> another(b, 1);
    s::span<int> copied(first);
    out[0] = decltype(fixed)::extent == 2;
    out[1] = decltype(copied)::extent == static_cast<s::size_t>(-1);
    out[2] = s::span<int, 0>::extent == 0;
    s::span<int> moved(static_cast<s::span<int>&&>(copied));
    out[3] = moved.data() == a && moved.size() == 2;
    auto& target = (copied = another);
    out[4] = &target == &copied && copied.size() == 1 && copied.data() == b;
    copied = s::span<int>(a, 2);
    out[5] = copied.size() == 2 && copied.back() == 3;
    s::span<int, 2> second(b);
    second = fixed;
    s::span<int, 2> fixed_copy(second);
    s::span<int, 2> fixed_move(static_cast<s::span<int, 2>&&>(fixed_copy));
    fixed_copy = static_cast<s::span<int, 2>&&>(fixed_move);
    out[6] = second.data() == a && second.size() == 2 && fixed_copy.data() == a && fixed_copy.size() == 2;
}
```

## Related APIs

- [asc::std::span](span.md)
- [API list for this header](asc_std_span.md)
