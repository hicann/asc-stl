# asc::std::shared_lock::swap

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

`asc::std::shared_lock::swap` exchanges the mutex pointers and ownership flags of two guards.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
void swap(shared_lock<Mutex>& other) noexcept;
```

The free function takes two modifiable guards for the same Mutex type and delegates to the member.

```cpp
namespace asc::std {
template<class Mutex>
void swap(shared_lock<Mutex>& left, shared_lock<Mutex>& right) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | The `shared_lock&` passed to the member function. Its state is exchanged with this guard. |
| `left`, `right` | Input/Output | Two `shared_lock<Mutex>&` arguments to the free function. Their mutex pointers and ownership flags are exchanged. |

## Return Value

No return value.

## Constraints

Keep all associated objects alive during use. Both forms of swap exchange the association and ownership together without calling the underlying lock or unlock operations.

## Example

### SIMT programming: Swap configuration guards between stages

Member swap transfers the primary configuration to the next stage. Nonmember swap restores the original owner without changing the underlying reader count. Threads 0 and 1 read the same coefficient to scale their respective samples. Input [3,4,2] gives [6,8,0,0].

Launch one one-dimensional block of 32 threads. Provide two aligned integers of separate global storage for state. A value of -1 denotes a writer reservation, and a nonnegative value counts reader shares. The kernel only reads the configuration. The last two outputs show the state after all guards have exited.

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace shared_lock_swap_coeff_simt_detail {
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
    asc::std::shared_lock<Readers> read(primary);
    asc::std::shared_lock<Readers> next(spare, asc::std::defer_lock);
    read.swap(next);
    const bool handed_off = next.mutex() == &primary && next.owns_lock();
    asc::std::swap(read, next);
    return handed_off && read.owns_lock() ? sample * *coefficient : sample;
}
}

__global__ void shared_lock_swap_coeff_simt(const int* input, int* output, int* state)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        state[0] = 0;
        state[1] = 0;
    }
    asc_syncthreads();
    if (lane < 2) {
        shared_lock_swap_coeff_simt_detail::Readers primary{state}, spare{state + 1};
        output[lane] = shared_lock_swap_coeff_simt_detail::calibrated(primary, spare, input + 2, input[lane]);
    }
    asc_syncthreads();
    if (lane == 0) {
        output[2] = state[0];
        output[3] = state[1];
    }
}
```

### SIMD programming: Swap configuration guards between stages

Member swap transfers the primary configuration to the next stage. Nonmember swap restores the original owner without changing the underlying reader count. One vector core's scalar controller first sums each input pair, then reads the protected row-sum calibration coefficient. Input [4,3,-1,2,5] gives [35,5,0,0].

Launch one vector core. Provide two aligned integers of separate global storage for state. A value of -1 denotes a writer reservation, and a nonnegative value counts reader shares. The kernel only reads the configuration. The last two outputs show the state after all guards have exited.

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace shared_lock_swap_coeff_simd_detail {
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
    asc::std::shared_lock<Readers> read(primary);
    asc::std::shared_lock<Readers> next(spare, asc::std::defer_lock);
    read.swap(next);
    const bool handed_off = next.mutex() == &primary && next.owns_lock();
    asc::std::swap(read, next);
    return handed_off && read.owns_lock() ? sample * *coefficient : sample;
}
}

__global__ __vector__ void shared_lock_swap_coeff_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* state)
{
    asc_atomic_exch(state, 0);
    asc_atomic_exch(state + 1, 0);
    shared_lock_swap_coeff_simd_detail::Readers primary{state}, spare{state + 1};
    for (unsigned row = 0; row < 2; ++row) {
        const int sum = input[2 * row] + input[2 * row + 1];
        output[row] = shared_lock_swap_coeff_simd_detail::calibrated(primary, spare, input + 4, sum);
    }
    output[2] = asc_atomic_add(state, 0);
    output[3] = asc_atomic_add(state + 1, 0);
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
