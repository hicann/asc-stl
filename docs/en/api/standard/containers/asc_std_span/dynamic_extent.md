# asc::std::dynamic_extent, asc::std::span::extent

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

dynamic_extent marks an extent determined at runtime. extent belongs to the span type. size() gives the actual element count of each dynamic view.

## Declaration

```cpp
namespace asc::std {
inline constexpr size_t dynamic_extent = static_cast<size_t>(-1);
}

// span<T, Extent>
static constexpr size_type extent = Extent;
// span<T, dynamic_extent>
static constexpr size_type extent = dynamic_extent;

// Implicit special members of both specializations
constexpr span(const span&) noexcept = default;
constexpr span(span&&) noexcept = default;
constexpr span& operator=(const span&) noexcept = default;
constexpr span& operator=(span&&) noexcept = default;
```

## Constraints

An extent of zero denotes a fixed empty view. dynamic_extent is the maximum size_t and is a sentinel, never a count of elements to read. Copying or assigning a view copies its view state. The backing array determines element lifetime.

## Example

### SIMD programming

Copy count contiguous unsigned values, up to eight per core. dynamic_extent makes the view length a runtime value. The last core passes the remaining size in bytes to the aligned-copy functions. For input 1…11, core 0 copies 1…8 and core 1 copies only 9…11. Launch ceil(count/8) cores for a nonempty input.

Use separate 32-byte-aligned GM input and output buffers with space for at least count elements each. Only valid bytes of the last tile are written.

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_partial_tile(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    constexpr unsigned width = 8;
    const auto offset = static_cast<asc::std::size_t>(block_idx) * width;
    if (offset >= count) {
        return;
    }
    const unsigned remaining = count - offset;
    const unsigned length = remaining < width ? remaining : width;
    asc::std::span<__gm__ unsigned, asc::std::dynamic_extent> tile(input + offset, length);
    __ubuf__ unsigned staging[width];
    asc_copy_gm2ub_align(staging, tile.data(), tile.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + offset, staging, tile.size_bytes());
    asc_sync();
}
```

### SIMT programming

Each record has a valid count followed by four sample slots. One thread clamps that count to four and sums the valid prefix through a dynamic span. An empty prefix sums to zero. Records [2, 3, 5, 9, 9] and [0, 8, 7, 6, 5] produce [8, 0] using unsigned addition.

Use a one-dimensional grid with at least `count` threads. Allocate separate input and output buffers large enough for all records.

```cpp
#include <asc/std/span>

__global__ void sum_valid_samples(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned* record = input + 5 * i;
    const unsigned length = record[0] < 4 ? record[0] : 4;
    const asc::std::span<const unsigned, asc::std::dynamic_extent> values(record + 1, length);
    unsigned sum = 0;
    for (unsigned v : values) {
        sum += v;
    }
    output[i] = sum;
}
```

## Related APIs

- [asc::std::span](span.md)
- [API list for this header](asc_std_span.md)
