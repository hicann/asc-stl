# asc::std::shared_lock::`operator=`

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

`asc::std::shared_lock::operator=` releases any shared lock held by the destination, then takes over the source mutex pointer and ownership state.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

Member of: [`asc::std::shared_lock`](shared_lock.md).

```cpp
shared_lock<Mutex>& operator=(shared_lock<Mutex>&& other) noexcept;
shared_lock& operator=(const shared_lock&) = delete;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | The lock wrapper moved from; the lock originally held by this object is released first, then the mutex association and ownership are transferred. The source object becomes empty and holds no lock; copy assignment is deleted. |

## Return Value

| Return type | Description |
| --- | --- |
| `shared_lock<Mutex> &` | Returns a reference to the updated current object, which can continue to be used for assignment or compound operations. |

## Constraints

Move assignment first calls unlock_shared on an owning target’s previous object. With two distinct guards, the source becomes empty and the target receives the source association and ownership.

## Example

The kernel writes 11 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. The distinct guards initially own locks on different objects. Move assignment unlocks the target’s old object, then takes the source pointer and ownership. The source becomes empty, the return value refers to the target, and the target unlocks its new object at destruction. Copy assignment is deleted. Moving a deferred guard preserves association without creating a reader. Self-move of an owning guard in this implementation releases its share once and leaves it empty. Expected output: `[1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 0]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_operator_assign(__gm__ int* out)
{
    ReaderState original, replacement;
    {
        Guard target(original);
        Guard source(replacement);
        Guard& result = (target = static_cast<Guard&&>(source));
        out[0] = &result == &target;
        out[1] = original.unlocks;
        out[2] = target.mutex() == &replacement && target.owns_lock();
        out[3] = source.mutex() == nullptr && !source.owns_lock();
    }
    out[4] = replacement.unlocks;
    out[5] = s::is_copy_assignable_v<Guard>;
    ReaderState deferred_state;
    Guard deferred(deferred_state, s::defer_lock), target;
    target = static_cast<Guard&&>(deferred);
    out[6] = target.mutex() == &deferred_state && !target.owns_lock();
    out[7] = deferred.mutex() == nullptr;
    out[8] = deferred_state.readers;
    target.lock();
    Guard& same = target;
    target = static_cast<Guard&&>(same);
    out[9] = deferred_state.unlocks;
    out[10] = target.mutex() != nullptr || target.owns_lock();
}
```

## Related APIs

- [`asc::std::shared_lock`](shared_lock.md)
- [API list for this header](asc_std_shared_mutex.md)
