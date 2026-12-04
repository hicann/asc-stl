# asc::std::shared_lock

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

`asc::std::shared_lock` manages a shared lock on a caller-supplied mutex. If the guard owns a lock when it goes out of scope, it unlocks the mutex.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Declaration

```cpp
namespace asc::std {
template<class Mutex> class shared_lock;
} // namespace asc::std
```

## Constraints

The guard manages one share of ownership on a caller-supplied object. Its default state is empty. Association alone does not imply ownership. Only a guard that owns a lock unlocks at destruction. The wrapper supports Host, AI Core SIMD, and SIMT. Mutex operations called by a kernel must support that device mode and must not throw on device.

The guard stores a pointer to Mutex and an ownership flag. The constructor taking Mutex& and lock() call lock_shared(). The try_to_lock constructor and try_lock() call try_lock_shared() and use its boolean result. unlock() and destruction of an owning guard call unlock_shared(). The wrapper performs no locking across threads on its own. Its lock operations directly call the associated object, so establish association before acquisition and ownership before unlocking.

## Example

The kernel writes 4 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. defer_lock associates the guard with state. Calling lock adds one reader. On leaving scope the owning guard calls unlock_shared once and the reader count returns to zero. Expected output: `[0, 1, 0, 1]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock(__gm__ int* out)
{
    ReaderState state;
    {
        Guard guard(state, s::defer_lock);
        out[0] = guard.owns_lock();
        guard.lock();
        out[1] = state.readers;
    }
    out[2] = state.readers;
    out[3] = state.unlocks;
}
```

## Related APIs

- [API list for this header](asc_std_shared_mutex.md)
