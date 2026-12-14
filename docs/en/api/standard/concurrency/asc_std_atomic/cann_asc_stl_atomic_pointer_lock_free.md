# CANN_ASC_STL_ATOMIC_POINTER_LOCK_FREE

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

`CANN_ASC_STL_ATOMIC_POINTER_LOCK_FREE` reports the capability level of whether the corresponding atomic type always uses a lock-free implementation.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Declaration

```cpp
#define CANN_ASC_STL_ATOMIC_POINTER_LOCK_FREE 0
```

## Constraints

- This macro is fixed to `0`; the current [atomic](atomic.md) does not support pointer-type specializations.
- This macro is a compile-time constant and performs no atomic operation; reading the macro value does not depend on the object's address space.

## Example

### SIMT programming: Count compacted output elements

The capability constant is 0. The example uses atomic_uintptr_t for integer element offsets. A compile-time assertion checks the implementation’s lock-free capability constant. Two tiles contribute their valid element counts. The accumulated count becomes the element offset for the next tile. Input [5,7] gives [12].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void cann_asc_stl_atomic_pointer_lock_free_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic_uintptr_t;
    static_assert(CANN_ASC_STL_ATOMIC_POINTER_LOCK_FREE == 0);
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{0};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane < 2) {
        cell->fetch_add(static_cast<typename Cell::value_type>(input[lane]), asc::std::memory_order_relaxed);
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
