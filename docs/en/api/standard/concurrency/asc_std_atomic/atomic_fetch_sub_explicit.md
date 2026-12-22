# asc::std::atomic_fetch_sub_explicit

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

`asc::std::atomic_fetch_sub_explicit` atomically subtracts the operand and returns the value before the modification; the memory order and address space must satisfy the restrictions on this page.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Function Prototype

```cpp
namespace asc::std {
template<class T> T atomic_fetch_sub_explicit(atomic<T>* object, T value, memory_order order) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The value type stored by the atomic object. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `object` | Input/Output | Pointer to the atomic object that is read and modified. |
| `value` | Input | The operand subtracted from the current value of the atomic object; the value before the modification is returned. |
| `order` | Input | The memory order used by the read-modify-write, determining the visibility order of this operation; it can take any enumerator of memory_order. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | Returns the value before the modification. |

## Constraints

- For `atomic<bool>`, this library extension stores the XOR of the previous value and the operand.

- Atomic operations can be called in Host and AI Core SIMT programming; atomic objects shared by SIMT threads must be located in GM and initialized before concurrent access.
- `object` must point to a valid [atomic](atomic.md) object whose value type must match the template parameter `T`.
- The read-modify-write returns the value held before the operation; the form without a memory order parameter uses `memory_order_seq_cst`.

## Example

### SIMT programming: Consume a remaining tile budget

Threads 0 and 1 update the same global state in successive rounds. The first two outputs are the values before each update and the last is the final state. Input [12,3,5] gives [12,9,4].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_fetch_sub_explicit_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{input[0]};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        output[0] = asc::std::atomic_fetch_sub_explicit(cell, input[1], asc::std::memory_order_relaxed);
    }
    asc_syncthreads();
    if (lane == 1) {
        output[1] = asc::std::atomic_fetch_sub_explicit(cell, input[2], asc::std::memory_order_relaxed);
        output[2] = cell->load();
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## Related APIs

- [API list for this header](asc_std_atomic.md)
