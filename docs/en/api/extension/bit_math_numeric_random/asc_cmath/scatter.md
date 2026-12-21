# asc::scatter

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

Uses asc_scatter to store register values at the UB indices of active lanes.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T, class Index> void scatter(asc::std::span<__ubuf__ T> dst, vector_value<Index> indices, vector_value<T> value, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `T` | Register element type. Its width determines the number of lanes. |
| `dst` | Writable UB destination. |
| `Index`, `indices` | One element index per selected lane. `Index` is an integer of 16 bits when `sizeof(T) <= 2`, otherwise 32 bits. |
| `value` | Register values to write at selected lanes. |
| `active` | Mask of participating lanes, built for the element width of `T`. |

## Return Value

`void`. Writes to `dst` at selected indices.

## Constraints

Call from a SIMD vector function on the 950 AIV. Each accessed index must fit the index register and lie within the UB span.

## Example

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void copy_lanes(__ubuf__ float* dst, __ubuf__ float* src, __ubuf__ unsigned* offsets)
{
    unsigned count = 8;
    asc::vector_mask mask = asc::first_n_mask<float>(count);
    asc::vector_value<float> value = asc::load_vector<float>({src, 64}, 0, 1, mask);
    auto indices = asc::load_vector<unsigned>({offsets, 64}, 0, 1, mask);
    asc::scatter<float>({dst, 64}, indices, value, mask);
}
#endif
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
