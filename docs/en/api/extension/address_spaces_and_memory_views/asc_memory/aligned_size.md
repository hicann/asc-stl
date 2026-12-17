# asc::aligned_size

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

Header: `<asc/memory>`.

`asc::aligned_size` rounds `size` up to a multiple of `alignment`; when `alignment == 0`, `size` is returned unchanged.

## Function Prototype

```cpp
namespace asc {
template<class Integer> constexpr Integer aligned_size(Integer size, Integer alignment) noexcept;
} // namespace asc
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Integer` | Integer type shared by the size and alignment multiple. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `size` | Input | Non-negative integer size to round up, in the same unit as alignment. |
| `alignment` | Input | Non-negative integer multiple to round to; 0 keeps the original size, and a positive value is not required to be a power of two. |

## Return Value

| Return type | Description |
| --- | --- |
| `Integer` | Returns `size` when `alignment == 0`; otherwise returns the smallest multiple of alignment that is not less than `size`. |

## Constraints

- `size >= 0` and `alignment >= 0`; a positive `alignment` may be a non-power-of-two value such as 7; this does not mean that memory allocation interfaces also accept that alignment value.
- The rounded size must fit in `Integer`. Assertions check for negative inputs and overflow of the result. An already aligned size needs no extra headroom.

## Example

Compute the byte pitch between adjacent rows in UB. A row of 60 bytes has a pitch of 64 and four bytes of padding.

```cpp
#include <asc/memory>

__aicore__ inline unsigned tile_pitch(unsigned bytes)
{
    return asc::is_aligned(bytes, 32u) ? bytes : asc::aligned_size(bytes, 32u);
}
```

## Related APIs

- [API list for this header](asc_memory.md)
