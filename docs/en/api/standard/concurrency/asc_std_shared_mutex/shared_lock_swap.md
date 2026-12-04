# asc::std::shared_lock::swap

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

`asc::std::shared_lock::swap` exchanges the mutex pointers and ownership flags of two guards.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
void swap(shared_lock<Mutex>& other) noexcept;
```

The free function takes two modifiable guards for the same Mutex type and delegates to the member.

```cpp
namespace asc::std {
template<class Mutex>
void swap(shared_lock<Mutex>& left, shared_lock<Mutex>& right) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | The `shared_lock&` passed to the member function. Its state is exchanged with this guard. |
| `left`, `right` | Input/Output | Two `shared_lock<Mutex>&` arguments to the free function. Their mutex pointers and ownership flags are exchanged. |

## Return Value

No return value.

## Constraints

Keep all associated objects alive during use. Both forms of swap exchange the association and ownership together without calling the underlying lock or unlock operations.

## Example

The kernel writes 6 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. Member swap accepts the other Guard& and non-member swap accepts two Guard& arguments. The first swaps both association and ownership, and the second restores them. The underlying object a continuously has one reader and receives no unlock during either swap. Expected output: `[1, 1, 1, 1, 1, 0]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_swap(__gm__ int* out)
{
    ReaderState a, b;
    Guard left(a);
    Guard right(b, s::defer_lock);
    left.swap(right);
    out[0] = left.mutex() == &b && !left.owns_lock();
    out[1] = right.mutex() == &a && right.owns_lock();
    s::swap(left, right);
    out[2] = left.mutex() == &a && left.owns_lock();
    out[3] = right.mutex() == &b && !right.owns_lock();
    out[4] = a.readers;
    out[5] = a.unlocks;
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
