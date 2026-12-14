# Header asc/std/array

Provides a sequence container with contiguous storage and a compile-time fixed length

## Usage

```cpp
#include <asc/std/array>
```

Specify the element type and extent on the device, for example `asc::std::array<unsigned, 3>`. With planar image data, a vector core can use three channel indices to reorder data blocks. With interleaved RGB, a SIMT thread can hold one pixel in the array and swap red and blue before writing it. See [array](array.md) for the kernels, inputs and outputs.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::array](array.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::get](get.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::to_array](to_array.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::tuple_element](tuple_element.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::tuple_size](tuple_size.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator==` (array)](operator_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator!=` (array)](operator_not_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator<` (array)](operator_less.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator<=` (array)](operator_less_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator>` (array)](operator_greater.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator>=` (array)](operator_greater_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::value_type`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::size_type`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::difference_type`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::reference`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::const_reference`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::pointer`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::const_pointer`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::iterator`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::const_iterator`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::reverse_iterator`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::const_reverse_iterator`](array_member_types.md) | Member type | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::operator[]`](array_element_access.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::front`](array_element_access.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::back`](array_element_access.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::data`](array_element_access.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::elements`](array_element_access.md) | Data member | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::begin`](array_iterators.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::end`](array_iterators.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::cbegin`](array_iterators.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::cend`](array_iterators.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::rbegin`](array_iterators.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::rend`](array_iterators.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::crbegin`](array_iterators.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::crend`](array_iterators.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::empty`](array_capacity.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::size`](array_capacity.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::max_size`](array_capacity.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::fill`](array_modifiers.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`array::swap`](array_modifiers.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::swap` (array)](array_modifiers.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
