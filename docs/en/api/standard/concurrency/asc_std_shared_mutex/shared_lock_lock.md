# asc::std::shared_lock::lock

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

`asc::std::shared_lock::lock` calls `lock_shared()` on the associated mutex and returns once it holds a shared lock.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
void lock();
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

The guard must be associated with a live object and must not already own a lock. If lock_shared can block, execution must allow current holders to continue and release the lock.

## Example

The kernel writes 4 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. lock() takes no arguments. The guard is associated with a live object and does not already own its lock. The underlying read lock is immediately available. Acquisition sets ownership and adds one reader. The example then unlocks explicitly. Expected output: `[1, 0, 1, 1]`.

```cpp
#include <asc/std/shared_mutex>

namespace s = asc::std;

struct ReaderState {
    int readers = 0;
    int unlocks = 0;
    bool available = true;
    CANN_ASC_STL_API void lock_shared() noexcept { ++readers; }
    CANN_ASC_STL_API bool try_lock_shared() noexcept
    {
        if (!available) return false;
        ++readers;
        return true;
    }
    CANN_ASC_STL_API void unlock_shared() noexcept
    {
        --readers;
        ++unlocks;
    }
};
using Guard = s::shared_lock<ReaderState>;

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_lock(__gm__ int* out)
{
    ReaderState state;
    Guard guard(state, s::defer_lock);
    out[0] = guard.mutex() == &state;
    out[1] = guard.owns_lock();
    guard.lock();
    out[2] = guard.owns_lock();
    out[3] = state.readers;
    guard.unlock();
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
