# `asc::sub_borrow`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Compute a − b − (1 − no_borrow_in) per lane. A set input or output flag means no borrow.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_value<T> sub_borrow(
    vector_value<T> a, vector_value<T> b, vector_mask no_borrow_in, vector_mask& no_borrow_out, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `a` | Operands paired at corresponding positions. |
| `b` | Operands paired at corresponding positions. |
| `no_borrow_in` | Per-lane no-borrow flag. One means no borrow. |
| `no_borrow_out` | Per-lane no-borrow flag. One means no borrow. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

Return the vector register containing the result.

## Constraints

**Carry and borrow.** Both operations take `uint32_t` elements. In each active lane, `add_carry` computes `a+b+input` and sets the output flag on unsigned overflow. `sub_borrow` computes `a-b-(1-no_borrow_in)`. For both its input and output, 1 means no borrow and 0 means borrow. Start the low word with 1 and pass its flag directly to the high word. For `0x00000001_00000000 - 1`, the low word is `0xffffffff` with flag 0. The high word computes `1-0-1` and yields 0.

## Example

Subtract low words of multiword counters. Start with no borrow and retain the output flag for the high words.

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
    const auto no_borrow_in = active;
    asc::vector_mask no_borrow_out;
    const auto result = asc::sub_borrow(x, y, no_borrow_in, no_borrow_out, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf unsigned>(output, n), 0, 1, result, active);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/carry.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
