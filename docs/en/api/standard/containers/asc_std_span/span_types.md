# asc::std::span member types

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

These nested aliases describe the element, counts, pointers, and traversal. The fixed and dynamic specializations expose slightly different sets.

## Declaration

```cpp
using element_type = T;
using value_type = remove_const_t<T>;
using size_type = size_t;
using difference_type = ptrdiff_t;
using pointer = T*;
using reference = T&;
using iterator = pointer;
using reverse_iterator = asc::std::reverse_iterator<iterator>;
```

The fixed-extent template additionally declares:

```cpp
using const_pointer = const T*;
using const_reference = const T&;
```

## Constraints

Use `span<const T>` to make elements read-only. A const view object over mutable int still permits writing through an element reference. This implementation’s value_type removes const and retains volatile.

## Example

### SIMD programming

Each input row has eight valid entries followed by eight padding entries. Each core copies one valid row to a packed output. The helper uses the size_type and pointer from the same View, preserving the GM address space in its result. Input 0…31 produces 0…7 and 16…23.

Launch one vector core per output row and set count to the number of output rows. Use separate, 32-byte-aligned GM input and output buffers.

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

template <class View>
CANN_ASC_STL_API typename View::pointer row_start(View rows, typename View::size_type row)
{
    return rows.data() + 16 * row;
}

__global__ __vector__ void pack_strided_rows(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    using Input = asc::std::span<__gm__ unsigned>;
    Input rows(input, static_cast<Input::size_type>(count) * 16);
    const auto src = Input(row_start(rows, row), 8);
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

Each thread computes the difference between the maximum and minimum channels of one RGB pixel. The const-element span’s value_type supplies writable local values; its iterator and reference read the channels. Pixels (8, 3, 12) and (5, 5, 5) produce [9, 0].

Use a one-dimensional grid with at least `count` threads. Allocate separate input and output buffers large enough for all records.

```cpp
#include <asc/std/span>

__global__ void range_of_channels(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Pixel = asc::std::span<const unsigned, 3>;
    const Pixel channels(input + 3 * i, 3);
    Pixel::value_type low = channels.front();
    Pixel::value_type high = low;
    for (Pixel::iterator it = channels.begin(); it != channels.end(); ++it) {
        Pixel::reference v = *it;
        low = v < low ? v : low;
        high = v > high ? v : high;
    }
    output[i] = high - low;
}
```

## Related APIs

- [asc::std::span](span.md)
- [API list for this header](asc_std_span.md)
