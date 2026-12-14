# `asc::std::operator!=` (array)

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

Header: `<asc/std/array>`.

At least one pair of corresponding elements compares unequal.

## Function Prototype

Declared in namespace `asc::std`.

```cpp
template<class T, size_t Size>
constexpr bool operator!=(const array<T, Size>& left, const array<T, Size>& right);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | Left operand of the comparison; the comparison does not modify it. |
| `right` | Input | Right operand of the comparison; the comparison does not modify it. |

`T` is the element type, and `Size` is the number of elements, identical for both sides.

## Return Value

Returns a `bool`. For two empty arrays the result is false.

## Constraints

The comparison uses element `==`. No elements are read from a zero-length array.

## Example

### SIMD programming

Mask out a selected tile in a row-major 2 × 2 grid. Each core compares its (row, column) key with the checkpoint using `!=` in control code, then fills eight mask elements in a vector function. Launch four cores with a 32-byte-aligned output holding 32 unsigned values. For checkpoint (0, 1), the block values are `[1, 0, 1, 1]`, each repeated eight times.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_mask(__ubuf__ unsigned* dst, unsigned value)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_uint32_t values;
    asc_duplicate_scalar(values, value, active);
    asc_storealign(dst, values, active);
}

__global__ __vector__ void mask_tiles_outside(__gm__ unsigned* output, unsigned row, unsigned col)
{
    asc_init();
    const unsigned tile = block_idx;
    const asc::std::array<unsigned, 2> position{{tile / 2, tile % 2}};
    const asc::std::array<unsigned, 2> checkpoint{{row, col}};
    __ubuf__ unsigned local_mask[8];
    fill_mask(local_mask, position != checkpoint ? 1u : 0u);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * 8, local_mask, sizeof(local_mask));
    asc_sync();
}
```

### SIMT programming

Detect color changes between adjacent pixels. The interleaved RGB input contains `3 × count` channel values. Each thread writes one boundary flag. The first pixel starts a run; subsequent pixels start a run when any channel differs from its predecessor. Red, red, green produces `[1, 0, 1]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers.

```cpp
#include <asc/std/array>

__global__ void pixel_boundaries(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    if (i == 0) {
        output[i] = 1;
        return;
    }
    const unsigned* p = input + 3 * i;
    const asc::std::array<unsigned, 3> previous{{p[-3], p[-2], p[-1]}};
    const asc::std::array<unsigned, 3> current{{p[0], p[1], p[2]}};
    output[i] = current != previous;
}
```

## Related Comparison Interfaces

See also the comparison operators for [variant](../../utilities/asc_std_variant/operator_not_equal.md), [string_view](../../strings/asc_std_string_view/operator_not_equal.md), [optional](../../utilities/asc_std_optional/operator_not_equal.md), [scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_not_equal.md), [complex](../../numerics/asc_std_complex/operator_not_equal.md), [philox_engine](../../numerics/asc_std_random/philox_engine_operator_not_equal.md), [uniform_real_distribution](../../numerics/asc_std_random/uniform_real_distribution_operator_not_equal.md), [uniform_real_distribution_param_type](../../numerics/asc_std_random/uniform_real_distribution_param_type_operator_not_equal.md).
