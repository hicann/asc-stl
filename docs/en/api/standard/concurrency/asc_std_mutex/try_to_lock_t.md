# asc::std::try_to_lock_t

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

`asc::std::try_to_lock_t` marks the acquisition strategy adopted when constructing a lock wrapper.

Standard semantics reference: [cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex).

## Declaration

```cpp
namespace asc::std {
using try_to_lock_t = __lock_detail::__lock_tag<1>;
}
```

## Constraints

- defer_lock_t, try_to_lock_t, and adopt_lock_t, together with the corresponding three inline constexpr objects defer_lock, try_to_lock, and adopt_lock.
- Pure types and objects; they do not own or operate on locks.
- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT programming: Select one attempt for an optional update

An explicitly constructed try_to_lock_t selects immediate acquisition. An unavailable slot contributes to the skip count. Threads 0 and 1 contribute the squares of their respective samples to a shared energy total in separate rounds. All lanes participate in each block barrier. Input [3,4,0] produces [25,0]. A final input of 1 marks the second slot as reserved by the scheduler. Input [3,4,1] gives [0,2]. The second word counts skipped updates.

Launch one one-dimensional block of 32 threads. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace try_to_lock_t_simt {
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
    const asc::std::try_to_lock_t attempt{};
    asc::std::unique_lock<Slot> owner(second, attempt);
    if (owner) {
        *total += value;
    } else {
        *count += 1;
    }
}
}

__global__ void try_to_lock_t_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = input[2];
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    try_to_lock_t_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            try_to_lock_t_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD programming: Select one attempt for an optional update

An explicitly constructed try_to_lock_t selects immediate acquisition. An unavailable slot contributes to the skip count. The scalar controller of one vector core accumulates valid element counts from two tiles in order. Input [3,4,0] produces [7,0]. A final input of 1 marks the second slot as reserved by the scheduler. Input [3,4,1] gives [0,2]. The second word counts skipped updates.

Launch one vector core. Provide separate global buffers of two aligned integers for flags and two integers for output. Lock adapters referencing the same flag share its reservation state.

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace try_to_lock_t_simd {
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
    const asc::std::try_to_lock_t attempt{};
    asc::std::unique_lock<Slot> owner(second, attempt);
    if (owner) {
        *total += value;
    } else {
        *count += 1;
    }
}
}

__global__ __vector__ void try_to_lock_t_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, input[2]);
    output[0] = 0;
    output[1] = 0;
    try_to_lock_t_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        try_to_lock_t_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_mutex.md)
