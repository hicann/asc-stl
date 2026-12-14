# asc::std::barrier::arrive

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

`asc::std::barrier::arrive` registers the current participant's arrival at the synchronization phase and returns a phase token.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Function Prototype

Member of: [`asc::std::barrier`](barrier.md).

```cpp
arrival_token arrive(long long update = 1);
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `update` | Input | Number of arrivals to register, of type long long and defaulting to 1. It must be positive and at most the count still outstanding in this phase. An earlier `arrive_and_drop()` counts once toward this phase and reduces the expected count of subsequent phases by one. |

## Return Value

| Return type | Description |
| --- | --- |
| `arrival_token` | Identifies the phase in which this arrival was registered. Pass it as an rvalue to `wait` on the same barrier. |

## Constraints

The call registers the arrivals and returns a token. If the update brings the remaining count to zero, the caller runs the completion callback before returning the token.

The count and phase preconditions are specified in the [C++ draft barrier preconditions](https://eel.is/c++draft/thread.barrier.class).

## Example

### SIMT programming: Report the number of finished stripes

Thread 0 accounts for two stripes with arrive(2). Thread 1 supplies the final stripe with the default increment, then writes the three-stripe total. Input [2,6,5] gives 13.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::barrier<>)` bytes aligned to `alignof(asc::std::barrier<>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void merge_three_stripes(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(3);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane == 0) {
        partials[0] = input[0] + input[1];
        gate->arrive(2);
    }
    asc_syncthreads();
    if (lane == 1) {
        auto done = gate->arrive();
        gate->wait(asc::std::move(done));
        output[0] = partials[0] + input[2];
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

## Related APIs

- [`asc::std::barrier`](barrier.md)
- [API list for this header](asc_std_barrier.md)
