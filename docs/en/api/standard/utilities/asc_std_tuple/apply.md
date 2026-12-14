# asc::std::apply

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

Header: `<asc/std/tuple>`.

`asc::std::apply` expands tuple elements as arguments of a function object and invokes it.

Standard semantics reference: [cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple).

## Function Prototype

```cpp
namespace asc::std {
template<class Function, class Tuple> constexpr decltype(auto) apply(Function&& function, Tuple&& value);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Function` | The callable object type that receives the expanded tuple-like elements. |
| `Tuple` | The tuple-like argument type that provides tuple_size and get. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `function` | Input/Output | The callable object to be invoked; the elements of the tuple are expanded in order as its arguments (invoked with invoke semantics), and its call result is returned. |
| `value` | Input/Output | The tuple object expanded for the call; its elements serve in order as the call arguments, rvalue elements are moved, and moved-from elements are in a valid but unspecified state. |

## Return Value

| Return type | Description |
| --- | --- |
| `decltype(auto)` | Returns the result of invoking the function object with the tuple elements expanded. |

## Constraints

- The utility itself allocates no additional container storage; element construction, assignment, swapping, or passing into a callable body may still allocate or throw according to their own semantics, so the whole call is not guaranteed to be allocation-free on this basis.

## Example

### SIMT · Compute element counts from a shape tuple

Expand a two-dimensional shape into a product function. One thread handles each record. Input `[[3,8],[0,4]]` gives `[[24],[0]]`.

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_apply(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    const auto shape = asc::std::make_tuple(row[0], row[1]);
    output[i] = asc::std::apply([](int h, int w) { return h * w; }, shape);
}
```

### SIMD · Gather the right-hand tile of each row

Each vector core expands the row, stride and column offset in a layout tuple to compute a GM address. DMA copies the trailing eight integers of a 16-integer row to an eight-integer output row. Align both buffers to 32 bytes and launch one vector core per row.

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_tuple_tile(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const auto layout = asc::std::make_tuple(row, asc::std::size_t{16}, asc::std::size_t{8});
    const auto offset = asc::std::apply([](auto r, auto stride, auto column) { return r * stride + column; }, layout);
    __ubuf__ int tile[8];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_tuple.md)
