# asc::std::shared_lock::shared_lock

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

`asc::std::shared_lock::shared_lock` creates an empty guard, moves ownership from another guard, or associates a mutex using immediate, deferred, try, or adopt locking.

Standard semantics reference: [cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex).

## Function Prototype

### Prototype 1

```cpp
explicit shared_lock(Mutex& mutex);
```

### Prototype 2

```cpp
shared_lock(Mutex& mutex, adopt_lock_t tag) noexcept;
```

### Prototype 3

```cpp
shared_lock(Mutex& mutex, defer_lock_t tag) noexcept;
```

### Prototype 4

```cpp
shared_lock(Mutex& mutex, try_to_lock_t tag);
```

### Prototype 5

```cpp
shared_lock(shared_lock<Mutex>&& other) noexcept;
```

### Prototype 6

```cpp
shared_lock() noexcept = default;
```

Copy construction is deleted in this class.

```cpp
shared_lock(const shared_lock&) = delete;
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The shared mutex object to be associated; a shared lock is acquired on it at construction, and the lock ownership is held by this object. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The shared mutex object whose shared lock is already held by the current thread; after construction, this object takes over the lock ownership. |
| `tag` | Input | The adopt_lock_t tag, written as asc::std::adopt_lock; indicates taking over the shared lock already held by the calling thread. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The shared mutex object to be associated but not locked at construction; after construction, no lock is held yet. |
| `tag` | Input | The defer_lock_t tag, written as asc::std::defer_lock; indicates deferring the lock. |

### Parameters of Prototype 4

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `mutex` | Input/Output | The shared mutex object on which a shared lock is attempted; at construction, try_lock_shared is used to attempt to acquire the lock without blocking. |
| `tag` | Input | The try_to_lock_t tag, written as asc::std::try_to_lock; indicates trying to lock without blocking. |

### Parameters of Prototype 5

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | Another shared_lock object move-constructed from; after the move, it is no longer associated with a mutex and holds no lock. |

### Parameters of Prototype 6

No parameters.

## Return Value

No return value.

## Constraints

Direct construction can wait for shared acquisition, defer_lock only associates, and try_to_lock makes a single attempt. adopt_lock requires that the caller already holds a shared lock and can transfer responsibility to the guard. Move construction leaves the source empty. The wrapper supports Host, AI Core SIMD, and SIMT. Mutex operations called by a kernel must support that device mode and must not throw on device.

## Example

The kernel writes 11 integers to `out` in global memory. ReaderState is a single-thread example type that counts acquisitions and releases. All six callable constructors appear here. The default constructor leaves the guard empty. A ReaderState& acquires immediately. defer_lock only associates, and try_to_lock tries once, with failure preset here. adopt_lock takes over a lock acquired beforehand without acquiring again. The rvalue-guard constructor transfers ownership. Copy construction is deleted. Each ReaderState outlives its guards. A second try_to_lock constructor succeeds on an available state, acquires exactly one share, and its destructor releases it. Expected output: `[1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0]`.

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_shared_lock(__gm__ int* out)
{
    ReaderState direct_state, deferred_state, tried_state, adopted_state;
    Guard empty;
    out[0] = empty.mutex() == nullptr && !empty.owns_lock();
    Guard direct(direct_state);
    out[1] = direct_state.readers;
    Guard deferred(deferred_state, s::defer_lock);
    out[2] = deferred.mutex() == &deferred_state && !deferred.owns_lock();
    tried_state.available = false;
    Guard tried(tried_state, s::try_to_lock);
    out[3] = tried.owns_lock();
    adopted_state.lock_shared();
    Guard adopted(adopted_state, s::adopt_lock);
    out[4] = adopted.owns_lock() && adopted_state.readers == 1;
    Guard moved(static_cast<Guard&&>(direct));
    out[5] = moved.mutex() == &direct_state && moved.owns_lock();
    out[6] = direct.mutex() == nullptr && !direct.owns_lock();
    out[7] = s::is_copy_constructible_v<Guard>;
    ReaderState ready;
    {
        Guard success(ready, s::try_to_lock);
        out[8] = success.owns_lock() && success.mutex() == &ready;
        out[9] = ready.readers;
    }
    out[10] = ready.readers;
}
```

## Related APIs

- [API list for this header](asc_std_shared_mutex.md)
