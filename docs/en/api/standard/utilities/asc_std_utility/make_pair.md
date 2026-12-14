# asc::std::make_pair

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

Header: `<asc/std/utility>`.

`asc::std::make_pair` constructs a pair from two values, applying the specified type decay rules.

Standard semantics reference: [cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility).

## Function Prototype

```cpp
namespace asc::std {
template<class T1, class T2> constexpr pair<unwrap_ref_decay_t<T1>, unwrap_ref_decay_t<T2>> make_pair(T1&& left, T2&& right);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T1` | The type of the first element argument; after decay and reference unwrapping it determines the first type of the resulting pair. |
| `T2` | The type of the second element argument; after decay and reference unwrapping it determines the second type of the resulting pair. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input/Output | The source value for constructing the first member; lvalues are copied and rvalues are moved, and an rvalue ends up in a valid but unspecified state after being moved. |
| `right` | Input/Output | The source value for constructing the second member; lvalues are copied and rvalues are moved, and an rvalue ends up in a valid but unspecified state after being moved. |

## Return Value

| Return type | Description |
| --- | --- |
| `pair<unwrap_ref_decay_t<T1>, unwrap_ref_decay_t<T2>>` | Returns a new `pair` object holding the two input values. |

## Constraints

- The exception specification follows the corresponding declaration; element operations used on the device side must not throw.
- The direct free comparison entries for pair are `operator==` and `operator<`; the other relational helpers are in `rel_ops`.

## Example

### SIMT · Pack two spatial coordinates

Save a coordinate pair and compute a flat index at width eight. One thread handles each record. Input `[[2,3],[0,5]]` gives `[[19],[5]]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_make_pair(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    const auto coordinate = asc::std::make_pair(row[0], row[1]);
    output[i] = 8 * coordinate.first + coordinate.second;
}
```

### SIMD · Gather the right-hand tile of each row

Each vector core forms a pair from its row and column offset in a 16-integer row. Compute the GM address from both fields and transfer the trailing eight entries to a separate output row. Align both buffers to 32 bytes.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_pair_tile(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const auto address = asc::std::make_pair(row, asc::std::size_t{8});
    const auto offset = 16 * address.first + address.second;
    __ubuf__ int tile[8];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_utility.md)
