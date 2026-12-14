# asc::std::ranges::enable_borrowed_range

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

Header: `<asc/std/span>`.

A span is registered as a borrowed range. Destroying the view object leaves its iterators valid as long as the underlying storage remains alive.

Standard semantics reference: [cppreference `span`](https://en.cppreference.com/w/cpp/header/span).

## Declaration

```cpp
namespace asc::std::ranges {
template<class T, size_t Extent>
inline constexpr bool enable_borrowed_range<asc::std::span<T, Extent>> = true;
} // namespace asc::std::ranges
```

## Constraints

The template parameter `T` is the element type, and `Extent` is the element count or `dynamic_extent`. This library provides the Boolean query in both C++17 and C++20.

## Example

### SIMD programming

Each row contains eight header fields followed by eight payload entries. The helper accepts the temporary GM payload view by value, checks enable_borrowed_range and returns its first pointer. The temporary view expires at the end of the expression. Its GM backing storage stays alive for the copy. Two input rows 0…31 yield 8…15 and 24…31.

Launch one vector core per output row and set count to the number of output rows. Use separate, 32-byte-aligned GM input and output buffers.

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

template <class Range>
CANN_ASC_STL_API auto borrowed_start(Range range)
{
    static_assert(asc::std::ranges::enable_borrowed_range<Range>);
    return range.begin();
}

__global__ __vector__ void borrow_payload(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    asc::std::span<__gm__ unsigned, 16> record(input + 16 * row, 16);
    auto payload = borrowed_start(record.last<8>());
    __ubuf__ unsigned staging[8];
    asc_copy_gm2ub(staging, payload, sizeof(staging));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, staging, sizeof(staging));
    asc_sync();
}
```

### SIMT programming

Each thread returns the index of the largest of three channels, taking the first on ties. The helper only returns an iterator for a registered borrowed range. When the temporary span expires, its iterator still points into the kernel input. Pixels (1, 3, 2) and (8, 8, 4) yield indices [1, 0].

Use a one-dimensional grid with at least `count` threads. Allocate separate input and output buffers large enough for all records.

```cpp
#include <asc/std/span>

template <class Range>
CANN_ASC_STL_API auto peak_position(Range range)
{
    static_assert(asc::std::ranges::enable_borrowed_range<Range>);
    auto best = range.begin();
    for (auto it = range.begin() + 1; it != range.end(); ++it) {
        if (*best < *it) {
            best = it;
        }
    }
    return best;
}

__global__ void select_peak_index(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned* first = input + 3 * i;
    const unsigned* peak = peak_position(asc::std::span<const unsigned, 3>(first, 3));
    output[i] = static_cast<unsigned>(peak - first);
}
```

## Related APIs

- [API list for this header](asc_std_span.md)
