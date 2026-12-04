# asc::std::barrier::max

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

`asc::std::barrier::max` returns the largest initial arrival count accepted by the constructor, 9223372036854775807.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Function Prototype

Member of: [`asc::std::barrier`](barrier.md).

```cpp
static constexpr long long max() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `long long` | Returns 9223372036854775807, the maximum initial arrival count. |

## Constraints

This static member can be queried as `barrier<>::max()` without constructing a barrier object.

## Example

Launch one block of one SIMT thread. Reserve space for 3 int values at out in global memory. Use separate GM storage aligned and sized for barrier<>. The long long result of max() is 9223372036854775807 in this implementation. Construct at that bound and register the same number of arrivals in one call. Storing 1 after wait shows that the phase at the upper bound completed. The bound is a count limit. Expected output: `[1, 1, 1]`.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/limits>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ void example_barrier_barrier_max(int* out, void* storage)
{
    using gate = s::barrier<>;
    constexpr long long limit = gate::max();
    static_assert(s::is_same_v<decltype(gate::max()), long long>);
    out[0] = limit == s::numeric_limits<long long>::max();
    out[1] = limit >= 2;
    auto* b = ::new (storage) gate(limit);
    auto token = b->arrive(limit);
    b->wait(static_cast<gate::arrival_token&&>(token));
    out[2] = 1;
    b->~gate();
}
```

## Related APIs

- [`asc::std::barrier`](barrier.md)
- [API list for this header](asc_std_barrier.md)
