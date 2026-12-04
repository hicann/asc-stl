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

Launch one block of one SIMT thread. Reserve space for 4 int values at out in global memory. Provide separate GM storage sized and aligned for barrier<>. Four checks confirm that copy construction, move construction, copy assignment and move assignment are unavailable. A reference to the original barrier completes one phase before destruction. Expected output: `[1, 1, 1, 1]`.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ void example_barrier_barrier_operator_assign(int* out, void* storage)
{
    using gate = s::barrier<>;
    auto* b = ::new (storage) gate(1);
    gate& shared = *b;
    out[0] = !s::is_copy_constructible_v<gate>;
    out[1] = !s::is_move_constructible_v<gate>;
    out[2] = !s::is_copy_assignable_v<gate>;
    out[3] = !s::is_move_assignable_v<gate>;
    shared.arrive_and_wait();
    b->~gate();
}
```

The following SIMT kernel is expected to fail compilation. Its pointers refer to constructed barriers. Assigning one lvalue to another selects the deleted operator.

```cpp
#include <asc/std/barrier>

namespace s = asc::std;

extern "C" __global__ void rejected_example_barrier_barrier_operator_assign(int* out, void* storage)
{
    using gate = s::barrier<>;
    auto* gates = static_cast<gate*>(storage);
    gates[0] = gates[1];
}
```

## Related APIs

- [asc::std::barrier](barrier.md)
- [API list for this header](asc_std_barrier.md)
