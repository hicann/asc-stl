# asc::std::counting_semaphore::release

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

`asc::std::counting_semaphore::release` increases the semaphore permits by the specified amount and lets waiters that can make progress continue execution.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Function Prototype

Member of: [`asc::std::counting_semaphore`](counting_semaphore.md).

```cpp
void release(long long update = 1) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `update` | Input | Nonnegative number of permits to add, of type long long. Zero adds no permit. The resulting count must be at most max(). |

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

Launch one SIMT thread. Reserve five ints at out and separate global memory at storage aligned for Counter with room for sizeof(Counter) bytes. The initial count is zero; release(0) leaves it empty. The default argument adds one permit and the explicit 2 adds two more. The next three acquisitions succeed and the following attempt finds the count back at zero. Expected output: `[0, 1, 1, 1, 0]`.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_counting_semaphore_release(int* out, void* storage)
{
    using Counter = s::counting_semaphore<3>;
    auto* gate = ::new (storage) Counter(0);
    gate->release(0);
    out[0] = gate->try_acquire();
    gate->release();
    gate->release(2);
    out[1] = gate->try_acquire();
    out[2] = gate->try_acquire();
    out[3] = gate->try_acquire();
    out[4] = gate->try_acquire();
    gate->~Counter();
}
```

## Related APIs

- [`asc::std::counting_semaphore`](counting_semaphore.md)
- [API list for this header](asc_std_semaphore.md)
