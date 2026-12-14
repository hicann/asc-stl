# asc::std::shared_lock::shared_lock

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

Header: `<asc/std/shared_mutex>`.

`asc::std::shared_lock::shared_lock` creates an empty guard, moves ownership from another guard, or associates a mutex using immediate, deferred, try, or adopt locking.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

### Prototype 1

```cpp
explicit shared_lock(Mutex& mutex);
```

### Prototype 2

```cpp
shared_lock(Mutex& mutex, adopt_lock_t tag) noexcept;
```

### Prototype 3

```cpp
shared_lock(Mutex& mutex, defer_lock_t tag) noexcept;
```

### Prototype 4

```cpp
shared_lock(Mutex& mutex, try_to_lock_t tag);
```

### Prototype 5

```cpp
shared_lock(shared_lock<Mutex>&& other) noexcept;
```

### Prototype 6

```cpp
shared_lock() noexcept = default;
```

Copy construction is deleted in this class.

```cpp
shared_lock(const shared_lock&) = delete;
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The shared mutex object to be associated; a shared lock is acquired on it at construction, and the lock ownership is held by this object. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The shared mutex object whose shared lock is already held by the current thread; after construction, this object takes over the lock ownership. |
| `tag` | Input | The adopt_lock_t tag, written as asc::std::adopt_lock; indicates taking over the shared lock already held by the calling thread. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The shared mutex object to be associated but not locked at construction; after construction, no lock is held yet. |
| `tag` | Input | The defer_lock_t tag, written as asc::std::defer_lock; indicates deferring the lock. |

### Parameters of Prototype 4

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The shared mutex object on which a shared lock is attempted; at construction, try_lock_shared is used to attempt to acquire the lock without blocking. |
| `tag` | Input | The try_to_lock_t tag, written as asc::std::try_to_lock; indicates trying to lock without blocking. |

### Parameters of Prototype 5

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | Another shared_lock object move-constructed from; after the move, it is no longer associated with a mutex and holds no lock. |

### Parameters of Prototype 6

No parameters.

## Return Value

No return value.

## Constraints

Direct construction can wait for shared acquisition, defer_lock only associates, and try_to_lock makes a single attempt. adopt_lock requires that the caller already holds a shared lock and can transfer responsibility to the guard. Move construction leaves the source empty. The wrapper supports Host, AI Core SIMD, and SIMT. Mutex operations called by a kernel must support that device mode and must not throw on device.

## Example

### SIMT programming: Choose an initial reader-guard state

Direct and move construction transfer the primary configuration share. Deferred, adopted and attempted construction enter read phases in three other ways. Default construction leaves an empty guard. Threads 0 and 1 read the same coefficient to scale their respective samples. Input [3,4,2,0] gives [6,8,0,0]. Input [3,4,2,1] gives [3,4,0,-1].

Launch one one-dimensional block of 32 threads. Provide two aligned integers of separate global storage for state. A value of -1 denotes a writer reservation, and a nonnegative value counts reader shares. The kernel only reads the configuration. The last two outputs show the state after all guards have exited.

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace shared_lock_shared_lock_coeff_simt_detail {
struct Readers {
    int* state;
    CANN_ASC_STL_SIMT_API bool try_lock_shared() noexcept
    {
        asc::std::atomic_ref<int> count(*state);
        int observed = count.load(asc::std::memory_order_relaxed);
        while (observed >= 0) {
            if (count.compare_exchange_strong(observed, observed + 1,
                                              asc::std::memory_order_acquire,
                                              asc::std::memory_order_relaxed)) {
                return true;
            }
        }
        return false;
    }
    CANN_ASC_STL_SIMT_API void lock_shared() noexcept
    {
        while (!try_lock_shared()) {}
    }
    CANN_ASC_STL_SIMT_API void unlock_shared() noexcept
    {
        asc::std::atomic_ref<int>(*state).fetch_sub(1, asc::std::memory_order_release);
    }
};

CANN_ASC_STL_SIMT_API int calibrated(Readers& primary, Readers& spare, const int* coefficient, int sample)
{
    using Guard = asc::std::shared_lock<Readers>;
    Guard empty;
    Guard direct(primary);
    Guard moved(asc::std::move(direct));
    Guard deferred(primary, asc::std::defer_lock);
    deferred.lock();
    primary.lock_shared();
    Guard adopted(primary, asc::std::adopt_lock);
    Guard tried(spare, asc::std::try_to_lock);
    return !empty && !direct && moved && adopted && tried ? sample * *coefficient : sample;
}
}

__global__ void shared_lock_shared_lock_coeff_simt(const int* input, int* output, int* state)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        state[0] = 0;
        state[1] = input[3] ? -1 : 0;
    }
    asc_syncthreads();
    if (lane < 2) {
        shared_lock_shared_lock_coeff_simt_detail::Readers primary{state}, spare{state + 1};
        output[lane] = shared_lock_shared_lock_coeff_simt_detail::calibrated(primary, spare, input + 2, input[lane]);
    }
    asc_syncthreads();
    if (lane == 0) {
        output[2] = state[0];
        output[3] = state[1];
    }
}
```

