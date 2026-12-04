# asc::std::counting_semaphore::acquire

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

Header: `<asc/std/semaphore>`.

`asc::std::counting_semaphore::acquire` waits for and consumes one semaphore permit.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Function Prototype

Member of: [`asc::std::counting_semaphore`](counting_semaphore.md).

```cpp
void acquire() noexcept;
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

If the operation can wait, the threads responsible for the remaining arrivals or releases must be able to run concurrently. In a single-thread kernel, satisfy the condition before waiting.

## Example

Run one SIMT thread. Reserve space for 3 int values at out in global memory. Use a separate global-memory allocation for storage with at least sizeof(Counter) bytes and alignof(Counter) alignment. The initial nonblocking attempt returns false because there are no permits. acquire() takes no arguments and returns void. Release two permits before calling it so there is no blocking. Exactly one permit remains available afterwards. Expected output: `[0, 1, 0]`.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_counting_semaphore_acquire(int* out, void* storage)
{
    using Counter = s::counting_semaphore<2>;
    auto* gate = ::new (storage) Counter(0);
    out[0] = gate->try_acquire();
    gate->release(2);
    gate->acquire();
    out[1] = gate->try_acquire();
    out[2] = gate->try_acquire();
    gate->~Counter();
}
```

## Related APIs

- [`asc::std::counting_semaphore`](counting_semaphore.md)
- [API list for this header](asc_std_semaphore.md)
