# asc::std::kill_dependency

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

Header: `<asc/std/atomic>`.

`asc::std::kill_dependency` removes the dependency-chain marking of a value without changing the value.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Function Prototype

```cpp
namespace asc::std {
template<class T> constexpr T kill_dependency(T value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The type of the input value and the return value. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The value obtained from the dependency chain; the value is returned unchanged and its dependency ordering relationship with previous evaluations is cut off. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | Returns the same value as the input while removing the dependency-chain marking of the expression. |

## Constraints

- constexpr/noexcept.
- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT programming: Publish or combine tile state

Thread 0 writes a partial sum and publishes readiness. Thread 1 checks the ready state before reading and combining the data. Input [6,3] gives [9].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Provide two additional global integers for payload. Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void kill_dependency_kernel(const int* input, int* output, void* storage, int* payload)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{0};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        payload[0] = input[0];
        cell->store(1, asc::std::memory_order_release);
    }
    asc_syncthreads();
    if (lane == 1) {
        const int tile = asc::std::kill_dependency(cell->load(asc::std::memory_order_acquire));
        output[0] = tile == 1 ? payload[0] + input[1] : -1;
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

### SIMD programming: Copy a diagnostic tile selected by a published index

A previous stage has finished publishing the data. Each input group holds 24 integers. The first integer identifies the diagnostic tile, and the last two eight-integer blocks hold the candidates. One vector core processes each group. It obtains the index with `kill_dependency` and copies the selected 32 bytes through UB to GM. Index `0` selects the first candidate and `1` the second. Other indices preserve the existing output for that group. Both GM buffers start at 32-byte-aligned addresses.

```cpp
#include <asc/std/atomic>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_diagnostic_tile(__gm__ int* input, __gm__ int* output, unsigned groups)
{
    asc_init();
    const unsigned group = block_idx;
    if (group >= groups) {
        return;
    }
    __gm__ int* record = input + 24 * static_cast<unsigned long long>(group);
    const int tile = asc::std::kill_dependency(record[0]);
    if (tile < 0 || tile > 1) {
        return;
    }
    __ubuf__ int values[8];
    asc_copy_gm2ub(values, record + 8 * (tile + 1), sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * static_cast<unsigned long long>(group), values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_atomic.md)
