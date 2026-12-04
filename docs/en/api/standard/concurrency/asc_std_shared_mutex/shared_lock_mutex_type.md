# asc::std::shared_lock::mutex_type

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

`asc::std::shared_lock::mutex_type` is an alias for the template argument `Mutex`.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Declaration

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
using mutex_type = Mutex;
```

## Constraints

The alias preserves the template argument Mutex. An object of that type must implement the shared-lock operations used and remain alive while the guard uses it.

## Example

The kernel writes 3 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. shared_lock<ReaderState>::mutex_type is its template argument ReaderState. Construct the underlying object using M. The return type of mutex() is M*, and the returned pointer identifies that object. Expected output: `[1, 1, 1]`.

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/type_traits>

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_mutex_type(__gm__ int* out)
{
    using M = Guard::mutex_type;
    M state;
    Guard guard(state, s::defer_lock);
    out[0] = s::is_same_v<M, ReaderState>;
    out[1] = s::is_same_v<decltype(guard.mutex()), M*>;
    out[2] = guard.mutex() == &state;
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
