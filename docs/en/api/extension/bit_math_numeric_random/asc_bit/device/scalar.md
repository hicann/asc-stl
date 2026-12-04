# Bit reversal, fields and set-bit lookup

## Product Support

- Ascend 950PR and 950DT series.

## Description

Include `<asc/bit>`. Bits are numbered from zero at the least significant position. `bit_reverse` reverses all bits. `bitmask` generates consecutive ones, `bitfield_extract` reads the field, and `bitfield_insert` writes it. `bit_fns` finds the set bit with the requested zero-based rank, counting from the low end.

## Function Prototype

```cpp
namespace asc {
template<class T> constexpr T bit_reverse(T value) noexcept;
template<class T = asc::std::uint32_t> constexpr T bitmask(int start, int width) noexcept;
template<class T> constexpr T bitfield_extract(T value, int start, int width) noexcept;
template<class T> constexpr T bitfield_insert(T dst, T src, int start, int width) noexcept;
template<class T> constexpr int bit_fns(T mask, int rank) noexcept;
}  // namespace asc
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| T | `asc::std::uint32_t`, `asc::std::uint64_t`, or an equivalent alias. |
| start, width | First bit position and number of consecutive bits. |
| value, dst, src, mask | Input word, destination, source field, and bitmap to search, respectively. |
| rank | Index of the set bit to find. Zero denotes the lowest set bit. |

## Return Value

The first four operations return `T`. A successful lookup returns a bit position. A negative rank or one outside the set-bit count yields `-1`.

## Constraints

For a word of W bits, a nonempty field requires 0 ≤ start < W and 0 < width ≤ W − start. For an empty or invalid window, mask generation and extraction return zero and insertion preserves its destination.

## Example

A SIMT thread checks both word widths. Reversing one sets bit 31 for the 32-bit type and bit 63 for the 64-bit type.

```cpp
#include <asc/bit>

template<class T>
__aicore__ bool check_word(T one)
{
    const auto mask = asc::bitmask<T>(4, 3);
    const auto word = asc::bitfield_insert(T{0x80}, T{5}, 4, 3);
    return mask == T{0x70} && word == T{0xd0} &&
           asc::bitfield_extract(word, 4, 3) == T{5} &&
           asc::bit_reverse(one) == (one << (sizeof(T) * 8 - 1)) &&
           asc::bit_fns(T{0xa}, 1) == 3;
}

__global__ void bit_fields(unsigned* out)
{
    using U32 = asc::std::uint32_t;
    using U64 = asc::std::uint64_t;
    out[threadIdx.x] = check_word(U32{1}) && check_word(U64{1}) &&
                       asc::bitmask(31, 2) == 0;
}
```

With one block and one thread, `out[0]` is 1.

## Related APIs

- [Device API list](../device_apis.md)
