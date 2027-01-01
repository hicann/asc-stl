# asc::std::inplace_vector::insert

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

Include `<asc/std/inplace_vector>`.

`asc::std::inplace_vector::insert` inserts elements before `position`, preserving the relative order within both the inserted sequence and the original sequence.

## Function Prototype

The declarations below belong to [`inplace_vector<T, Capacity>`](inplace_vector.md).

### Prototype 1

```cpp
constexpr iterator insert(const_iterator position, const T& value);
```

### Prototype 2

```cpp
constexpr iterator insert(const_iterator position, T&& value);
```

### Prototype 3

```cpp
constexpr iterator insert(const_iterator position, size_type count, const T& value);
```

### Prototype 4

```cpp
template<class InputIt>
constexpr iterator insert(const_iterator position, InputIt first, InputIt last);
```

### Prototype 5

```cpp
constexpr iterator insert(const_iterator position, ::std::initializer_list<T> values);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `position` | Input | A valid iterator into this container, including `end()`. |
| `value` | Input | Element to copy or move. Overload 3 copies it `count` times. |
| `count` | Input | Number of copies to insert, possibly zero. |
| `first, last` | Input | Half-open range `[first, last)` of a single input iterator type. Single-pass input is supported. |
| `values` | Input | Initializer list from the Host standard library. |

## Return Value

Returns an `iterator` to the first inserted element. For an empty insertion, returns the mutable iterator corresponding to `position`.

## Constraints

- Available since C++17 only in a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. Freestanding builds, AI Core SIMD, pure SIMT and mixed BiSheng translation units do not provide this member.
- Single-element insertion copies or moves the element. Count and initializer-list insertion require copying. Overload 4 requires two input iterators of the same type. A dereferenced iterator must provide an argument that can construct a `T`. Supply a range outside this container. When copying a single value or multiple copies, `value` may refer to an element in this container.
- Supply a `position` that refers to an element of this container or equals `end()`. The position check throws `std::out_of_range` if no valid position matches.
- Insufficient capacity throws `std::bad_alloc`. The container checks capacity in advance for forward iterators. A single-pass input iterator may already have advanced when an exception occurs. If input traversal or construction throws, the container destroys the appended elements, restores the original size and propagates the exception.
- Reordering existing elements requires move construction and move assignment of `T`. If a move or assignment throws, the container restores the original size but values at and after the insertion point may have changed.
- After inserting at least one element, references and iterators before the insertion point remain valid. Reacquire references and iterators at and after the insertion point, including the past-the-end iterator.

## Example

Insert 2 and 3 between 1 and 4, prepend 0, append 5 and then append two copies of the first element. The result is `[0, 1, 2, 3, 4, 5, 0, 0]`.

```cpp
#include <asc/std/inplace_vector>

int main()
{
    asc::std::inplace_vector<int, 8> ids;
    ids.insert(ids.end(), {1, 4});
    const int gap[] = {2, 3};
    auto first = ids.insert(ids.begin() + 1, gap, gap + 2);
    if (first != ids.begin() + 1 || *first != 2)
        return 1;
    const int prefix = 0;
    ids.insert(ids.begin(), prefix);
    ids.insert(ids.end(), 5);
    ids.insert(ids.end(), 2, ids.front());
    const int expected[] = {0, 1, 2, 3, 4, 5, 0, 0};
    if (ids.size() != 8)
        return 2;
    for (unsigned i = 0; i < 8; ++i) {
        if (ids[i] != expected[i])
            return 3;
    }
    return 0;
}
```

## Related APIs

- [`erase`](inplace_vector_erase.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [Header API list](asc_std_inplace_vector.md)
