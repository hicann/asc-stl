# asc::std::shared_lock::~shared_lock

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

`asc::std::shared_lock::~shared_lock` calls `unlock_shared()` on the associated mutex if the guard still owns the lock. An empty or non-owning guard does nothing.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

```cpp
~shared_lock();
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

An owning guard needs its underlying object to remain alive during destruction, which calls unlock_shared once. Empty or associated-only guards perform no unlock.

## Example

The kernel writes 4 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. Neither the empty nor the deferred guard owns a lock, so their destructors leave the unlock count at zero. The direct constructor acquires the lock and that guard unlocks once at destruction. The underlying object outlives both scopes. Expected output: `[0, 1, 0, 1]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_destructor_shared_lock(__gm__ int* out)
{
    ReaderState state;
    {
        Guard empty;
        Guard deferred(state, s::defer_lock);
    }
    out[0] = state.unlocks;
    {
        Guard owner(state);
        out[1] = state.readers;
    }
    out[2] = state.readers;
    out[3] = state.unlocks;
}
```

## Related APIs

- [API list for this header](asc_std_shared_mutex.md)
