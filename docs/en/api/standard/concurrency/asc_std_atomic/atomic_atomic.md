# asc::std::atomic::atomic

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

`asc::std::atomic::atomic` initializes an `atomic` object with the construction forms listed on this page.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Function Prototype

### Prototype 1

```cpp
atomic() noexcept;
```

### Prototype 2

```cpp
constexpr atomic(T value) noexcept;
```

## Parameters

### Parameters of Prototype 1

No parameters.

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Initial value of the atomic object; written during construction so the initial state is well-defined. |

## Return Value

No return value.

## Constraints

- `T` must be an integer or character type supported by [atomic](atomic.md), including `bool`; the copy constructor is deleted.
- Construction must take place in Host or AI Core SIMT programming; atomic objects shared by SIMT threads must be located in GM and constructed before concurrent access begins.
- Default construction initializes the storage to zero; construction with a value stores the passed-in value. Construction itself establishes no synchronization with other threads.

## Example

### SIMT programming: Track the valid tile-element count

First observe a default-constructed zero counter. Reconstruct it in place with the input count before another thread adds the new batch size. Input [2,3] gives [0,5].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_atomic_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        output[0] = cell->load();
        cell->~Cell();
        ::new (storage) Cell(input[0]);
    }
    asc_syncthreads();
    if (lane == 1) {
        output[1] = cell->load() + input[1];
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## Related APIs

- [API list for this header](asc_std_atomic.md)
