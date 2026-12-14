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

### SIMT programming: Exchange neighbors using arrival tokens

Two threads publish one slot each and retain the token from their own arrival. After both have arrived, each waits on its token before reading its neighbor. Input [9,4] gives the neighbor differences [5,-5].

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::barrier<>)` bytes aligned to `alignof(asc::std::barrier<>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void stage_row_difference(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane < 2) {
        partials[lane] = input[lane];
        Gate::arrival_token token = gate->arrive();
        gate->wait(asc::std::move(token));
        output[lane] = input[lane] - partials[1 - lane];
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
