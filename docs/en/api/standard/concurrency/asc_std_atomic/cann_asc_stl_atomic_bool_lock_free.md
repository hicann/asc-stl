# CANN_ASC_STL_ATOMIC_BOOL_LOCK_FREE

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

`CANN_ASC_STL_ATOMIC_BOOL_LOCK_FREE` reports the capability level of whether the corresponding atomic type always uses a lock-free implementation.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Declaration

```cpp
#define CANN_ASC_STL_ATOMIC_BOOL_LOCK_FREE 2
```

## Constraints

- This macro is fixed to `2`, indicating that the corresponding integer or character atomic type always uses a lock-free implementation.
- This macro is a compile-time constant; for the language conditions of the corresponding atomic type, where operations may be called, and the GM storage requirements, see [atomic](atomic.md).

## Example

### SIMT programming: Publish an out-of-range flag

A compile-time assertion checks the implementation’s lock-free capability constant. Threads 0 and 1 inspect their channel indices. A negative index raises the shared error flag. Input [1,-1] gives [1].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void cann_asc_stl_atomic_bool_lock_free_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic_bool;
    static_assert(CANN_ASC_STL_ATOMIC_BOOL_LOCK_FREE == 2);
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{false};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane < 2 && input[lane] < 0) {
        cell->store(true, asc::std::memory_order_relaxed);
    }
    asc_syncthreads();
    if (lane == 0) {
        output[0] = static_cast<int>(cell->load(asc::std::memory_order_relaxed));
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## Related APIs

- [API list for this header](asc_std_atomic.md)
