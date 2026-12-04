# asc::std::latch::try_wait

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

Header: `<asc/std/latch>`.

`asc::std::latch::try_wait` non-blockingly checks whether the latch count has already reached zero.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

Member of: [`asc::std::latch`](latch.md).

```cpp
bool try_wait() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns true for a zero count and false while arrivals remain. The query leaves the count unchanged. |

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

Run one SIMT thread. Reserve space for 4 int values at out in global memory. Use a separate global-memory allocation for storage with at least sizeof(Counter) bytes and alignof(Counter) alignment. The no-argument try_wait() returns bool. Checking twice at count one yields false twice because querying leaves the count unchanged. Both checks after the decrement to zero return true. Expected output: `[0, 0, 1, 1]`.

```cpp
#include <asc/std/latch>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_latch_latch_try_wait(int* out, void* storage)
{
    using Counter = s::latch;
    auto* gate = ::new (storage) Counter(1);
    out[0] = gate->try_wait();
    out[1] = gate->try_wait();
    gate->count_down();
    out[2] = gate->try_wait();
    out[3] = gate->try_wait();
    gate->~Counter();
}
```

## Related APIs

- [`asc::std::latch`](latch.md)
- [API list for this header](asc_std_latch.md)
