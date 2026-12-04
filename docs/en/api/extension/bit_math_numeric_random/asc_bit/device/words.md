# Byte permutation and funnel shifts

## Product Support

- Ascend 950PR and 950DT series.

## Description

Include `<asc/bit>`. Byte permutation selects bytes from two input words. Funnel shifts treat the high and low 32-bit inputs as one pair and return 32 bits of the shifted result.

## Function Prototype

```cpp
namespace asc {
asc::std::uint32_t byte_permute(
    asc::std::uint32_t x, asc::std::uint32_t y, asc::std::uint32_t selector) noexcept;
asc::std::uint32_t funnel_shift_left(
    asc::std::uint32_t lo, asc::std::uint32_t hi, unsigned shift, bool clamp) noexcept;
asc::std::uint32_t funnel_shift_right(
    asc::std::uint32_t lo, asc::std::uint32_t hi, unsigned shift, bool clamp) noexcept;
}  // namespace asc
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| x, y, selector | Input words and the selector specifying the source of each output byte. |
| lo, hi, shift | Low word, high word, and shift distance. |
| clamp | True limits the distance to 32. False reduces it modulo 32. |

## Return Value

A 32-bit unsigned integer.

## Constraints

Call these operations from a SIMT thread. A left shift by zero returns hi. A right shift by zero returns lo.

## Example

One thread writes the permutation and two shift results to separate positions.

```cpp
#include <asc/bit>

__global__ void select_words(unsigned* out)
{
    if (threadIdx.x != 0) return;
    out[0] = asc::byte_permute(0x44332211u, 0x88776655u, 0x3210u); // 0x44332211
    out[1] = asc::funnel_shift_left(7, 9, 32, true);                // 7
    out[2] = asc::funnel_shift_right(7, 9, 32, false);              // 7
}
```

With one block and one thread, the first three output words are 0x44332211, 7 and 7.

## Related APIs

- [Device API list](../device_apis.md)
