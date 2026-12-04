# asc::std::array — `operator[]`, `front`, `back`, `data`, `elements`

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

For a nonempty array, index counts from zero. front and back refer to indices 0 and Size - 1. A mutable array returns a reference or pointer through which a mutable element can be changed. A const array adds const to the element type. This implementation exposes the storage member elements for Size > 0. data() returns a null pointer for Size == 0.

## Declaration

```cpp
// Size > 0
T elements[Size];

// array<T, Size> and array<T, 0>
constexpr reference operator[](size_type index) noexcept;
constexpr const_reference operator[](size_type index) const noexcept;
constexpr reference front() noexcept;
constexpr const_reference front() const noexcept;
constexpr reference back() noexcept;
constexpr const_reference back() const noexcept;
constexpr pointer data() noexcept;
constexpr const_pointer data() const noexcept;
```

## Constraints

Call operator[] only with index < Size and call front or back only on a nonempty array. Neither specialization supplies at(). An array with volatile elements preserves volatile on access. The member functions have no overload for a volatile-qualified container object.

## Example

The kernel writes 7 integers to `out` in global memory. Three writes replace the initial elements with 4, 8 and 6. The const reference reads the updated values from the same storage. The next checks cover the storage address, both empty data overloads, and the pointer and reference types for volatile elements. Expected output `[4, 8, 6, 1, 1, 1, 1]`.

```cpp
#include <asc/std/array>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_element_access(__gm__ int* out)
{
    s::array<int, 3> values{{1, 2, 3}};
    const auto& read = values;
    values.front() = 4;
    values[1] = 8;
    values.back() = 6;
    out[0] = read.front();
    out[1] = read[1];
    out[2] = read.back();
    out[3] = values.data() == values.elements && read.data() == &read[0];
    s::array<int, 0> empty{};
    const auto& read_empty = empty;
    out[4] = empty.data() == nullptr && read_empty.data() == nullptr;
    s::array<volatile int, 1> v{{7}};
    const auto& cv = v;
    out[5] = s::is_same_v<decltype(v.front()), volatile int&>;
    out[6] = s::is_same_v<decltype(cv.data()), const volatile int*>;
}
```

## Related APIs

- [Header API list](asc_std_array.md)
