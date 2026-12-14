# asc::std::operator| (bitset overload) (function template)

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

Header: `<asc/std/bitset>`.

`asc::std::operator|` returns the bitwise OR result of two equal-length bitsets.

Standard semantics reference: [cppreference `bitset`](https://en.cppreference.com/w/cpp/header/bitset).

## Function Prototype

```cpp
namespace asc::std {
template<size_t Size> bitset<Size> operator|(const bitset<Size>& lhs, const bitset<Size>& rhs) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Size` | The type or compile-time value representing the number of elements, dimension, bit width, or index, as determined by the declaration. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `lhs` | Input | Provides the object reference used to "query the bitwise OR result of two equal-length bitsets"; the referenced object must be valid for the duration of the call. |
| `rhs` | Input | Provides the object reference used to "query the bitwise OR result of two equal-length bitsets"; the referenced object must be valid for the duration of the call. |

## Return Value

| Return type | Description |
| --- | --- |
| `bitset<Size>` | Returns the bitwise OR result of two equal-length bitsets. |

## Constraints

- The number of bits `Size` of the owning bitset is fixed at compile time; the operation performs no dynamic allocation. The two operands must have the same `Size`; the binary bitwise operation combines bits bit by bit and does not involve the construction-source state.

## Example

Each thread reads two unsigned words per row and uses the low eight bits, with bit zero representing channel zero. Combine channel requests from both sources into one dispatch mask. Rows (15,6), (255,255), (0,1) yield [15, 255, 1].

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>

__global__ void channels_operator_bit_or(const unsigned* input, unsigned* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    const Channels selected = requested | available;
    output[row] = selected.to_ulong();
}
```

## Related APIs

- [API list for this header](asc_std_bitset.md)
