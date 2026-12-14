# asc::std::variant::index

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

`asc::std::variant::index` returns the index of the active alternative; returns `variant_npos` when there is no active alternative.

Standard semantics reference: [cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant).

## Function Prototype

Member of: [`asc::std::variant`](variant.md).

```cpp
// Excerpt of the declaration inside class asc::std::variant; template parameters and other members are provided by the owning class.
[[nodiscard]] constexpr size_t index() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `size_t` | Returns the index of the active alternative; returns `variant_npos` when there is no active alternative. |

## Constraints

- Returns `variant_npos` when there is no active alternative, otherwise the zero-based index of the active alternative.

- Alternative types on the device side and the selected construction, assignment, and swap operations must not throw.

## Example

### SIMT · Generate type IDs for dispatch statistics

Select an integer for flag zero or a float otherwise and emit the active index. One thread handles each record. Input `[[0],[1],[2]]` gives `[[0],[1],[1]]`.

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_index(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    asc::std::variant<int, float> value(0);
    if (raw != 0) {
        value.emplace<1>(0.5f);
    }
    output[i] = static_cast<int>(value.index());
}
```

## Related APIs

- [`asc::std::variant`](variant.md)
- [API list for this header](asc_std_variant.md)
