# asc::std::shared_lock::unlock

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

`asc::std::shared_lock::unlock` calls `unlock_shared()` to release the shared lock and leaves the guard associated with the same mutex.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
void unlock();
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

The guard must own a shared lock on the associated object. Unlocking keeps the association and allows later reacquisition. Reacquire ownership before another unlock.

## Example

The kernel writes 5 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. Call unlock() only while the guard owns a lock. Direct construction acquires one read lock. Explicit unlocking clears ownership and drops the reader count to zero, while preserving association with the object. Destruction will not unlock a second time. Expected output: `[1, 0, 1, 0, 1]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_unlock(__gm__ int* out)
{
    ReaderState state;
    Guard guard(state);
    out[0] = guard.owns_lock();
    guard.unlock();
    out[1] = guard.owns_lock();
    out[2] = guard.mutex() == &state;
    out[3] = state.readers;
    out[4] = state.unlocks;
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