### SIMD programming: Choose an initial reader-guard state

Direct and move construction transfer the primary configuration share. Deferred, adopted and attempted construction enter read phases in three other ways. Default construction leaves an empty guard. One vector core's scalar controller first sums each input pair, then reads the protected row-sum calibration coefficient. Input [4,3,-1,2,5,0] gives [35,5,0,0]. Input [4,3,-1,2,5,1] gives [7,1,0,-1].

Launch one vector core. Provide two aligned integers of separate global storage for state. A value of -1 denotes a writer reservation, and a nonnegative value counts reader shares. The kernel only reads the configuration. The last two outputs show the state after all guards have exited.

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace shared_lock_shared_lock_coeff_simd_detail {
struct Readers {
    __gm__ int* state;
    __aicore__ bool try_lock_shared() noexcept
    {
        int observed = asc_atomic_add(state, 0);
        while (observed >= 0) {
            const int prior = asc_atomic_cas(state, observed, observed + 1);
            if (prior == observed) {
                return true;
            }
            observed = prior;
        }
        return false;
    }
    __aicore__ void lock_shared() noexcept
    {
        while (!try_lock_shared()) {}
    }
    __aicore__ void unlock_shared() noexcept
    {
        asc_atomic_sub(state, 1);
    }
};

__aicore__ int calibrated(Readers& primary, Readers& spare, __gm__ const int* coefficient, int sample)
{
    using Guard = asc::std::shared_lock<Readers>;
    Guard empty;
    Guard direct(primary);
    Guard moved(asc::std::move(direct));
    Guard deferred(primary, asc::std::defer_lock);
    deferred.lock();
    primary.lock_shared();
    Guard adopted(primary, asc::std::adopt_lock);
    Guard tried(spare, asc::std::try_to_lock);
    return !empty && !direct && moved && adopted && tried ? sample * *coefficient : sample;
}
}

__global__ __vector__ void shared_lock_shared_lock_coeff_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* state)
{
    asc_atomic_exch(state, 0);
    asc_atomic_exch(state + 1, input[5] ? -1 : 0);
    shared_lock_shared_lock_coeff_simd_detail::Readers primary{state}, spare{state + 1};
    for (unsigned row = 0; row < 2; ++row) {
        const int sum = input[2 * row] + input[2 * row + 1];
        output[row] = shared_lock_shared_lock_coeff_simd_detail::calibrated(primary, spare, input + 4, sum);
    }
    output[2] = asc_atomic_add(state, 0);
    output[3] = asc_atomic_add(state + 1, 0);
}
```

## Related APIs

- [API list for this header](asc_std_shared_mutex.md)
