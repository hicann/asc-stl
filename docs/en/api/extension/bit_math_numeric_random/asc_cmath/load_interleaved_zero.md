# asc::load_interleaved_zero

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

For 16/32-bit elements, even active lane i loads src[offset + i/2] and odd lanes are excluded. Byte elements use offset + i.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T> vector_value<T> load_interleaved_zero(asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `T` | Register element type. Its width determines the number of lanes. |
| `src` | Read-only UB source. |
| `offset` | Starting index in elements. |
| `active` | Mask of participating lanes, built for the element width of `T`. |

## Return Value

Returns a `vector_value<T>`. Consume the lanes selected for reading.

## Constraints

Call from a SIMD vector function on the 950 AIV. Each accessed index must fit the index register and lie within the UB span.

## Example

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void copy_lanes(__ubuf__ float* dst, __ubuf__ float* src)
{
    unsigned count = 64;
    asc::vector_mask mask = asc::first_n_mask<float>(count);
    asc::vector_value<float> value = asc::load_interleaved_zero<float>({src, 64}, 0, mask);
    vector_int32_t positions;
    asc_arange(positions, 1);
    const auto even = asc::mask_from_bits<float>((vector_uint32_t)positions);
    asc::store_vector<float>({dst, 64}, 0, 1, value, even);
}
#endif
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
