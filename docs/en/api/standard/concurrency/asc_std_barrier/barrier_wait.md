# asc::std::barrier::wait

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

`asc::std::barrier::wait` waits until the phase identified by the token completes. If that phase has just completed, wait can return immediately.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Function Prototype

Member of: [`asc::std::barrier`](barrier.md).

```cpp
void wait(arrival_token&& token) const;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `token` | Input | A valid arrival token of the same barrier, passed as an rvalue; waits for the phase associated with the token to complete. |

## Return Value

No return value.

## Constraints

- The token must be obtained from the arrive operation of the same barrier and must be associated with the current or the immediately preceding valid phase; tokens from other barriers or stale tokens older than the valid phases must not be used. The barrier object must remain valid until the wait returns.

If arrivals are still outstanding, the threads responsible for those arrivals must be able to run, or the caller will keep waiting. If the phase has already completed, the call returns immediately.

## Example

### SIMT programming: Wait for a neighboring tile peak

Thread 1 publishes the right tile peak and arrives. Thread 0 obtains its token, computes the left tile peak, and waits through a const reference to the same barrier before combining them. Input [5,3,2,8] gives 8.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::barrier<>)` bytes aligned to `alignof(asc::std::barrier<>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void wait_for_neighbor_peak(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane == 1) {
        partials[0] = input[2] > input[3] ? input[2] : input[3];
        gate->arrive();
    }
    asc_syncthreads();
    if (lane == 0) {
        auto token = gate->arrive();
        const int peak = input[0] > input[1] ? input[0] : input[1];
        const Gate& phase = *gate;
        phase.wait(asc::std::move(token));
        output[0] = peak > partials[0] ? peak : partials[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

Passing a token as an lvalue to wait is rejected because it requires an rvalue.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

extern "C" __global__ void rejected_example_barrier_barrier_wait(int* out, void* storage)
{
    using gate = asc::std::barrier<>;
    auto* b = ::new (storage) gate(1);
    auto token = b->arrive();
    b->wait(token);
}
```

## Related APIs

- [`asc::std::barrier`](barrier.md)
- [API list for this header](asc_std_barrier.md)
