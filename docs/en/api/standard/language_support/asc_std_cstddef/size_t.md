# asc::std::size_t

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

Header: `<asc/std/cstddef>`, `<asc/std/cuchar>`, `<asc/std/cwchar>`.

`asc::std::size_t` The unsigned integer result type of sizeof, used to represent object sizes in bytes.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
using ::size_t;
} // namespace asc::std
```

This prototype corresponds to the headers: `<asc/std/cstddef>`, `<asc/std/cuchar>`, `<asc/std/cwchar>`.

## Constraints

Check representability before converting wider or signed values. The underlying integer type depends on the target.

## Example

### SIMT programming: Compute a row offset in a two-dimensional tensor

The input is a contiguous integer tensor of shape `[count, 3]`. A thread reads the last element of a row. The offset is measured in elements. The row index `i` already has type `asc::std::size_t` when multiplied by the width. Rows `[1, 3, 5]` and `[2, 4, 8]` give `[5, 8]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `3 × count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void read_last_column(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::size_t width = 3;
    const asc::std::size_t base = i * width;
    output[i] = input[base + width - 1];
}
```

### SIMD programming: Copy fixed-width feature rows

Launch one core per row of eight consecutive unsigned values. The input and output each contain `rows × 8` elements, are 32-byte aligned and do not overlap. The control code uses `size_t` for the element offset of the row. The transfers take a byte count, supplied by `sizeof(tile)`. Input rows `10…17` and `18…25` are copied in the same order.

```cpp
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_feature_rows(__gm__ unsigned* input, __gm__ unsigned* output, unsigned rows)
{
    asc_init();
    const asc::std::size_t row = block_idx;
    if (row >= rows) {
        return;
    }
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t offset = row * width;
    __ubuf__ unsigned tile[width];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
