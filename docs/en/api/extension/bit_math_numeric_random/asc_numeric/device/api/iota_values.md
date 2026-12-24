# `asc::iota_values`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Active lane i receives first + step × i using its physical lane number.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_value<T> iota_values(T first, T step, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `first` | Initial value at lane zero. |
| `step` | Increment between adjacent physical lanes. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

Return the vector register containing the result.

## Constraints

**Sparse masks.** With only lanes 1 and 4 active, `mask_offsets<uint32_t>(active)` gives 0 and 1 in those lanes, counting earlier active lanes. It accepts `uint16_t` and `uint32_t`. In the same lanes, `iota_values(10, 3, active)` yields 13 and 22 using the physical lane number in `10+3*i`.

## Example

Build tile-local sample coordinates. Starting at zero produces [0,1,2,3] in the first four active lanes.

Process 1 to 64 consecutive elements in a VF, masking the tail with active.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ float* output,
    unsigned n)
{
    const auto active = asc::first_n_mask<float>(n);
    const auto result = asc::iota_values(0.0f, 1.0f, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf float>(output, n), 0, 1, result, active);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/sequence.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
