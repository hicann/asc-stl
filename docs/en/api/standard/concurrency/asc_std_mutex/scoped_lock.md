# asc::std::scoped_lock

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

`asc::std::scoped_lock` manages a caller-provided lock over the object's lifetime.

Standard semantics reference: [cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex).

## Declaration

### Prototype 1

```cpp
namespace asc::std {
template<class ...MutexTypes> class scoped_lock;
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class Mutex> class scoped_lock<Mutex>;
} // namespace asc::std
```

## Constraints

- Device-side spin waiting must guarantee that the lock holder can make progress concurrently; a waiter must not continuously occupy the same scheduling group and thereby prevent the holder from executing. Custom Mutex types must satisfy the forward-progress guarantee of the corresponding execution model.

- All specializations delete copy construction and copy assignment. `scoped_lock<>` holds no locks.
- Ordinary construction calls `lock()` for one mutex. For multiple distinct mutexes it calls `try_lock()` on each in turn, releasing the locks acquired in that attempt and retrying on failure. These `try_lock()` calls must not throw.
- For `adopt_lock`, the caller must already hold all supplied locks. Destruction calls `unlock()` on each held mutex.
- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT programming: Reserve statistics and count slots together

The example uses the zero-slot, single-slot, two-slot and adopted two-slot forms in distinct stages. Threads 0 and 1 contribute the squares of their respective samples to a shared energy total in separate rounds. All lanes participate in each block barrier. Input [3,4] produces [28,2].  The second word counts completed batches. Each update adds the running batch count to the total.

Launch one one-dimensional block of 32 threads. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace scoped_lock_simt {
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
    asc::std::scoped_lock<> no_slots;
    {
        asc::std::scoped_lock<Slot> one(first);
        *total += value;
    }
    if (asc::std::try_lock(first, second) == -1) {
        asc::std::scoped_lock<Slot, Slot> both(asc::std::adopt_lock, first, second);
        *count += 1;
    }
    {
        asc::std::scoped_lock<Slot, Slot> both(first, second);
        *total += *count;
    }
}
}

__global__ void scoped_lock_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = 0;
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    scoped_lock_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            scoped_lock_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD programming: Reserve statistics and count slots together

The example uses the zero-slot, single-slot, two-slot and adopted two-slot forms in distinct stages. The scalar controller of one vector core accumulates valid element counts from two tiles in order. Input [3,4] produces [10,2].  The second word counts completed batches. Each update adds the running batch count to the total.

Launch one vector core. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace scoped_lock_simd {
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
    asc::std::scoped_lock<> no_slots;
    {
        asc::std::scoped_lock<Slot> one(first);
        *total += value;
    }
    if (asc::std::try_lock(first, second) == -1) {
        asc::std::scoped_lock<Slot, Slot> both(asc::std::adopt_lock, first, second);
        *count += 1;
    }
    {
        asc::std::scoped_lock<Slot, Slot> both(first, second);
        *total += *count;
    }
}
}

__global__ __vector__ void scoped_lock_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, 0);
    output[0] = 0;
    output[1] = 0;
    scoped_lock_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        scoped_lock_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_mutex.md)
