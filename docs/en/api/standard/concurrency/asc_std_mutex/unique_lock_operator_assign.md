# asc::std::unique_lock::`operator=`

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

Header: `<asc/std/mutex>`.

`asc::std::unique_lock::operator=` updates the object with the selected assignment overload and returns the specified result.

Standard semantics reference: [cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex).

## Function Prototype

Member of: [`asc::std::unique_lock`](unique_lock.md).

```cpp
// Excerpt of the declaration inside the asc::std::unique_lock class; template parameters and other members are provided by the owning class.
unique_lock<Mutex>& operator=(unique_lock<Mutex>&& other) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | The lock wrapper moved from; the lock originally held by this object is released first, then the mutex association and ownership are transferred. The source object becomes empty and holds no lock; copy assignment is deleted. |

## Return Value

| Return type | Description |
| --- | --- |
| `unique_lock<Mutex> &` | Returns a reference to the updated current object, which can continue to be used for assignment or compound operations. |

## Constraints

- `unique_lock<Mutex>`: mutex_type, default/plain/defer/try/adopt constructors, deleted copy, move construction/assignment, and destructor.
- lock/try_lock/unlock/swap/release/mutex/owns_lock/operator bool and the non-member swap on valid states.
- The explicit non-throwing Device Lockable domain.
- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT programming: Move a held slot into the write stage

Move assignment releases the destination's old slot and adopts the source slot. The example checks that the source is empty and the old slot can be reserved again. Threads 0 and 1 contribute the squares of their respective samples to a shared energy total in separate rounds. All lanes participate in each block barrier. Input [3,4] produces [25,0].

Launch one one-dimensional block of 32 threads. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace unique_lock_operator_assign_simt {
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
    asc::std::unique_lock<Slot> writer(second);
    asc::std::unique_lock<Slot> source(first);
    writer = asc::std::move(source);
    if (!source.owns_lock() && writer.mutex() == &first && second.try_lock()) {
        *total += value;
        second.unlock();
    }
}
}

__global__ void unique_lock_operator_assign_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = 0;
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    unique_lock_operator_assign_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            unique_lock_operator_assign_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD programming: Move a held slot into the write stage

Move assignment releases the destination's old slot and adopts the source slot. The example checks that the source is empty and the old slot can be reserved again. The scalar controller of one vector core accumulates valid element counts from two tiles in order. Input [3,4] produces [7,0].

Launch one vector core. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace unique_lock_operator_assign_simd {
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
    asc::std::unique_lock<Slot> writer(second);
    asc::std::unique_lock<Slot> source(first);
    writer = asc::std::move(source);
    if (!source.owns_lock() && writer.mutex() == &first && second.try_lock()) {
        *total += value;
        second.unlock();
    }
}
}

__global__ __vector__ void unique_lock_operator_assign_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, 0);
    output[0] = 0;
    output[1] = 0;
    unique_lock_operator_assign_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        unique_lock_operator_assign_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## Related APIs

- [`asc::std::unique_lock`](unique_lock.md)
- [API list for this header](asc_std_mutex.md)
