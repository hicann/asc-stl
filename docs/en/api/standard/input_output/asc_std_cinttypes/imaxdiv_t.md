# asc::std::imaxdiv_t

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

Include `<asc/std/cinttypes>`.

`asc::std::imaxdiv_t` is the result of `imaxdiv`. Both fields have type `intmax_t`: `quot` holds the quotient and `rem` the remainder.

## Declaration

```cpp
namespace asc::std {
struct imaxdiv_t {
    intmax_t quot;
    intmax_t rem;
};
} // namespace asc::std
```

## Constraints

quot holds the quotient truncated toward zero and rem holds the signed remainder. For a representable quotient and nonzero divisor, quot × denominator + rem reconstructs the numerator.

## Example

### SIMD programming: transpose a grid of contiguous tiles

The input contains two rows of three tiles, each with eight consecutive floats. Launch six vector cores, one per input tile. In each core's control code, dividing its input tile index by 3 yields an `asc::std::imaxdiv_t` with the row in `quot` and the column in `rem`. The transposed grid has three rows and two columns, so the output tile index is `rem * 2 + quot`. Copy the tile through UB to that location.

`input` and `output` are separate 32-byte-aligned GM buffers of 48 floats each. Input tiles A, B, C, D, E, F produce A, D, B, E, C, F. Each tile retains the order of its eight values.

```cpp
#include <asc/std/cinttypes>
#include "c_api/asc_simd.h"

__global__ __vector__ void transpose_tile_grid(__gm__ float* input, __gm__ float* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    const asc::std::imaxdiv_t cell = asc::std::imaxdiv(tile, 3);
    const auto target = cell.rem * 2 + cell.quot;

    __ubuf__ float values[tile_size];
    asc_copy_gm2ub(values, input + tile * tile_size, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + target * tile_size, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [A SIMT thread reads quot and rem from the same result type to locate a pixel.](imaxdiv.md)
- [API list for this header](asc_std_cinttypes.md)
