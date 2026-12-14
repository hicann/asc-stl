# asc::std::atomic_thread_fence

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

`asc::std::atomic_thread_fence` establishes inter-thread ordering constraints on atomic memory operations at the specified scope.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Function Prototype

```cpp
namespace asc::std {
void atomic_thread_fence(memory_order order) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `order` | Input | The memory order of the fence; it establishes ordering constraints between atomic accesses for the current thread, such as acquire, release, or seq_cst. |

## Return Value

No return value.

## Constraints

- atomic_thread_fence: Host supports all standard memory_order values.
- On the device, pure SIMT supports relaxed/release, where release is a compiler barrier + asc_threadfence.

## Example

### SIMT programming: Publish or combine tile state

The pure SIMT example uses the supported relaxed compiler barrier and release device fence. Acquisition occurs on the consumer’s ready-flag load. Thread 0 writes a partial sum and publishes readiness. Thread 1 checks the ready state before reading and combining the data. Input [6,3] gives [9].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Provide two additional global integers for payload. Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_thread_fence_kernel(const int* input, int* output, void* storage, int* payload)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{0};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        asc::std::atomic_thread_fence(asc::std::memory_order_relaxed);
        payload[0] = input[0];
        asc::std::atomic_thread_fence(asc::std::memory_order_release);
        cell->store(1, asc::std::memory_order_relaxed);
    }
    asc_syncthreads();
    if (lane == 1) {
        const int ready = cell->load(asc::std::memory_order_acquire);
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
