# asc::std::tuple::swap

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

Header: `<asc/std/tuple>`.

`asc::std::tuple::swap` swaps corresponding elements using an unqualified call to `swap`. Candidates include `asc::std::swap` and overloads found by argument-dependent lookup (ADL).

Standard semantics reference: [cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple).

## Function Prototype

The following is an equivalent declaration summary inside class `tuple<Types...>`, expressing the exception condition with the public element traits; empty tuples use the same member.

```cpp
constexpr void swap(tuple& other) noexcept((is_nothrow_swappable_v<Types> && ...));
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | The other tuple of the same type; swapped item by item, and the elements on both sides must satisfy the corresponding swap requirements. |

## Return Value

No return value.

## Constraints

- All corresponding elements must be swappable; the exception condition is the conjunction of the noexcept of each element's swap.

- The utility itself allocates no additional container storage; element construction, assignment, swapping, or passing into a callable body may still allocate or throw according to their own semantics, so the whole call is not guaranteed to be allocation-free on this basis.

## Example

### SIMT · Exchange candidate coordinates

Swap a pair of coordinate descriptors and publish the current selection. One thread handles each record. Input `[[2,8,4,3],[1,2,3,4]]` gives `[[4,3],[3,4]]`.

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_swap(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    auto active = asc::std::make_tuple(row[0], row[1]);
    auto pending = asc::std::make_tuple(row[2], row[3]);
    active.swap(pending);
    output[2 * i] = asc::std::get<0>(active);
    output[2 * i + 1] = asc::std::get<1>(active);
}
```

## Related APIs

- [`asc::std::tuple`](tuple.md)
- [API list for this header](asc_std_tuple.md)
