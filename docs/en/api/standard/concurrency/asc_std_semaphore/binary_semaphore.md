# asc::std::binary_semaphore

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

`asc::std::binary_semaphore` provides an alias of a counting semaphore whose maximum permit count is one.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Declaration

```cpp
namespace asc::std {
using binary_semaphore = counting_semaphore<1>;
} // namespace asc::std
```

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

The copy constructor and copy assignment operator are deleted. Threads access the same synchronization object through a pointer or reference.

## Example

Run one SIMT thread. Reserve space for 3 int values at out in global memory. Use a separate global-memory allocation for storage with at least sizeof(Counter) bytes and alignof(Counter) alignment. binary_semaphore is an alias for counting_semaphore<1>. The single initial permit can be taken once. A second attempt fails. Releasing one permit enables another acquisition. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_binary_semaphore(int* out, void* storage)
{
    using Counter = s::binary_semaphore;
    auto* gate = ::new (storage) Counter(1);
    out[0] = gate->try_acquire();
    out[1] = gate->try_acquire();
    gate->release();
    out[2] = gate->try_acquire();
    gate->~Counter();
}
```

## Related APIs

- [API list for this header](asc_std_semaphore.md)
