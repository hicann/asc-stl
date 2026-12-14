# asc::std::ranges::enable_view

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

Both fixed- and dynamic-extent spans are registered as views. Copying the view copies its pointer and extent information without copying any elements.

Standard semantics reference: [cppreference `span`](https://en.cppreference.com/w/cpp/header/span).

## Declaration

```cpp
namespace asc::std::ranges {
template<class T, size_t Extent>
inline constexpr bool enable_view<asc::std::span<T, Extent>> = true;
} // namespace asc::std::ranges
```

## Constraints

The template parameter `T` is the element type, and `Extent` is the element count or `dynamic_extent`. This library provides the Boolean query in both C++17 and C++20.

## Example

### SIMD programming

Two banks of count rows are stored consecutively in GM, eight entries per row. Each core copies one row from the second bank. The row helper accepts a view by value, checks enable_view at compile time, and returns a contiguous subview. For four input rows 0…31 and count = 2, the output holds 16…31.

Launch one vector core per output row and set count to the number of output rows. Use separate, 32-byte-aligned GM input and output buffers.

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

template <class View>
CANN_ASC_STL_API auto row_view(View input, asc::std::size_t row)
{
    static_assert(asc::std::ranges::enable_view<View>);
    return input.subspan(row * 8, 8);
}

__global__ __vector__ void gather_second_bank(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    using GlobalView = asc::std::span<__gm__ unsigned>;
    GlobalView banks(input, static_cast<asc::std::size_t>(count) * 16);
    auto src = row_view(banks, row + count);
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

Records contain three samples and a reserved slot. Each thread copies one record and clears the reserved output slot. The helper accepts a writable view by value and checks enable_view, so the write through the copied view reaches the output. Records [1, 2, 3, 9] and [4, 5, 6, 7] give [1, 2, 3, 0] and [4, 5, 6, 0].

Use a one-dimensional grid with at least `count` threads. Allocate separate input and output buffers large enough for all records.

```cpp
#include <asc/std/span>

template <class View>
CANN_ASC_STL_API void clear_reserved(View row)
{
    static_assert(asc::std::ranges::enable_view<View>);
    row.back() = 0;
}

__global__ void zero_separator(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::span<const unsigned, 4> src(input + 4 * i, 4);
    asc::std::span<unsigned, 4> dst(output + 4 * i, 4);
    for (unsigned j = 0; j < src.size(); ++j) {
        dst[j] = src[j];
    }
    clear_reserved(dst);
}
```

## Related APIs

- [API list for this header](asc_std_span.md)
