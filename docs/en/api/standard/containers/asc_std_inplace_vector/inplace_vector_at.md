# asc::std::inplace_vector::at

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

`asc::std::inplace_vector::at` checks the index against the current size before accessing the element.

## Function Prototype

The declarations below belong to [`inplace_vector<T, Capacity>`](inplace_vector.md).

### Prototype 1

```cpp
[[nodiscard]] constexpr reference at(size_type index);
```

### Prototype 2

```cpp
[[nodiscard]] constexpr const_reference at(size_type index) const;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `index` | Input | Zero-based index in the half-open range `[0, size())`. |

## Return Value

Returns `T&` for a mutable container and `const T&` for a const container. Both refer to the stored element.

## Constraints

- Available since C++17 only in a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. Freestanding builds, AI Core SIMD, pure SIMT and mixed BiSheng translation units do not provide this member.
- An index greater than or equal to `size()` throws `std::out_of_range` even when the container has spare capacity. Every index is out of range for an empty container.
- Stop using the returned reference if the element is destroyed or an insertion or erasure invalidates its position.

## Example

Store one width in a container of capacity four. Change it to 32, catch the exception on writing to index 1, then read back the first element through a const reference.

```cpp
#include <asc/std/inplace_vector>
#include <stdexcept>

int main()
{
    asc::std::inplace_vector<int, 4> widths;
    widths.push_back(16);
    widths.at(0) = 32;
    const auto& read = widths;
    try {
        widths.at(1) = 64;
    } catch (const std::out_of_range&) {
        return read.at(0) == 32 && read.size() == 1 ? 0 : 1;
    }
    return 2;
}
```

## Related APIs

- [`operator[]`](inplace_vector_operator_subscript.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [Header API list](asc_std_inplace_vector.md)
