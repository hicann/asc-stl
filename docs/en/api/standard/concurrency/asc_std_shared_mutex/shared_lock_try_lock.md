# asc::std::shared_lock::try_lock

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

`asc::std::shared_lock::try_lock` tries to acquire a shared lock on the associated mutex. It returns `true` if it acquired the lock and `false` if it could not.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
bool try_lock();
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` when this attempt acquires a shared lock and `false` otherwise. |

## Constraints

Associate the guard with a live object before trying, and call only while it does not own a lock. A true result grants ownership. A false result keeps the association and allows a later retry.

## Example

The kernel writes 5 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. try_lock() needs an associated guard without ownership and makes one attempt. The first rejection leaves the guard eligible to retry. The second attempt succeeds, returns true and records ownership. The guard then unlocks without attempting a second acquisition while owning. Expected output: `[0, 0, 1, 1, 1]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_try_lock(__gm__ int* out)
{
    ReaderState state;
    Guard guard(state, s::defer_lock);
    state.available = false;
    out[0] = guard.try_lock();
    out[1] = guard.owns_lock();
    state.available = true;
    out[2] = guard.try_lock();
    out[3] = guard.owns_lock();
    out[4] = state.readers;
    guard.unlock();
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
