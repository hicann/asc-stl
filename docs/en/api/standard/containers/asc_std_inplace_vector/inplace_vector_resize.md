# asc::std::inplace_vector::resize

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

`asc::std::inplace_vector::resize` changes the size. Shrinking destroys trailing elements. Growing constructs new elements at the end.

## Function Prototype

The declarations below belong to [`inplace_vector<T, Capacity>`](inplace_vector.md).

### Prototype 1

```cpp
constexpr void resize(size_type count);
```

### Prototype 2

```cpp
constexpr void resize(size_type count, const T& value);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `count` | Input | Requested size. |
| `value` | Input | Overload 2 copies this value into new positions. Overload 1 value-initializes new elements. |

## Return Value

Returns `void`.

## Constraints

- Available since C++17 only in a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. Freestanding builds, AI Core SIMD, pure SIMT and mixed BiSheng translation units do not provide this member.
- Overload 1 requires a value-initializable `T`. Overload 2 requires a `T` that can be copy-constructed from `value`. When `count == size()`, the operation constructs and destroys no elements.
- When `count > Capacity`, the operation throws `std::bad_alloc` without changing the container. If construction fails during growth, the container destroys the newly constructed trailing elements, restores the original size and propagates the exception.
- A size change invalidates the previous past-the-end iterator. References and iterators to retained elements remain valid. After shrinking, do not use references or iterators to destroyed elements.

## Example

Fill four slots using the first count, shrink to two, then grow to three with value initialization. The result is `[3,3,0]`.

```cpp
#include <asc/std/inplace_vector>

int main()
{
    asc::std::inplace_vector<int, 5> counts;
    counts.push_back(3);
    counts.resize(4, counts.front());
    counts.resize(2);
    counts.resize(3);
    return counts.size() == 3 && counts[0] == 3 && counts[1] == 3 && counts[2] == 0 ? 0 : 1;
}
```

## Related APIs

- [`size`](inplace_vector_size.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [Header API list](asc_std_inplace_vector.md)
