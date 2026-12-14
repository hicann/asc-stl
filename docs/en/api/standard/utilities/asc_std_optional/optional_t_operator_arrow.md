# asc::std::optional<T&>::`operator-`>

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

Header: `<asc/std/optional>`.

`asc::std::optional<T&>::operator->` returns a pointer that can be used to access members of the pointed-to object.

Standard semantics reference: [cppreference `optional`](https://en.cppreference.com/w/cpp/header/optional).

## Function Prototype

```cpp
// Excerpt of the declaration inside class asc::std::optional<T&>; template parameters and other members are provided by the owning class.
constexpr T* operator->() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `T*` | Returns a pointer through which members of the currently pointed-to object can be accessed. |

## Constraints

- The reference specialization only allows safe same-type lvalue binding.
- Borrowed-pointer semantics are adopted; conversions that easily produce dangling references are not provided.

## Example

### SIMT · Adjust the tile width through an optional reference

Bind the reference for input 1 and use member access to increase its width. Input 0 retains the initial value. One thread handles each record. Input `[[1],[0]]` gives `[[6],[4]]`.

```cpp
#include <asc/std/optional>
#include <asc/std/cstddef>

__global__ void tile_optional_t_operator_arrow(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    struct Tile { int width; };
    Tile tile{4};
    asc::std::optional<Tile&> target = raw ? asc::std::optional<Tile&>(tile) : asc::std::optional<Tile&>{};
    if (target) {
        target->width += 2;
    }
    output[i] = tile.width;
}
```

## Related APIs

- [API list for this header](asc_std_optional.md)
