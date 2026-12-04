# asc::std::array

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

Header: `<asc/std/array>`.

`asc::std::array` contiguously stores a fixed number of elements determined at compile time.

Standard semantics reference: [cppreference `array`](https://en.cppreference.com/w/cpp/header/array).

## Declaration

```cpp
namespace asc::std {
template<class T, size_t Size> struct array;
template<class T> struct array<T, 0>;

template<class T, class... Args, enable_if_t<(is_same_v<T, Args> && ...), int> = 0>
array(T, Args...) -> array<T, 1 + sizeof...(Args)>;
} // namespace asc::std
```

## Constraints

- `Size` is the number of elements determined at compile time and can be `0`. When `Size == 0`, there are no accessible elements, and the subscript, `front`, `back`, or `get` cannot be used to access elements.
- When `Size > 0`, `T` must be usable as the element type of a built-in array; operations such as fill, comparison, and swap additionally require `T` to support the corresponding element operations.
- The element storage is located inside the `array` object and is not dynamically allocated by the container; the resource operations of the element type itself are still determined by `T`.
- The exception specification is subject to the declaration of each operation. For example, `fill` for a non-empty array is not declared `noexcept`, and whether the member `swap` is `noexcept` depends on whether the elements can be swapped without throwing. Element operations used on the device side must not throw.

## Example

The kernel writes 13 integers to `out` in global memory. The template arguments explicitly set the element type to int and the extent to 3. Both forward and reverse iterator pairs span three elements. After writes through the mutable references, the const array reference reads 3, 5 and 8 from the same storage. Member swap exchanges the arrays and free swap exchanges them back. The zero-length array permits fill and swap and has no element to dereference. Expected output: `[3, 10, 3, 3, 3, 16, 16, 3, 3, 3, -1, 8, 1]`.

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array(__gm__ int* out)
{
    s::array<int, 3> values{{2, 4, 6}};
    const auto& read = values;
    out[0] = values.max_size();
    out[1] = read[0] + *read.cbegin() + *read.crbegin();
    out[2] = read.end() - read.begin();
    out[3] = read.cend() - read.cbegin();
    out[4] = read.crend() - read.crbegin();
    values.front() = 3;
    values.back() = 8;
    values[1] = 5;
    out[5] = *values.begin() + *values.rbegin() + values.data()[1];
    out[6] = read.front() + read.back() + read.data()[1];
    out[7] = values.end() - values.begin();
    out[8] = values.rend() - values.rbegin();
    out[9] = read.rend() - read.rbegin();
    s::array<int, 3> other{};
    other.fill(-1);
    values.swap(other);
    out[10] = read.front();
    s::swap(values, other);
    out[11] = read.back();
    s::array<int, 0> empty{}, also_empty{};
    empty.fill(9);
    empty.swap(also_empty);
    out[12] = empty.empty() && empty.size() == 0 && empty.begin() == empty.end();
}
```

Expected compilation failure. The array deduction guide is available only on the host in this version. An AI Core kernel must supply the element type and extent as in the example above.

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_array_array(__gm__ int* out)
{
    s::array values{2, 4, 6};
    out[0] = values[0];
}
```

## Related APIs

- [`value_type`, `size_type`, `difference_type`, `reference`, `const_reference`, `pointer`, `const_pointer`, `iterator`, `const_iterator`, `reverse_iterator`, `const_reverse_iterator`](array_member_types.md)
- [`operator[]`, `front`, `back`, `data`, `elements`](array_element_access.md)
- [`begin`, `end`, `cbegin`, `cend`, `rbegin`, `rend`, `crbegin`, `crend`](array_iterators.md)
- [`empty`, `size`, `max_size`](array_capacity.md)
- [`fill`, `swap`](array_modifiers.md)

- [API list for this header](asc_std_array.md)

[Complete usage example](../../../../../../examples/standard/array_statistics/README_en.md).
