# asc::std::variant::swap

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

Header: `<asc/std/variant>`.

`asc::std::variant::swap` swaps the held states or elements of two objects.

Standard semantics reference: [cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant).

## Function Prototype

Member of: [`asc::std::variant<Types...>`](variant.md). The following are declarations inside the class; unnamed constraint parameters and the default index are used to select overloads, and the caller does not need to specify them.

### Swapping the contents

```cpp
constexpr void swap(variant& other) noexcept(
    __fold_and_v<(is_nothrow_move_constructible_v<Types> && is_nothrow_move_assignable_v<Types> &&
        is_nothrow_swappable_v<Types>)...>);
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Types` | The list of alternative types of the owning `variant`; it must not contain arrays, references, or `void`. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input; Input/Output when swapping | A same-type source object; the rvalue form may move its active alternative value, and a swap changes both objects. |

## Return Value

No return value.

## Constraints

- The object holds one active alternative value at a time; the selected alternative must be confirmed through `index()` before reading.
- Alternative types used on the device and their construction, assignment, destruction, and swap operations must be available in the corresponding programming mode and must not throw.
- Matching indices use element swap, including a custom `swap` found by argument-dependent lookup. Two valueless objects need no action. Different indices use move construction and move assignment. All alternatives must support all three operations. The member is `noexcept` when none of them can throw.

## Example

### SIMT · Exchange active parameter encodings

Swap a queued floating scale with an active integer zero point. Read both alternatives after the exchange. One thread handles each record. Input `[[3,8],[2,9]]` gives `[[8,3],[9,2]]`.

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_swap(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    asc::std::variant<int, float> active(row[0]);
    asc::std::variant<int, float> queued(static_cast<float>(row[1]));
    active.swap(queued);
    output[2 * i] = static_cast<int>(asc::std::get<float>(active));
    output[2 * i + 1] = asc::std::get<int>(queued);
}
```

## Related APIs

- [`asc::std::variant`](variant.md)
- [API list for this header](asc_std_variant.md)
