# `asc::mask_offsets`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Compute the number of preceding active lanes at each selected position.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_value<T> mask_offsets(vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

Return the vector register containing the result.

## Constraints

**Sparse masks.** With only lanes 1 and 4 active, `mask_offsets<uint32_t>(active)` gives 0 and 1 in those lanes, counting earlier active lanes. It accepts `uint16_t` and `uint32_t`. In the same lanes, `iota_values(10, 3, active)` yields 13 and 22 using the physical lane number in `10+3*i`.

## Example

Assign compact ranks to accepted samples. If only lanes 1 and 4 are enabled, their ranks are 0 and 1.

Process 1 to 64 consecutive elements in a VF, masking the tail with active.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ unsigned* output,
    unsigned n)
{
    const auto active = asc::first_n_mask<unsigned>(n);
    const auto result = asc::mask_offsets<unsigned>(active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf unsigned>(output, n), 0, 1, result, active);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/mask_offsets.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
