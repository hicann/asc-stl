# assert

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

Include `<asc/std/cassert>`.

`assert(expression)` checks an expression that can be used as a Boolean condition. With assertions enabled, a true condition lets execution continue. A false condition reports an assertion failure and aborts the process on the host through the system’s `<assert.h>`. On the device it stops the current kernel.

## Declaration

The macro takes one condition and yields a `void` expression. Its call syntax is shown below.

```cpp
assert(expression)
```

## Constraints

Each inclusion of `<asc/std/cassert>` uses the current definition of `NDEBUG`. After changing `NDEBUG`, include the header again to configure subsequent assertions. An enabled assertion evaluates its condition once. Defining `NDEBUG` skips the condition entirely. Keep assignments and calls needed for normal execution outside the assertion. Enclose a condition containing a top-level comma in parentheses.

## Example

### SIMD programming · pack strided feature rows

Each input row holds eight valid floats and begins `stride` elements after the previous row. Use separate 32-byte-aligned input and output buffers and launch one core per row. The control code checks that the stride is at least eight and divisible by eight before copying the row to the packed output with `asc_copy_gm2ub` and `asc_copy_ub2gm`.

```cpp
#include <asc/std/cassert>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void pack_rows(__gm__ float* src, __gm__ float* dst, unsigned stride)
{
    constexpr unsigned width = 8;
    const bool valid_stride = stride >= width && stride % width == 0;
    assert(valid_stride);
    if (!valid_stride) {
        return;
    }

    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    __ubuf__ float tile[width];
    asc_copy_gm2ub(tile, src + row * stride, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(dst + row * width, tile, sizeof(tile));
    asc_sync();
}
```

For two rows with `stride = 16` and values `0…7` and `16…23` at their starts, the output is `[0…7, 16…23]`. An invalid stride triggers the enabled assertion. With `NDEBUG`, the explicit branch still returns before the copy.

### SIMT programming · gather feature values

The `features` buffer holds `feature_count` floats. The separate `indices` and `output` buffers each have `count` elements. Launch at least `count` threads in one dimension. Each thread checks one index so an invalid index produced upstream can be diagnosed in a debug build.

```cpp
#include <asc/std/cassert>
#include <asc/std/cstddef>

__global__ void gather_features(const float* features, const unsigned* indices,
                                float* output, unsigned feature_count, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned index = indices[i];
    assert(index < feature_count);
    output[i] = index < feature_count ? features[index] : 0.0f;
}
```

With `features = [0.5, 2, 4]` and `indices = [2, 0]`, the output is `[4, 0.5]`. An index of 3 fails an enabled assertion. With `NDEBUG`, that position receives 0 without reading `features[3]`.

## Related APIs

- [API list for this header](asc_std_cassert.md)
