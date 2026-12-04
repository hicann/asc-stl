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

Launch one block of one SIMT thread. Reserve space for 4 int values at out in global memory. Use a separate 256-byte GM allocation aligned for gate at storage. The completion callback increments the count at byte offset 128. Wait is a const member taking arrival_token&&. Waiting while one arrival was still missing would block this single thread before it could supply that arrival. Register the second arrival first, then wait on tokens for the completed phase. A wait does not contribute another arrival. Expected output: `[0, 1, 1, 2]`.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_wait(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    const gate& observer = *b;
    auto pending = b->arrive();
    out[0] = *completed;
    auto last = b->arrive();
    observer.wait(s::move(pending));
    out[1] = *completed;
    observer.wait(s::move(last));
    out[2] = *completed;
    auto next = b->arrive(2);
    observer.wait(s::move(next));
    out[3] = *completed;
    b->~gate();
}
```

This separate example is expected to fail compilation. A named token is an lvalue expression and cannot bind directly to the rvalue-reference parameter of wait.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

extern "C" __global__ void rejected_example_barrier_barrier_wait(int* out, void* storage)
{
    using gate = s::barrier<>;
    auto* b = ::new (storage) gate(1);
    auto token = b->arrive();
    b->wait(token);
}
```

## Related APIs

- [`asc::std::barrier`](barrier.md)
- [API list for this header](asc_std_barrier.md)
