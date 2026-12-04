# asc::std::shared_lock::release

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

`asc::std::shared_lock::release` returns the associated mutex pointer and clears the guard. A previously held lock remains held and must be released by the caller.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
Mutex* release() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `Mutex *` | Returns the previously stored mutex pointer and disassociates the lock wrapper from it; no unlocking is performed. |

## Constraints

release is valid on an empty or associated guard. If the guard owned a lock, responsibility for the matching unlock passes to the caller. The guard is left empty.

## Example

The kernel writes 9 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. Releasing an empty guard returns null. Releasing an owning guard returns a ReaderState* and clears the guard. The underlying state still has one reader and no unlocks. The caller uses the returned pointer to perform the matching unlock. Releasing a deferred guard also returns its associated pointer. There was no share to unlock. Calling release again on that guard yields null. Expected output: `[1, 1, 1, 1, 0, 0, 1, 0, 1]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_release(__gm__ int* out)
{
    ReaderState state;
    Guard empty;
    out[0] = empty.release() == nullptr;
    Guard owner(state);
    ReaderState* raw = owner.release();
    out[1] = raw == &state;
    out[2] = owner.mutex() == nullptr && !owner.owns_lock();
    out[3] = state.readers;
    out[4] = state.unlocks;
    raw->unlock_shared();
    out[5] = state.readers;
    ReaderState deferred_state;
    Guard deferred(deferred_state, s::defer_lock);
    out[6] = deferred.release() == &deferred_state;
    out[7] = deferred_state.unlocks;
    out[8] = deferred.release() == nullptr;
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
