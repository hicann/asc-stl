# CANN_ASC_STL_HAS_SPAN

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_SPAN` to find out whether you can access a contiguous sequence of elements through `span` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

### SIMT

View a tile width and its fixed halo as a read-only range. Sum them to obtain the padded pitch. Inputs [2, 0, 7] produce [3, 1, 8].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_SPAN
#include <asc/std/span>
#endif

__global__ void select_has_span(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int extents[] = {input[row], 1};
#if CANN_ASC_STL_HAS_SPAN
    const asc::std::span<const int, 2> widths(extents);
    output[row] = widths.front() + widths.back();
#else
    output[row] = extents[0] + extents[1];
#endif
}
```

### SIMD

Each core places its GM width and a one-element halo in a local array. Use a local span when the feature is enabled, or ordinary array indexing otherwise. Broadcast the padded pitch to eight shards. Widths 2, 0 and 7 yield eight copies of 3, 1 and 8. Align output to 32 bytes.

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_SPAN
#include <asc/std/span>
#endif
#include "c_api/asc_simd.h"

__simd_vf__ inline void publish_width(__ubuf__ int* dst, int width)
{
    unsigned lanes = 8;
    const vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t value;
    asc_duplicate_scalar(value, width, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void publish_versioned_pitch(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const int extents[] = {input[row], 1};
#if CANN_ASC_STL_HAS_SPAN
    const asc::std::span<const int, 2> dimensions(extents);
    const int pitch = dimensions.front() + dimensions.back();
#else
    const int pitch = extents[0] + extents[1];
#endif
    __ubuf__ int widths[8];
    publish_width(widths, pitch);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, widths, sizeof(widths));
    asc_sync();
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
