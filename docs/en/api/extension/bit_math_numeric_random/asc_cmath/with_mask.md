# asc::with_mask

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

Calls operation once with mask as its argument.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class F> void with_mask(vector_mask mask, F&& operation) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `mask` | Mask passed to the callable. |
| `F`, `operation` | Callable invocable as `operation(mask)` in the current SIMD function. |

## Return Value

`void`. The callable is invoked once.

## Constraints

Use inside a 950 AIV SIMD vector function.

## Example

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void copy_lanes(__ubuf__ float* dst, __ubuf__ float* src)
{
    unsigned count = 8;
    asc::vector_mask mask = asc::first_n_mask<float>(count);
    asc::vector_value<float> value = asc::load_vector<float>({src, 64}, 0, 1, mask);
    asc::with_mask(mask, [&](asc::vector_mask selected) __simd_callee__ {
        asc::store_vector<float>({dst, 64}, 0, 1, value, selected);
    });
}
#endif
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
