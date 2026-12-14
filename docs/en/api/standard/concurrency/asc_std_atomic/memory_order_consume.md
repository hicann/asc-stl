# asc::std::memory_order_consume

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

`asc::std::memory_order_consume` represents the atomic memory order indicated by its name.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Declaration

The following gives the complete enum declaration that the enumerators belong to; each name is an enumerator in the `asc::std` namespace.

```cpp
namespace asc::std {
enum memory_order {
    memory_order_relaxed, memory_order_consume, memory_order_acquire,
    memory_order_release, memory_order_acq_rel, memory_order_seq_cst
};
}
```

## Constraints

- All standard enumerators are provided.
- On the device side, the consume memory order is strengthened to acquire.

## Example

### SIMT programming: Publish or combine tile state

The device strengthens consume loads to acquire. Thread 0 writes a partial sum and publishes readiness. Thread 1 checks the ready state before reading and combining the data. Input [6,3] gives [9].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Provide two additional global integers for payload. Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void memory_order_consume_kernel(const int* input, int* output, void* storage, int* payload)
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
        const int ready = cell->load(asc::std::memory_order_consume);
        output[0] = ready ? payload[0] + input[1] : -1;
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## Related APIs

- [API list for this header](asc_std_atomic.md)
