# `asc::std::operator>=` (variant)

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

A valueless right operand gives `true`, including when both operands are valueless. If only the left operand is valueless, the result is `false`. When both operands hold a value, the comparison uses their active indices first and their stored values when the indices match.

## Function Prototype

The following are function template declarations in the `asc::std` namespace; execution-space macros are omitted.

```cpp
template<class... Types>
constexpr bool operator>=(const variant<Types...>& left, const variant<Types...>& right);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left operand of the comparison; the comparison does not modify it. |
| `right` | Input | The right operand of the comparison; the comparison does not modify it. |

`Types...` is the list of alternative types, identical on both sides.

## Return Value

Returns `bool`: `true` when the comparison relation holds, `false` otherwise.

## Constraints

- Each alternative must support the corresponding comparison expression, with a result convertible to `bool`.
- The comparison does not switch the active alternative and does not allocate memory.

## Example

### SIMT · Compare keys with alternative encodings

Each key supplies an alternative ID and value. Different alternatives order by declared index and matching alternatives by payload. One thread handles each record. Input `[[0,9,1,0],[0,2,0,2],[1,5,1,1]]` gives `[[0],[1],[1]]`.

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_operator_greater_equal(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    using Key = asc::std::variant<int, unsigned>;
    const Key left = row[0] == 0 ? Key(row[1]) : Key(static_cast<unsigned>(row[1]));
    const Key right = row[2] == 0 ? Key(row[3]) : Key(static_cast<unsigned>(row[3]));
    output[i] = left >= right;
}
```

## Related APIs

- [API list for this header](asc_std_variant.md)
