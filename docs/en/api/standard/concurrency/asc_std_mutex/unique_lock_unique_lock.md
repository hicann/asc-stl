# asc::std::unique_lock::unique_lock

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

`asc::std::unique_lock::unique_lock` initializes a `unique_lock` object with the constructor form listed on this page.

Standard semantics reference: [cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex).

## Function Prototype

### Prototype 1

```cpp
explicit unique_lock(Mutex& mutex);
```

### Prototype 2

```cpp
unique_lock(Mutex& mutex, adopt_lock_t tag) noexcept;
```

### Prototype 3

```cpp
unique_lock(Mutex& mutex, defer_lock_t tag) noexcept;
```

### Prototype 4

```cpp
unique_lock(Mutex& mutex, try_to_lock_t tag);
```

### Prototype 5

```cpp
unique_lock(unique_lock<Mutex>&& mutex) noexcept;
```

### Prototype 6

```cpp
constexpr unique_lock() noexcept;
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The mutex object to be associated; it is locked at construction, and the lock ownership is held by this object. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The mutex object whose lock is already held by the current thread; after construction, this object takes over the lock ownership. |
| `tag` | Input | The adopt_lock_t tag, written as asc::std::adopt_lock; indicates taking over the lock already held by the calling thread. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The mutex object to be associated but not locked at construction; after construction, no lock is held yet. |
| `tag` | Input | The defer_lock_t tag, written as asc::std::defer_lock; indicates deferring the lock. |

### Parameters of Prototype 4

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The mutex object to be locked; at construction, try_lock is used to attempt to acquire the lock without blocking. |
| `tag` | Input | The try_to_lock_t tag, written as asc::std::try_to_lock; indicates trying to lock without blocking. |

### Parameters of Prototype 5

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | Another unique_lock object move-constructed from; after the move, it is no longer associated with a mutex and holds no lock. |

### Parameters of Prototype 6

No parameters.

## Return Value

No return value.

## Constraints

- `unique_lock<Mutex>`: mutex_type, default/plain/defer/try/adopt constructors, deleted copy, move construction/assignment, and destructor.
- lock/try_lock/unlock/swap/release/mutex/owns_lock/operator bool and the non-member swap on valid states.
- The explicit non-throwing Device Lockable domain.
- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT programming: Construct guards for tile processing stages

The guards demonstrate default, direct, move, deferred, adopted and attempted construction. Threads 0 and 1 contribute the squares of their respective samples to a shared energy total in separate rounds. All lanes participate in each block barrier. Input [3,4,0] produces [25,2]. A final input of 1 marks the second slot as reserved by the scheduler. Input [3,4,1] gives [25,0]. The second word counts successful acquisitions of the second slot.

Launch one one-dimensional block of 32 threads. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace unique_lock_unique_lock_simt {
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
    using Guard = asc::std::unique_lock<Slot>;
    Guard spare;
    {
        Guard direct(first);
        Guard moved(asc::std::move(direct));
        *total += value;
    }
    Guard deferred(first, asc::std::defer_lock);
    deferred.lock();
    deferred.unlock();
    first.lock();
    Guard adopted(first, asc::std::adopt_lock);
    Guard attempted(second, asc::std::try_to_lock);
    if (!spare && attempted) {
        *count += 1;
    }
}
}

__global__ void unique_lock_unique_lock_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = input[2];
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    unique_lock_unique_lock_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            unique_lock_unique_lock_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD programming: Construct guards for tile processing stages

The guards demonstrate default, direct, move, deferred, adopted and attempted construction. The scalar controller of one vector core accumulates valid element counts from two tiles in order. Input [3,4,0] produces [7,2]. A final input of 1 marks the second slot as reserved by the scheduler. Input [3,4,1] gives [7,0]. The second word counts successful acquisitions of the second slot.

Launch one vector core. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace unique_lock_unique_lock_simd {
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
    using Guard = asc::std::unique_lock<Slot>;
    Guard spare;
    {
        Guard direct(first);
        Guard moved(asc::std::move(direct));
        *total += value;
    }
    Guard deferred(first, asc::std::defer_lock);
    deferred.lock();
    deferred.unlock();
    first.lock();
    Guard adopted(first, asc::std::adopt_lock);
    Guard attempted(second, asc::std::try_to_lock);
    if (!spare && attempted) {
        *count += 1;
    }
}
}

__global__ __vector__ void unique_lock_unique_lock_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, input[2]);
    output[0] = 0;
    output[1] = 0;
    unique_lock_unique_lock_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        unique_lock_unique_lock_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_mutex.md)
