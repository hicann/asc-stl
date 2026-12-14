# asc::std::atomic_char8_t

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

`asc::std::atomic_char8_t` binds the specified fundamental integer or boolean type to the atomic type alias provided by the current release.

This interface is available starting from the C++20+ mode.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Declaration

```cpp
namespace asc::std {
using atomic_char8_t = atomic<char8_t>;
} // namespace asc::std
```

## Constraints

- This alias is provided starting from C++20 and depends on the language built-in type `char8_t`.
- This alias denotes an [atomic](atomic.md) object of the corresponding integer or character type; construction of the object and atomic operations can be performed in Host or AI Core SIMT programming.
- Atomic objects shared by SIMT threads must be placed in GM and initialized before concurrent access; merely declaring the alias does not access the storage.

## Example

### SIMT programming: Merge the highest category tag

Threads 0 and 1 publish nonnegative category codes from their tiles. The compare-exchange loop promotes the current code only when the new one is greater and retries using the observed code. Input [4,9] gives [9].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_char8_t_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic_char8_t;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{0};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane < 2) {
        const auto code = static_cast<typename Cell::value_type>(input[lane]);
        auto seen = cell->load(asc::std::memory_order_relaxed);
        while (seen < code && !cell->compare_exchange_weak(seen, code, asc::std::memory_order_relaxed)) {}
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
