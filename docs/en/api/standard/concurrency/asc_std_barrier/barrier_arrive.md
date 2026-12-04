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

Launch one block of one SIMT thread. Reserve space for 3 int values at out in global memory. Use a separate 256-byte GM allocation aligned for gate at storage. The completion callback increments the count at byte offset 128. Omitting update registers one arrival. The first phase subtracts 1 and then 2. The second subtracts 3 in a single call. The long long update must be positive and at most the current remaining count. The last arrival invokes completion and resets the count before publishing the next phase. Expected output: `[0, 1, 2]`.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_arrive(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(3, count_phase{completed});
    auto first = b->arrive();
    out[0] = *completed;
    auto rest = b->arrive(2);
    out[1] = *completed;
    b->wait(s::move(first));
    b->wait(s::move(rest));
    auto all = b->arrive(3);
    b->wait(s::move(all));
    out[2] = *completed;
    b->~gate();
}
```

## Related APIs

- [`asc::std::barrier`](barrier.md)
- [API list for this header](asc_std_barrier.md)
