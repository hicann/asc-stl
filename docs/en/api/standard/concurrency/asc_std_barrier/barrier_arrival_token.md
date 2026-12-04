# asc::std::barrier::arrival_token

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

`asc::std::barrier::arrival_token` identifies the barrier phase that a thread has arrived at.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Declaration

Member of: [`asc::std::barrier`](barrier.md).

```cpp
class arrival_token;
```

Only the barrier that owns the token can create one from a phase number. These public special members are implicit in this implementation, so tokens can be copied, moved and assigned.

```cpp
arrival_token(const arrival_token&) = default;
arrival_token(arrival_token&&) = default;
arrival_token& operator=(const arrival_token&) = default;
arrival_token& operator=(arrival_token&&) = default;
```

## Constraints

- The token must be obtained from the arrive operation of the same barrier and must be associated with the current or the immediately preceding valid phase; tokens from other barriers or stale tokens older than the valid phases must not be used. The barrier object must remain valid until the wait returns.

A copied or moved token still identifies its original phase. Transferring it neither registers another arrival nor extends that phase’s validity. A caller cannot default-construct a token or construct it from an integer. The example obtains two tokens and passes them through construction and assignment before waiting.

## Example

Launch one block of one SIMT thread. Reserve space for 3 int values at out in global memory. Use a separate 256-byte GM allocation aligned for gate at storage. The completion callback increments the count at byte offset 128. A token returned by arrive identifies a phase of this barrier. First and second belong to phase one. Waiting on each leaves its completion count at 1. Next belongs to phase two. Pass tokens to wait as rvalues and use them only for the current phase or the immediately preceding phase. Expected output: `[1, 1, 2]`.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>
#include <asc/std/type_traits>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_arrival_token(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    using token = gate::arrival_token;
    static_assert(!s::is_default_constructible_v<token>);
    static_assert(!s::is_constructible_v<token, unsigned long long>);
    static_assert(s::is_copy_constructible_v<token> && s::is_copy_assignable_v<token>);
    static_assert(s::is_move_constructible_v<token> && s::is_move_assignable_v<token>);
    token first = b->arrive();
    token second = b->arrive();
    out[0] = *completed;
    token copied(first);
    token moved(s::move(second));
    copied = first;
    token forwarded(copied);
    forwarded = s::move(moved);
    b->wait(s::move(copied));
    b->wait(s::move(forwarded));
    out[1] = *completed;
    token next = b->arrive(2);
    b->wait(s::move(next));
    out[2] = *completed;
    b->~gate();
}
```

## Related APIs

- [`asc::std::barrier`](barrier.md)
- [API list for this header](asc_std_barrier.md)
