# asc::std::span::first, last, subspan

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

first returns a prefix, last a suffix, and subspan a slice starting at an offset. Each result still refers to the original storage.

## Declaration

```cpp
template<size_t Count> constexpr span<T, Count> first() const noexcept;
constexpr span<T, dynamic_extent> first(size_type count) const noexcept;
template<size_t Count> constexpr span<T, Count> last() const noexcept;
constexpr span<T, dynamic_extent> last(size_type count) const noexcept;
template<size_t Offset, size_t Count = dynamic_extent> constexpr auto subspan() const noexcept;
constexpr span<T, dynamic_extent> subspan(size_type offset, size_type count = dynamic_extent) const noexcept;
```

## Constraints

Count is an element count, and Offset is measured from the start. offset may equal size(); an explicit count must fit within size()−offset. Omitting the count takes the remaining suffix. A template subspan has static extent Count when specified. With an omitted Count, a fixed source of extent N gives N−Offset, while a dynamic source gives dynamic_extent. Check runtime bounds before calling on device.

## Example

### SIMD programming

Each input row has 24 unsigned values, with eight halo values at either end. Keep the eight interior values. Each core takes the fixed subspan<8, 8>() of its row and copies it. For rows 0…23 and 24…47, the output rows are 8…15 and 32…39.

Launch one vector core per output row and set count to the number of output rows. Use separate, 32-byte-aligned GM input and output buffers.

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__global__ __vector__ void strip_tile_halos(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    asc::std::span<__gm__ unsigned, 24> padded(input + 24 * row, 24);
    auto src = padded.subspan<8, 8>();
    __ubuf__ unsigned staging[8];
    asc::std::span<__ubuf__ unsigned, 8> buffer(staging, 8);
    asc_copy_gm2ub(buffer.data(), src.data(), buffer.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, buffer.data(), buffer.size_bytes());
    asc_sync();
}
```

### SIMT programming

Each thread reads four unsigned entries: a lower limit, two samples and an upper limit. The lower limit must not exceed the upper limit. first and last select the bounds, and a runtime subspan selects the samples to clamp. Input [2, 1, 9, 7, 0, 3, 4, 8] produces [2, 7] and [3, 4].

Use a one-dimensional grid with at least `count` threads. Allocate separate input and output buffers large enough for all records.

```cpp
#include <asc/std/span>

__global__ void trim_sample_groups(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::span<const unsigned, 4> group(input + 4 * i, 4);
    const auto lower = group.first<1>().front();
    const auto upper = group.last(1).front();
    const auto samples = group.subspan(1, 2);
    for (unsigned j = 0; j < samples.size(); ++j) {
        const unsigned value = samples[j];
        output[2 * i + j] = value < lower ? lower : (value > upper ? upper : value);
    }
}
```

For a view `v`, use `v.first<2>()`, `v.last<2>()` or `v.subspan<1, 2>()` for a fixed result extent. The runtime forms `v.first(n)`, `v.last(n)` and `v.subspan(offset, n)` return dynamic views. Omitting the count in `v.subspan<Offset>()` or `v.subspan(offset)` selects the remainder. An offset equal to the size produces an empty view.

## Related APIs

- [asc::std::span](span.md)
- [API list for this header](asc_std_span.md)
