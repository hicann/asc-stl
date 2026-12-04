# asc::std::array — `begin`, `end`, `cbegin`, `cend`, `rbegin`, `rend`, `crbegin`, `crend`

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

Forward traversal starts at the first element. end and cend mark the position after the last. Reverse traversal starts at the last element and its end marker is reached after the first. The c-prefixed forms and calls on a const array give read-only access.

## Declaration

```cpp
constexpr iterator begin() noexcept;
constexpr const_iterator begin() const noexcept;
constexpr const_iterator cbegin() const noexcept;
constexpr iterator end() noexcept;
constexpr const_iterator end() const noexcept;
constexpr const_iterator cend() const noexcept;
constexpr reverse_iterator rbegin() noexcept;
constexpr const_reverse_iterator rbegin() const noexcept;
constexpr const_reverse_iterator crbegin() const noexcept;
constexpr reverse_iterator rend() noexcept;
constexpr const_reverse_iterator rend() const noexcept;
constexpr const_reverse_iterator crend() const noexcept;
```

## Constraints

A nonempty range supports iterator subtraction in its direction of traversal. For an empty array each begin compares equal to its matching end. Use equality to test this case and only dereference iterators that designate elements.

## Example

The kernel writes 8 integers to `out` in global memory. Writes through the two mutable starts change the first and last values to 5 and 9. The four distance checks each span three elements. The reverse iterator base addresses mark opposite forward endpoints. All four empty ranges compare equal at their endpoints. Expected output `[5, 9, 3, 3, 3, 3, 1, 1]`.

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_iterators(__gm__ int* out)
{
    s::array<int, 3> values{{2, 4, 6}};
    const auto& read = values;
    *values.begin() = 5;
    *values.rbegin() = 9;
    out[0] = *read.cbegin();
    out[1] = *read.crbegin();
    out[2] = read.end() - read.begin();
    out[3] = values.cend() - values.cbegin();
    out[4] = read.rend() - read.rbegin();
    out[5] = values.crend() - values.crbegin();
    out[6] = values.rbegin().base() == values.end() && values.rend().base() == values.begin();
    s::array<int, 0> empty{};
    const auto& e = empty;
    out[7] = empty.begin() == empty.end() && e.cbegin() == e.cend() &&
             empty.rbegin() == empty.rend() && e.crbegin() == e.crend();
}
```

## Related APIs

- [Header API list](asc_std_array.md)
