# asc::std::bitset::`operator<<=`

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

`asc::std::bitset::operator<<=` processes the current object and the operand according to the operators available for `bitset`.

Standard semantics reference: [cppreference `bitset`](https://en.cppreference.com/w/cpp/header/bitset).

## Function Prototype

Member of: [`asc::std::bitset`](bitset.md).

```cpp
// Excerpt of the declaration inside class asc::std::bitset; template parameters and other members are provided by the owning class.
constexpr bitset<Size>& operator<<=(size_t shift) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `shift` | Input | The number of bits to shift left; the shifted-out high bits are discarded and the vacated low bits are filled with 0; the result is all 0 when the count is not less than `Size`. |

## Return Value

| Return type | Description |
| --- | --- |
| `bitset<Size> &` | Returns a reference to the object; the referenced object must remain valid for the duration the reference is used. |

## Constraints

- The number of bits `Size` of the owning bitset is fixed at compile time; the operation performs no dynamic allocation. The shift count is a size_t; when the count is greater than or equal to `Size`, all bits of the result are 0.

## Example

Each thread reads two unsigned words per row and uses the low eight bits, with bit zero representing channel zero. Use the low three bits of the second word as a channel offset. Shift the requested mask toward higher positions, dropping bits that leave the eight-bit field. Rows (15,6), (255,255), (0,1) yield [192, 128, 0].

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>

__global__ void channels_bitset_operator_shift_left_assign(const unsigned* input, unsigned* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    Channels route = requested;
    const unsigned distance = input[2 * row + 1] & 7u;
    route <<= distance;
    output[row] = route.to_ulong();
}
```

## Related APIs

- [`asc::std::bitset`](bitset.md)
- [API list for this header](asc_std_bitset.md)
