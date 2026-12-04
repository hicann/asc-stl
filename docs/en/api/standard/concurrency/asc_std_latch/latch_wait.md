# asc::std::latch::wait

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

`asc::std::latch::wait` waits for the corresponding synchronization phase, count, or permits to satisfy the completion condition.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

Member of: [`asc::std::latch`](latch.md).

```cpp
void wait() const noexcept;
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

If the operation can wait, the threads responsible for the remaining arrivals or releases must be able to run concurrently. In a single-thread kernel, satisfy the condition before waiting.

## Example

Run one SIMT thread. Reserve space for 2 int values at out in global memory. Use a separate global-memory allocation for storage with at least sizeof(Counter) bytes and alignof(Counter) alignment. wait() takes no arguments and returns void. Record the only outstanding arrival before waiting. Both waits then return with the count at zero without depending on another thread being scheduled. Expected output: `[1, 1]`.

```cpp
#include <asc/std/latch>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_latch_latch_wait(int* out, void* storage)
{
    using Counter = s::latch;
    auto* gate = ::new (storage) Counter(1);
    gate->count_down();
    gate->wait();
    out[0] = gate->try_wait();
    gate->wait();
    out[1] = gate->try_wait();
    gate->~Counter();
}
```

## Related APIs

- [`asc::std::latch`](latch.md)
- [API list for this header](asc_std_latch.md)
