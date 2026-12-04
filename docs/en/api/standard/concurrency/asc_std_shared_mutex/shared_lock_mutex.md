# asc::std::shared_lock::mutex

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

`asc::std::shared_lock::mutex` returns the associated mutex pointer, or `nullptr` when the guard has no associated mutex.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
Mutex* mutex() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `Mutex *` | Returns the pointer to the underlying Lockable referenced by the current lock wrapper. |

## Constraints

The query is valid for empty, associated-only, and owning guards. Its pointer does not extend the object’s lifetime or alter ownership.

## Example

The kernel writes 4 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. mutex() takes no arguments and returns ReaderState*. An empty guard returns a null pointer. The other guard refers to the same state before acquisition, while owning the lock, and after unlocking. Expected output: `[1, 1, 1, 1]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_mutex(__gm__ int* out)
{
    ReaderState state;
    Guard empty;
    Guard associated(state, s::defer_lock);
    out[0] = empty.mutex() == nullptr;
    out[1] = associated.mutex() == &state;
    associated.lock();
    out[2] = associated.mutex() == &state;
    associated.unlock();
    out[3] = associated.mutex() == &state;
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
