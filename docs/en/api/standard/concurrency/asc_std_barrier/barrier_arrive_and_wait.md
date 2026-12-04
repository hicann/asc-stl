# asc::std::barrier::arrive_and_wait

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

`asc::std::barrier::arrive_and_wait` arrives at the current phase and waits for that phase to complete.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Function Prototype

Member of: [`asc::std::barrier`](barrier.md).

```cpp
void arrive_and_wait();
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

The call registers one arrival and waits for the phase to finish. If more arrivals remain, the threads responsible for them must be able to run. In a single-thread example, leave only one arrival outstanding before this call.

## Example

Launch one block of one SIMT thread. Reserve space for 5 int values at out in global memory. Use a separate 256-byte GM allocation aligned for gate at storage. The completion callback increments the count at byte offset 128. Arrive_and_wait registers one arrival and then waits for that phase. A prior arrive supplies the first slot of phase one. A prior drop supplies the first slot of phase two. Each wait can therefore finish on this single thread. The third phase needs only one arrival. Expected output: `[0, 1, 1, 2, 3]`.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_arrive_and_wait(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    auto first = b->arrive();
    out[0] = *completed;
    b->arrive_and_wait();
    out[1] = *completed;
    b->wait(s::move(first));
    b->arrive_and_drop();
    out[2] = *completed;
    b->arrive_and_wait();
    out[3] = *completed;
    b->arrive_and_wait();
    out[4] = *completed;
    b->~gate();
}
```

## Related APIs

- [`asc::std::barrier`](barrier.md)
- [API list for this header](asc_std_barrier.md)
