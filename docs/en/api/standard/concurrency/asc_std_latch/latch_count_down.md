# asc::std::latch::count_down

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

`asc::std::latch::count_down` decrements the latch count without waiting for it to reach zero.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

Member of: [`asc::std::latch`](latch.md).

```cpp
void count_down(ptrdiff_t update = 1) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `update` | Input | The amount by which the count is decremented this time; must be a positive number and must not exceed the remaining count. |

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

Run one SIMT thread. Reserve space for 2 int values at out in global memory. Use a separate global-memory allocation for storage with at least sizeof(Counter) bytes and alignof(Counter) alignment. The explicit ptrdiff_t argument 2 reduces the count from 3 to 1. Omitting the argument subtracts one, so the second observation is true. Each update must be positive and no larger than the remaining count. Expected output: `[0, 1]`.

```cpp
#include <asc/std/latch>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_latch_latch_count_down(int* out, void* storage)
{
    using Counter = s::latch;
    auto* gate = ::new (storage) Counter(3);
    gate->count_down(2);
    out[0] = gate->try_wait();
    gate->count_down();
    out[1] = gate->try_wait();
    gate->~Counter();
}
```

## Related APIs

- [`asc::std::latch`](latch.md)
- [API list for this header](asc_std_latch.md)
