# asc::std::end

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

Header: `<asc/std/iterator>`.

`asc::std::end` obtains the one-past-the-end iterator of the range.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

`asc::std::end` is a callable object, invoked as `asc::std::end(range)`. The following queries the type of the public object and lists the summary of its call operators.

```cpp
namespace asc::std {
// Queries the type of the public object; the object and its call operators are provided by the header.
using end_object_type = decltype(::asc::std::end);
}
```

### Prototype 1

```cpp
// Excerpt of the declaration inside the callable object's type.
template<class C>
constexpr auto operator()(C& c) const
    noexcept(noexcept(c.end())) -> decltype(c.end());
```

### Prototype 2

```cpp
// Excerpt of the declaration inside the callable object's type.
template<class C>
constexpr auto operator()(const C& c) const
    noexcept(noexcept(c.end())) -> decltype(c.end());
```

### Prototype 3

```cpp
// Excerpt of the declaration inside the callable object's type.
template<class T, size_t N>
constexpr T* operator()(T (&array)[N]) const noexcept;
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `C` | The type of the array or container being queried; it must provide the corresponding range access operations. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `c` | Input/Output | Reference to the object used by "obtains the one-past-the-end iterator of the range"; the referenced object must remain valid for the duration of the call. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `C` | The type of the array or container being queried; it must provide the corresponding range access operations. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `c` | Input | Reference to the object used by "obtains the one-past-the-end iterator of the range"; the referenced object must remain valid for the duration of the call. |

### Parameters of Prototype 3

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The element type of the built-in array. |
| `N` | The type or compile-time value representing the element count, dimension, bit width, or index, as determined by the declaration. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `array` | Input/Output | Reference to the object used by "obtains the one-past-the-end iterator of the range"; the referenced object must remain valid for the duration of the call. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `decltype(c.end())` | Returns the one-past-the-end iterator of the range. |
| Prototype 2 | `decltype(c.end())` | Returns the one-past-the-end iterator of the range. |
| Prototype 3 | `T*` | Returns the one-past-the-end iterator of the range. |

## Constraints

- The container form requires the corresponding const or non-const member access expression to be valid; the built-in array form preserves the element type and const qualification.
- The iterator returned by the object does not own the range; the underlying container or array must remain valid while it is in use.

## Example

### SIMD programming: Locate a tile boundary

Access the same tile through a built-in array, a container and its const view. All reads remain inside the valid range. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [5].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/array>

namespace end_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    asc::std::array<int, 4> tile{{row[0], row[1], row[2], row[3]}};
    const auto& view = tile;
    const auto raw = asc::std::end(row);
    const auto live = asc::std::end(tile);
    const auto read = asc::std::end(view);
    return *(raw - 1) == *(live - 1) ? *(read - 1) : -1;
}
}

__global__ __vector__ void end_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    __ubuf__ int staged[8];
    int sum = 0;
    const unsigned paired = tiles - tiles % 2;
    for (unsigned tile = 0; tile < paired; tile += 2) {
        asc_copy_gm2ub(staged, input + 4ULL * tile, sizeof(staged));
        asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);
        for (unsigned half = 0; half < 2; ++half) {
            int row[4];
            for (unsigned j = 0; j < 4; ++j) { row[j] = staged[4 * half + j]; }
            sum += end_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += end_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Locate a tile boundary

Access the same tile through a built-in array, a container and its const view. All reads remain inside the valid range. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [3,2].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include <asc/std/array>
#include "simt_api/asc_simt.h"

namespace end_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    asc::std::array<int, 4> tile{{row[0], row[1], row[2], row[3]}};
    const auto& view = tile;
    const auto raw = asc::std::end(row);
    const auto live = asc::std::end(tile);
    const auto read = asc::std::end(view);
    return *(raw - 1) == *(live - 1) ? *(read - 1) : -1;
}
}

__global__ void end_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = end_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
