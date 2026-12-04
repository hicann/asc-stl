# asc::std::barrier::barrier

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

Header: `<asc/std/barrier>`.

`asc::std::barrier::barrier` initializes a `barrier` object with the constructor form listed on this page.

`completion` is the phase completion function object: in each phase (round), when all participating threads have arrived at the barrier and the arrival count is filled, it is invoked with no arguments by one of the threads; the invocation of the completion function must not throw. Omitting the second argument default-constructs the selected CompletionFunction. For barrier<>, the default type performs an empty operation.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Function Prototype

```cpp
explicit barrier(long long expected, CompletionFunction completion = CompletionFunction());
barrier(const barrier&) = delete;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `expected` | Input | Initial arrival count of type long long, in the inclusive range from 0 to max(). An object initialized with zero can only be destroyed. A positive value gives the number of arrivals required in the first phase. |
| `completion` | Input | A function object passed by value. The thread that registers the last outstanding arrival invokes it once. |

## Return Value

No return value.

## Constraints

Construct the object before other threads access it. A barrier shared by SIMT threads requires GM storage with sufficient size and alignment for its type.

The count and phase preconditions are specified in the [C++ draft barrier preconditions](https://eel.is/c++draft/thread.barrier.class).

With an explicit callback, the stored member is constructed from the by-value parameter as an rvalue. The example’s count_phase requires a counter address and supports moving only, so it must be passed as the second argument. The stored callback is called without arguments, its return value is ignored, and it must not throw. The next phase starts after the callback returns. Copy construction is deleted and the class has no move constructor.

## Example

Launch one block of one SIMT thread. Reserve space for 3 int values at out in global memory. Use a separate 256-byte GM allocation aligned for gate at storage. The completion callback increments the count at byte offset 128. The two-argument form starts at 2 and stores a custom callback. Construction does not invoke it. After destruction, reuse the storage with a single argument of 1 to select the default empty callback. Finally construct a zero-count object and only destroy it. Expected output: `[0, 1, 1]`.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API explicit count_phase(int* count) noexcept : completed(count) {}
    count_phase(const count_phase&) = delete;
    CANN_ASC_STL_HOST_SIMT_API count_phase(count_phase&&) noexcept = default;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_barrier(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    out[0] = *completed;
    auto first = b->arrive(2);
    b->wait(s::move(first));
    out[1] = *completed;
    b->~gate();
    using empty_gate = s::barrier<>;
    auto* one = ::new (storage) empty_gate(1);
    one->arrive_and_wait();
    out[2] = *completed;
    one->~empty_gate();
    auto* zero = ::new (storage) empty_gate(0);
    zero->~empty_gate();
}
```

## Related APIs

- [API list for this header](asc_std_barrier.md)
