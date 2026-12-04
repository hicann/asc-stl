# Header asc/std/shared_mutex

Provides `shared_lock<Mutex>` and its `swap` overload for managing a caller-supplied shared lock. The underlying Mutex determines how multiple readers share access and how writers are excluded.

## Usage

```cpp
#include <asc/std/shared_mutex>
```

See the [constructors](shared_lock_shared_lock.md) for empty, deferred, attempted, adopted, and moved states, and [release](shared_lock_release.md) for a manual unlock after detaching.

The public type here is the move-only guard shared_lock<Mutex>. Supply the underlying lock type. This header provides neither a concrete shared_mutex nor timed acquisition. The constructor tags come from the same vocabulary as <asc/std/mutex>.

[`defer_lock_t`](../asc_std_mutex/defer_lock_t.md), [`defer_lock`](../asc_std_mutex/defer_lock.md), [`try_to_lock_t`](../asc_std_mutex/try_to_lock_t.md), [`try_to_lock`](../asc_std_mutex/try_to_lock.md), [`adopt_lock_t`](../asc_std_mutex/adopt_lock_t.md), [`adopt_lock`](../asc_std_mutex/adopt_lock.md)

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::swap](shared_lock_swap.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock](shared_lock.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::lock](shared_lock_lock.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::mutex](shared_lock_mutex.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::mutex_type](shared_lock_mutex_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::`operator=`](shared_lock_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::owns_lock](shared_lock_owns_lock.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::operator bool](shared_lock_owns_lock.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::release](shared_lock_release.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::shared_lock](shared_lock_shared_lock.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::swap](shared_lock_swap.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::try_lock](shared_lock_try_lock.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::unlock](shared_lock_unlock.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shared_lock::~shared_lock](shared_lock_destructor_shared_lock.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
