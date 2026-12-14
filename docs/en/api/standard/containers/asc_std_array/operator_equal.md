# `asc::std::operator==` (array)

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

All corresponding elements compare equal.

## Function Prototype

Declared in namespace `asc::std`.

```cpp
template<class T, size_t Size>
constexpr bool operator==(const array<T, Size>& left, const array<T, Size>& right);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | Left operand of the comparison; the comparison does not modify it. |
| `right` | Input | Right operand of the comparison; the comparison does not modify it. |

`T` is the element type, and `Size` is the number of elements, identical for both sides.

## Return Value

Returns a `bool`. Two empty arrays compare equal.

## Constraints

The comparison uses element `==`. No elements are read from a zero-length array.

## Example

### SIMD: mask a selected tile

Each core compares the two tile coordinates with `operator==` in its control code. The vector function fills the mask for that tile.

Arrange four tiles in two rows and two columns, with eight floats per tile. Launch four cores in row-major order. Each core stores its row and column in `position`. Both coordinates must match for `position == selected` to be true. The call to `asc_duplicate_scalar` fills the selected tile with zeros and the other tiles with ones.

The 32-byte-aligned `mask` buffer holds 32 floats in tile order. Rows and columns start at zero. Selecting `(0, 1)` sets `mask[8]` through `mask[15]` to zero and every other element to one.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

constexpr unsigned tile_size = 8;

__simd_vf__ inline void fill_tile(__ubuf__ float* tile, float weight)
{
    unsigned count = tile_size;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values;
    asc_duplicate_scalar(values, weight, active);
    asc_storealign(tile, values, active);
}

__global__ __vector__ void make_tile_mask(__gm__ float* mask, unsigned selected_row, unsigned selected_col)
{
    asc_init();
    constexpr unsigned tiles_per_row = 2;
    const unsigned tile = block_idx;
    const asc::std::array<unsigned, 2> position{{tile / tiles_per_row, tile % tiles_per_row}};
    const asc::std::array<unsigned, 2> selected{{selected_row, selected_col}};
    const float weight = (position == selected) ? 0.0f : 1.0f;

    __ubuf__ float local_mask[tile_size];
    fill_tile(local_mask, weight);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(mask + tile * tile_size, local_mask, sizeof(local_mask));
    asc_sync();
}
```

### SIMT: build a pixel mask for a color key

Each thread compares the three `unsigned` channels of one pixel with the green color key `[0, 255, 0]`. It writes one only when all three channels match. The `rgb` buffer holds `3 × pixels` elements and `mask` holds `pixels` elements. Launch at least `pixels` threads. Input `[0, 255, 0, 0, 254, 0]` produces `[1, 0]`.

```cpp
#include <asc/std/array>

__global__ void mark_green_pixels(const unsigned* rgb, unsigned* mask, unsigned pixels)
{
    const unsigned pixel = blockIdx.x * blockDim.x + threadIdx.x;
    if (pixel >= pixels) {
        return;
    }
    const auto base = static_cast<asc::std::size_t>(pixel) * 3;
    const asc::std::array<unsigned, 3> color{{rgb[base], rgb[base + 1], rgb[base + 2]}};
    const asc::std::array<unsigned, 3> green{{0, 255, 0}};
    mask[pixel] = (color == green) ? 1u : 0u;
}
```

## Related Comparison Interfaces

See also the comparison operators for [variant](../../utilities/asc_std_variant/operator_equal.md), [string_view](../../strings/asc_std_string_view/operator_equal.md), [optional](../../utilities/asc_std_optional/operator_equal.md), [pair](../../utilities/asc_std_utility/pair_operator_equal.md), [scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_equal.md), [complex](../../numerics/asc_std_complex/operator_equal.md), [philox_engine](../../numerics/asc_std_random/philox_engine_operator_equal.md), [uniform_real_distribution](../../numerics/asc_std_random/uniform_real_distribution_operator_equal.md), [uniform_real_distribution_param_type](../../numerics/asc_std_random/uniform_real_distribution_param_type_operator_equal.md).
