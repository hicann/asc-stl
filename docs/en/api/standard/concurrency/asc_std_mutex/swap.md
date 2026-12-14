# asc::std::swap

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

Header: `<asc/std/mutex>`, `<asc/std/shared_mutex>`.

`asc::std::swap` swaps the locks and ownership states held by two lock wrappers.

Standard semantics reference: [cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex).

## Function Prototype

```cpp
namespace asc::std {
template<class Mutex>
void swap(unique_lock<Mutex>& left, unique_lock<Mutex>& right) noexcept;
}
```

The above is provided by `<asc/std/mutex>`.

```cpp
namespace asc::std {
template<class Mutex>
void swap(shared_lock<Mutex>& left, shared_lock<Mutex>& right) noexcept;
}
```

The above is provided by `<asc/std/shared_mutex>`.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Mutex` | The same underlying mutex type associated with the two lock wrappers. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input/Output | The left lock wrapper; its mutex pointer and ownership state are swapped with right. |
| `right` | Input/Output | The right lock wrapper; the two objects and their associated underlying mutexes remain valid during the call. |

## Return Value

No return value. Only the wrappers' pointers and ownership states are swapped; no locking or unlocking is performed on the underlying mutexes.

## Constraints

- Empty lock wrappers or wrappers not holding a lock can be swapped; the operation only swaps the pointers and ownership states and does not change the lock state of the mutex itself.
- The underlying Mutex object must remain alive while the corresponding wrapper holds it, and must support the Lockable or SharedLockable operations at the execution location corresponding to the wrapper.

## Example

### SIMT programming: Exchange guards for two statistics slots

Nonmember swap transfers association and ownership, leaving next responsible for the statistics slot. See [shared guard swap](../asc_std_shared_mutex/shared_lock_swap.md) for its shared_lock overload. Threads 0 and 1 contribute the squares of their respective samples to a shared energy total in separate rounds. All lanes participate in each block barrier. Input [3,4] produces [25,0].

Launch one one-dimensional block of 32 threads. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace swap_simt {
struct Slot {
    int* flag;
    CANN_ASC_STL_SIMT_API bool try_lock() noexcept
    {
        int expected = 0;
        return asc::std::atomic_ref<int>(*flag).compare_exchange_strong(expected, 1, asc::std::memory_order_acquire, asc::std::memory_order_relaxed);
    }
    CANN_ASC_STL_SIMT_API void lock() noexcept
    {
        while (!try_lock()) {}
    }
    CANN_ASC_STL_SIMT_API void unlock() noexcept
    {
        asc::std::atomic_ref<int>(*flag).store(0, asc::std::memory_order_release);
    }
};

CANN_ASC_STL_SIMT_API void update(Slot& first, Slot& second, int* total, int* count, int value)
{
    asc::std::unique_lock<Slot> writer(first);
    asc::std::unique_lock<Slot> next(second, asc::std::defer_lock);
    asc::std::swap(writer, next);
    if (next.mutex() == &first && next.owns_lock()) {
        *total += value;
    }
}
}

__global__ void swap_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = 0;
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    swap_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            swap_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD programming: Exchange guards for two statistics slots

Nonmember swap transfers association and ownership, leaving next responsible for the statistics slot. See [shared guard swap](../asc_std_shared_mutex/shared_lock_swap.md) for its shared_lock overload. The scalar controller of one vector core accumulates valid element counts from two tiles in order. Input [3,4] produces [7,0].

Launch one vector core. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace swap_simd {
struct Slot {
    __gm__ int* flag;
    __aicore__ bool try_lock() noexcept
    {
        return asc_atomic_cas(flag, 0, 1) == 0;
    }
    __aicore__ void lock() noexcept
    {
        while (!try_lock()) {}
    }
    __aicore__ void unlock() noexcept
    {
        asc_atomic_exch(flag, 0);
    }
};

__aicore__ void update(Slot& first, Slot& second, __gm__ int* total, __gm__ int* count, int value)
{
    asc::std::unique_lock<Slot> writer(first);
    asc::std::unique_lock<Slot> next(second, asc::std::defer_lock);
    asc::std::swap(writer, next);
    if (next.mutex() == &first && next.owns_lock()) {
        *total += value;
    }
}
}

__global__ __vector__ void swap_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, 0);
    output[0] = 0;
    output[1] = 0;
    swap_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        swap_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_mutex.md)
