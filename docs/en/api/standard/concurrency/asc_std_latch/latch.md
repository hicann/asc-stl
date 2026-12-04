# asc::std::latch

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

Header: `<asc/std/latch>`.

`asc::std::latch` coordinates thread waiting on a one-shot completion condition through a decrementing count.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Declaration

```cpp
namespace asc::std {
class latch {
public:
    static constexpr ptrdiff_t max() noexcept;
    explicit constexpr latch(ptrdiff_t expected) noexcept;
    latch(const latch&) = delete;
    latch& operator=(const latch&) = delete;
    void count_down(ptrdiff_t update = 1) noexcept;
    bool try_wait() const noexcept;
    void wait() const noexcept;
    void arrive_and_wait(ptrdiff_t update = 1) noexcept;
};
} // namespace asc::std
```

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

The copy constructor and copy assignment operator are deleted. Threads access the same synchronization object through a pointer or reference.

The kernel checks both copy restrictions at compile time.

## Example

Run one SIMT thread. Reserve space for 3 int values at out in global memory. Use a separate global-memory allocation for storage with at least sizeof(Counter) bytes and alignof(Counter) alignment. An initial count of two requires two arrivals. One SIMT thread decrements it once and observes that it is still closed. Its final arrive_and_wait() brings the count to zero, so the wait returns. All queries precede destruction. Expected output: `[0, 0, 1]`.

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ void example_latch_latch(int* out, void* storage)
{
    using Counter = s::latch;
    static_assert(!s::is_copy_constructible_v<Counter>);
    static_assert(!s::is_copy_assignable_v<Counter>);
    auto* gate = ::new (storage) Counter(2);
    out[0] = gate->try_wait();
    gate->count_down();
    out[1] = gate->try_wait();
    gate->arrive_and_wait();
    out[2] = gate->try_wait();
    gate->~Counter();
}
```

## Related APIs

- [API list for this header](asc_std_latch.md)
