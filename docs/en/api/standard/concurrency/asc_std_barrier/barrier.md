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

### SIMT programming: Combine partial sums at phase completion

Threads 0 and 1 sum adjacent input pairs. The last arrival invokes the completion function to combine their partial sums. Input [2,3,4,8] gives 17.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::barrier<PublishTotal>)` bytes aligned to `alignof(asc::std::barrier<PublishTotal>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

struct PublishTotal {
    const int* partials;
    int* total;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept
    {
        *total = partials[0] + partials[1];
    }
};
#include <asc/std/utility>

__global__ void center_row_pairs(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<PublishTotal>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2, PublishTotal{partials, output});
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane < 2) {
        partials[lane] = input[2 * lane] + input[2 * lane + 1];
        gate->arrive();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

Constructing this barrier in a SIMD kernel is rejected.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

extern "C" __global__ __vector__ void rejected_example_barrier_barrier(__gm__ int* out)
{
    asc::std::barrier<> gate(1);
    out[0] = sizeof(gate) > 0;
}
```

## Related APIs

- [API list for this header](asc_std_barrier.md)
