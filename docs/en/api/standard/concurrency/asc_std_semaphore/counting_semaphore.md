# asc::std::counting_semaphore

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

Header: `<asc/std/semaphore>`.

`asc::std::counting_semaphore` coordinates threads acquiring and releasing resources through a permit count.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Declaration

```cpp
namespace asc::std {
template<ptrdiff_t least_max_value = INT_MAX>
class counting_semaphore {
public:
    static constexpr long long max() noexcept;
    explicit counting_semaphore(long long initial) noexcept;
    counting_semaphore(const counting_semaphore&) = delete;
    counting_semaphore& operator=(const counting_semaphore&) = delete;
    void release(long long update = 1) noexcept;
    bool try_acquire() noexcept;
    void acquire() noexcept;
};
} // namespace asc::std
```

These are the SIMT declarations. On the Host the constructor also defaults initial to zero. The nonnegative ptrdiff_t template argument least_max_value determines the long long returned by max(). The API provides untimed acquisition and a nonblocking try. It has no try_acquire_for or try_acquire_until members.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

The copy constructor and copy assignment operator are deleted. Threads access the same synchronization object through a pointer or reference.

The kernel checks both copy restrictions at compile time.

## Example

Run one SIMT thread. Reserve space for 3 int values at out in global memory. Use a separate global-memory allocation for storage with at least sizeof(Counter) bytes and alignof(Counter) alignment. The template argument 3 specifies the required maximum count, and constructor argument 1 is the number initially available. Take the first permit, then release two. After acquire() consumes one, only one further try_acquire() succeeds. Expected output: `[1, 1, 0]`.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_counting_semaphore(int* out, void* storage)
{
    using Counter = s::counting_semaphore<3>;
    static_assert(!s::is_copy_constructible_v<Counter>);
    static_assert(!s::is_copy_assignable_v<Counter>);
    auto* gate = ::new (storage) Counter(1);
    out[0] = gate->try_acquire();
    gate->release(2);
    gate->acquire();
    out[1] = gate->try_acquire();
    out[2] = gate->try_acquire();
    gate->~Counter();
}
```

## Related APIs

- [API list for this header](asc_std_semaphore.md)
