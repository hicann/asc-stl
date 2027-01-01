# asc::std::inplace_vector::emplace_back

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

`asc::std::inplace_vector::emplace_back` constructs an element at the end from the forwarded arguments.

## Function Prototype

The declarations below belong to [`inplace_vector<T, Capacity>`](inplace_vector.md).

```cpp
template<class... Args>
constexpr reference emplace_back(Args&&... args);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `args` | Input | Arguments forwarded to the constructor of `T`. The pack may be empty. |

## Return Value

Returns a reference of type `T&` to the new element.

## Constraints

- Available since C++17 only in a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. Freestanding builds, AI Core SIMD, pure SIMT and mixed BiSheng translation units do not provide this member.
- The arguments must be able to construct a `T`. A full container throws `std::bad_alloc` before constructing a new element.
- If construction throws, the exception propagates and the size does not increase. A successful append preserves references and iterators to existing elements and invalidates the previous past-the-end iterator.

## Example

Construct a tile from its row and length, then use the returned reference to change the length from 16 to 20.

```cpp
#include <asc/std/inplace_vector>

struct Tile {
    int row;
    int length;
    Tile(int r, int n) : row(r), length(n)
    {}
};

int main()
{
    asc::std::inplace_vector<Tile, 2> tiles;
    auto& last = tiles.emplace_back(3, 16);
    last.length += 4;
    return tiles.size() == 1 && tiles[0].row == 3 && tiles[0].length == 20 ? 0 : 1;
}
```

## Related APIs

- [`try_emplace_back`](inplace_vector_try_emplace_back.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [Header API list](asc_std_inplace_vector.md)
