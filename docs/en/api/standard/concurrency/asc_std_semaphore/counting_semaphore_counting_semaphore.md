# asc::std::counting_semaphore::counting_semaphore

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

The constructor in `<asc/std/semaphore>` initializes an object with an explicit number of permits. One participant must finish initializing the object before it is shared.

## Function Prototype

AI Core SIMT requires the initial argument. On the Host it may be omitted and defaults to zero.

```cpp
// AI Core SIMT
explicit counting_semaphore(long long initial) noexcept;

// Host
explicit counting_semaphore(long long initial = 0) noexcept;
```

## Parameters

initial is a long long in the closed interval [0, max()]. The capacity specified by the template may differ from the number of permits currently available.

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

Launch one SIMT thread with space for four ints in global memory at out. Use separate global memory at storage aligned for Counter and at least sizeof(Counter) bytes long. Initialize the first object with zero permits and try once. Destroy it before constructing a new one at capacity two in the same storage. Two attempts succeed and the third finds it empty. Expected output: `[0, 1, 1, 0]`.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_counting_semaphore_counting_semaphore(int* out, void* storage)
{
    using Counter = s::counting_semaphore<2>;
    auto* gate = ::new (storage) Counter(0);
    out[0] = gate->try_acquire();
    gate->~Counter();
    gate = ::new (storage) Counter(Counter::max());
    out[1] = gate->try_acquire();
    out[2] = gate->try_acquire();
    out[3] = gate->try_acquire();
    gate->~Counter();
}
```

## Related APIs

- [API list for this header](asc_std_semaphore.md)
