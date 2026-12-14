# asc::std::mdspan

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

Header: `<asc/std/mdspan>`.

`asc::std::mdspan` associates a multidimensional data handle, extents, a layout, and an accessor in a non-owning way.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Declaration

```cpp
namespace asc::std {
template<class Element, class Extents, class Layout = layout_right,
    class Accessor = default_accessor<Element>>
class mdspan;
}
```

## Constraints

- `Element` must be a non-array, non-abstract type and must agree with `Accessor::element_type`; `Extents` must be an `extents` specialization.
- `Layout` must provide a `mapping` type for the selected dimensions; the accessor determines the data handle, reference, and access rules.
- Starting from C++17, the one-dimensional `operator[]` and the access forms that keep indices in an `array`/`span` are provided; the multi-argument `operator[]` is available only when the language mode is higher than C++20 and `__cpp_multidimensional_subscript >= 202110L`.
- In C++17 and C++20, the `operator()` extension can be used to access elements with per-dimension subscripts; in that form the number of subscripts must equal the number of dimensions.
- The view does not take ownership of the storage. During access, the storage must be valid and cover the range required by the layout mapping and the accessor; a layout with gaps may require more storage than the number of logical elements.
- Host, AI Core SIMD programming, and AI Core SIMT programming support plain pointers; the validity of other address spaces and handles is defined by the accessor.

## Example

### SIMT

One thread handles each tile. Each tile has a 2×3 logical shape with a physical row pitch of four ints. The trailing 99 or 88 is padding and must not contribute. Sum the two entries in the final column. Inputs [1,2,3,99,4,5,6,99], [10,20,30,88,40,50,60,88] yield [9, 90].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_mdspan(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, 2, 3>;
    using View = asc::std::mdspan<const int, Shape, asc::std::layout_stride>;
    const asc::std::array<int, 2> strides{{4, 1}};
    const View::mapping_type pitch(Shape{}, strides);
    const View tile(input + 8 * row, pitch);
    output[row] = tile(0, 2) + tile(1, 2);
}
```

### SIMD

Each core reads the final channels of two GM rows, sums them through a local 2×1 view, and broadcasts the value to eight shards. The input row pitch is four. Final channels 3 and 6 produce eight copies of 9. Align output to 32 bytes.

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_channel_sum(__ubuf__ int* dst, int sum)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t value;
    asc_duplicate_scalar(value, sum, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void publish_channel_sum(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const int channels[] = {input[8 * row + 2], input[8 * row + 6]};
    const asc::std::mdspan<const int, asc::std::extents<int, 2, 1>> view(channels);
    __ubuf__ int sums[8];
    fill_channel_sum(sums, view(0, 0) + view(1, 0));
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, sums, sizeof(sums));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_mdspan.md)

[Complete usage example](../../../../../../examples/standard/mdspan_matrix/README_en.md).
