# asc::std::barrier::operator=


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

barrier explicitly deletes its copy assignment operator. Arrival counts, the current phase and the completion object all belong to one barrier. Participants share the existing barrier by reference or pointer.

## Declaration

```cpp
barrier& operator=(const barrier&) = delete;
```

## Constraints

The deleted copy operations also suppress implicit move operations. Assignment is ill-formed even when no thread is waiting.

## Example

### SIMT programming: Reuse a barrier by reference

Static assertions check the copy and move constraints. Thread 0 uses a reference to the original barrier to finish two tile phases and increments each input. Input [5,11] gives [6,12].

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::barrier<>)` bytes aligned to `alignof(asc::std::barrier<>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/type_traits>
#include <asc/std/utility>

__global__ void share_phase_reference(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(1);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    static_assert(!asc::std::is_copy_constructible_v<Gate> && !asc::std::is_move_constructible_v<Gate>);
    static_assert(!asc::std::is_copy_assignable_v<Gate> && !asc::std::is_move_assignable_v<Gate>);
    if (lane == 0) {
        Gate& shared = *gate;
        for (unsigned tile = 0; tile < 2; ++tile) {
            shared.arrive_and_wait();
            output[tile] = input[tile] + 1;
        }
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

Copy assignment is deleted, so this kernel is rejected.

```cpp
#include <asc/std/barrier>

extern "C" __global__ void rejected_example_barrier_barrier_operator_assign(int* out, void* storage)
{
    using gate = asc::std::barrier<>;
    auto* gates = static_cast<gate*>(storage);
    gates[0] = gates[1];
}
```

## Related APIs

- [asc::std::barrier](barrier.md)
- [API list for this header](asc_std_barrier.md)
