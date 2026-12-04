# asc::std::barrier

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

`asc::std::barrier` coordinates participating threads to rendezvous phase by phase.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Declaration

```cpp
namespace asc::std {
template<class CompletionFunction = __barrier_detail::__empty_completion> class barrier {
public:
    class arrival_token;
    explicit barrier(long long expected, CompletionFunction completion = CompletionFunction());
    barrier(const barrier&) = delete;
    barrier& operator=(const barrier&) = delete;
    static constexpr long long max() noexcept;
    arrival_token arrive(long long update = 1);
    void wait(arrival_token&& token) const;
    void arrive_and_wait();
    void arrive_and_drop();
};
} // namespace asc::std
```

The synopsis lists the Host and AI Core SIMT members. The AI Core SIMD branch deletes the count-taking constructor and does not declare max, arrive, wait or either combined operation. Construct the barrier at its final address, since the object cannot be copied or moved.

## Constraints

A phase ends when all arrivals have been registered. The last arriving thread runs the completion callback before the next phase begins. Threads participating in a barrier share one object. In AI Core SIMT kernels, construct that object in GM before other threads access it.

## Example

Launch one block of one SIMT thread. Reserve space for 4 int values at out in global memory. Use a separate 256-byte GM allocation aligned for gate at storage. The completion callback increments the count at byte offset 128. An expected count of 2 requires two arrivals per phase. One arrive leaves one outstanding and the callback count at zero. Arrive_and_wait supplies the missing arrival. In the second phase arrive(2) supplies both. Each wait uses a token immediately after its phase completed. Expected output: `[0, 0, 1, 2]`.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    out[0] = *completed;
    auto first = b->arrive();
    out[1] = *completed;
    b->arrive_and_wait();
    b->wait(s::move(first));
    out[2] = *completed;
    auto second = b->arrive(2);
    b->wait(s::move(second));
    out[3] = *completed;
    b->~gate();
}
```

This separate AI Core SIMD kernel is expected to fail compilation. Barrier construction is deleted in SIMD mode. The runnable example uses AI Core SIMT.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_barrier_barrier(__gm__ int* out)
{
    s::barrier<> gate(1);
    out[0] = sizeof(gate) > 0;
}
```

## Related APIs

- [API list for this header](asc_std_barrier.md)
