# asc::std::atomic::storage_type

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

`asc::std::atomic::storage_type` identifies the underlying unit type held by the atomic object.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Declaration

`storage_type` is the 32-bit or 64-bit storage unit type used by the current integer or character type. The following obtains the storage type corresponding to `atomic<int>` through the public alias.

```cpp
using storage_type = asc::std::atomic<int>::storage_type;
```

## Constraints

- This alias is the integer storage type actually used by the atomic object; it must be instantiated with a `T` supported by [atomic](atomic.md).
- `bool` and 8-bit or 16-bit values use a 32-bit storage unit; 32-bit and 64-bit values use a storage unit of the corresponding width. Reading the type itself performs no atomic operation.

## Example

### SIMT programming: Track the valid tile-element count

A static assertion checks that the atomic storage can represent the public value type. Access the shared count through `atomic<int>`. Two tiles contribute their valid element counts to the same initialized counter. Input [2,3,5] gives [10].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_storage_type_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    static_assert(sizeof(Cell::storage_type) >= sizeof(Cell::value_type));
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{input[0]};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane < 2) {
        cell->fetch_add(input[lane + 1], asc::std::memory_order_relaxed);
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

- [`asc::std::atomic`](atomic.md)
- [API list for this header](asc_std_atomic.md)
