# asc::std::try_lock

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

`asc::std::try_lock` tries to acquire multiple caller-provided locks in order and returns the position of the failure.

Standard semantics reference: [cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex).

## Function Prototype

```cpp
namespace asc::std {
template<class... Mutexes> int try_lock(Mutexes&... mutexes);
}
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Mutexes...` | Two or more mutex types that satisfy the Lockable requirements at the current execution location and whose operations do not throw. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutexes...` | Input/Output | Valid mutex objects given in the order they are tried; on failure, the locks acquired by this call are rolled back, and locks originally held by other participants are not affected. |

## Return Value

Returns int. -1 when all acquisitions succeed; on failure, returns the zero-based index of the first mutex whose acquisition failed, and releases all locks previously acquired by this call.

## Constraints

- The parameter pack contains at least two Mutex objects; each object must support try_lock() and unlock() at the applicable execution location, and these operations must not throw; on failure, the locks acquired by this call are released.

- asc::std::try_lock on two or more explicit non-throwing Device Lockable objects: tries in parameter order, returns -1 on success, and on failure returns the zero-based index and rolls back all locks previously acquired.
- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT programming: Try to reserve two output slots

When both slots are available the result is -1. A busy second slot yields 1 and rolls back the first reservation. Threads 0 and 1 contribute the squares of their respective samples to a shared energy total in separate rounds. All lanes participate in each block barrier. Input [3,4,0] produces [25,0]. A final input of 1 marks the second slot as reserved by the scheduler. Input [3,4,1] gives [0,4]. On failure the second word accumulates one plus the index of the first unavailable slot.

Launch one one-dimensional block of 32 threads. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace try_lock_simt {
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
    const int index = asc::std::try_lock(first, second);
    if (index == -1) {
        *total += value;
        second.unlock();
        first.unlock();
    } else {
        *count += index + 1;
    }
}
}

__global__ void try_lock_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = input[2];
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    try_lock_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            try_lock_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD programming: Try to reserve two output slots

When both slots are available the result is -1. A busy second slot yields 1 and rolls back the first reservation. The scalar controller of one vector core accumulates valid element counts from two tiles in order. Input [3,4,0] produces [7,0]. A final input of 1 marks the second slot as reserved by the scheduler. Input [3,4,1] gives [0,4]. On failure the second word accumulates one plus the index of the first unavailable slot.

Launch one vector core. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace try_lock_simd {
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
    const int index = asc::std::try_lock(first, second);
    if (index == -1) {
        *total += value;
        second.unlock();
        first.unlock();
    } else {
        *count += index + 1;
    }
}
}

__global__ __vector__ void try_lock_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, input[2]);
    output[0] = 0;
    output[1] = 0;
    try_lock_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        try_lock_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_mutex.md)
