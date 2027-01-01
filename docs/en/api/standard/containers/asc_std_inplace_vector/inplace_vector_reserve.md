# asc::std::inplace_vector::reserve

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

`asc::std::inplace_vector::reserve` checks whether the fixed capacity can accommodate the requested number of elements. This static function allocates no storage and leaves the capacity, size and contents unchanged.

## Function Prototype

The declarations below belong to [`inplace_vector<T, Capacity>`](inplace_vector.md).

```cpp
static constexpr void reserve(size_type count);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `count` | Input | Total number of elements requested. |

## Return Value

Returns `void`.

## Constraints

- Available since C++17 only in a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. Freestanding builds, AI Core SIMD, pure SIMT and mixed BiSheng translation units do not provide this member.
- A request up to and including `Capacity` has no effect. A larger request throws `std::bad_alloc`. A zero-capacity container accepts only zero.
- This operation preserves the size, existing elements, iterators and references.

## Example

Check a capacity of four before preparing any work. Requesting zero does not shrink the container, and requesting five throws.

```cpp
#include <asc/std/inplace_vector>
#include <new>

int main()
{
    using Queue = asc::std::inplace_vector<int, 4>;
    Queue::reserve(4);
    Queue queue;
    queue.push_back(8);
    queue.reserve(0);
    try {
        queue.reserve(5);
    } catch (const std::bad_alloc&) {
        return queue.capacity() == 4 && queue.size() == 1 && queue.front() == 8 ? 0 : 1;
    }
    return 2;
}
```

## Related APIs

- [`capacity`](inplace_vector_capacity.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [Header API list](asc_std_inplace_vector.md)
