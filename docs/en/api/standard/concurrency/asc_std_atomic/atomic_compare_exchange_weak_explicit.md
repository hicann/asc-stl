# asc::std::atomic_compare_exchange_weak_explicit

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

`asc::std::atomic_compare_exchange_weak_explicit` attempts to compare and exchange the current value and is allowed to report spurious failure to fit retry loops; the memory order and address space must satisfy the restrictions on this page.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Function Prototype

```cpp
namespace asc::std {
template<class T> bool atomic_compare_exchange_weak_explicit(atomic<T>* object, T* expected, T desired, memory_order success, memory_order failure) noexcept;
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
| `object` | Input/Output | Points to a live atomic object that satisfies the type alignment; this operation modifies its atomic state according to the specified memory order. |
| `expected` | Input/Output | Provides the address of the expected value or target value; on comparison failure the function writes the observed current atomic value into `*expected`; the weak form allows spurious failure (it may return `false` even when the values are equal), while the strong form does not allow spurious failure. |
| `desired` | Input | The target value written into the atomic object when the comparison is equal. |
| `success` | Input | The memory order used by the success branch of the compare-exchange, constraining the visibility order of the exchange write. |
| `failure` | Input | The memory order used by the failure branch (read-only) of the compare-exchange; it must not be release or acq_rel, and must not be stronger than success. |
## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` when the exchange is completed; returns `false` on comparison failure or spurious failure (which can occur even when the values are equal). |

## Constraints

- Atomic operations can be called in Host and AI Core SIMT programming; atomic objects shared by SIMT threads must be located in GM and initialized before concurrent access.
- `object` must point to a valid [atomic](atomic.md) object whose value type must match the template parameter `T`.
- On comparison failure the observed current value is written back to `expected`; the caller must provide a writable expected-value object that remains valid for the duration of the call.
- In the two-memory-order-parameter form, `failure` must not be `memory_order_release` or `memory_order_acq_rel`, and must not be stronger than the success memory order.

## Example

### SIMT programming: Claim a pending tile

The first input is the current tile state. An initial mismatched expectation records failure and the observed state. The corrected expectation then claims the tile. Input [2,7] gives [0,2,7].

Launch one one-dimensional block of 32 threads. Provide separate global storage sized to sizeof(Cell) and aligned to alignof(Cell). Thread 0 constructs the object before the block synchronizes and begins using it.

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_compare_exchange_weak_explicit_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{input[0]};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        int expected = -1;
        output[0] = asc::std::atomic_compare_exchange_weak_explicit(cell, &expected, input[1], asc::std::memory_order_acq_rel, asc::std::memory_order_acquire);
        output[1] = expected;
        while (!asc::std::atomic_compare_exchange_weak_explicit(cell, &expected, input[1], asc::std::memory_order_acq_rel, asc::std::memory_order_acquire)) {}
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
