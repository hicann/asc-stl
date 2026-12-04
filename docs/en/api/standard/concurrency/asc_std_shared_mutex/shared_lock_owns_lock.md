# asc::std::shared_lock::owns_lock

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

`asc::std::shared_lock::owns_lock` reports whether this guard owns a shared lock. The explicit conversion to `bool` gives the same result.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
bool owns_lock() const noexcept;
explicit operator bool() const noexcept;
```

The explicit conversion works in a condition or a static_cast<bool>. A guard cannot implicitly initialize a bool by copy-initialization.

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` when the guard owns a shared lock, and `false` when empty or merely associated. |

## Constraints

Any live guard may be queried, including a moved-from source. Explicit conversion to bool agrees with owns_lock(). Association without ownership yields false.

## Example

The kernel writes 7 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. owns_lock() and the explicit conversion to bool both query shared ownership. Empty and associated-only guards report false, both queries report true after acquisition, and ownership is false after unlock. The final checks confirm that a const guard can be explicitly converted to bool and that it cannot be implicitly converted. Expected output: `[0, 0, 1, 1, 0, 1, 0]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_owns_lock(__gm__ int* out)
{
    ReaderState state;
    Guard empty;
    Guard guard(state, s::defer_lock);
    out[0] = empty.owns_lock();
    out[1] = static_cast<bool>(guard);
    guard.lock();
    out[2] = guard.owns_lock();
    out[3] = static_cast<bool>(guard);
    guard.unlock();
    out[4] = guard.owns_lock();
    out[5] = s::is_constructible_v<bool, const Guard&>;
    out[6] = s::is_convertible_v<const Guard&, bool>;
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
