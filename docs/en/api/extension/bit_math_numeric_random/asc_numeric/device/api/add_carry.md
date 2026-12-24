# `asc::add_carry`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Compute a + b + carry-in per lane, returning the low 32 bits and writing the carry mask.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_value<T> add_carry(
    vector_value<T> a, vector_value<T> b, vector_mask input, vector_mask& output, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `a` | Operands paired at corresponding positions. |
| `b` | Operands paired at corresponding positions. |
| `input` | Input carry mask. |
| `output` | Receives the output carry mask. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

Return the vector register containing the result.

## Constraints

**Carry and borrow.** Both operations take `uint32_t` elements. In each active lane, `add_carry` computes `a+b+input` and sets the output flag on unsigned overflow. `sub_borrow` computes `a-b-(1-no_borrow_in)`. For both its input and output, 1 means no borrow and 0 means borrow. Start the low word with 1 and pass its flag directly to the high word. For `0x00000001_00000000 - 1`, the low word is `0xffffffff` with flag 0. The high word computes `1-0-1` and yields 0.

## Example

Add low words of multiword counters. Start with zero carry and pass the resulting mask to the next word.

Process 1 to 64 consecutive elements in a VF, masking the tail with active.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ unsigned* output,
    __ubuf__ const unsigned* x_tile,
    __ubuf__ const unsigned* y_tile,
    unsigned n)
{
    const auto active = asc::first_n_mask<unsigned>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const unsigned>(x_tile, n), 0, 1, active);
    const auto y = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const unsigned>(y_tile, n), 0, 1, active);
    const auto carry_in = asc::first_n_mask<unsigned>(0);
    asc::vector_mask carry_out;
    const auto result = asc::add_carry(x, y, carry_in, carry_out, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf unsigned>(output, n), 0, 1, result, active);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/carry.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
