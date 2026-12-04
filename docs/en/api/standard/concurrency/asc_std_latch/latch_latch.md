# asc::std::latch::latch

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

`asc::std::latch::latch` initializes a `latch` object with the constructor form listed on this page.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

```cpp
constexpr explicit latch(ptrdiff_t expected) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `expected` | Input | Signed ptrdiff_t initial count in [0, max()]. Zero allows waits to return immediately. |

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

Launch one block of one SIMT thread. Reserve three ints in global memory at out and separate aligned storage of at least sizeof(Counter) bytes for the object. The zero-count object is ready immediately. After destruction, reconstruct it at the same address with the maximum legal count. It is initially closed. Subtracting that full count in one operation opens it. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/latch>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_latch_latch_latch(int* out, void* storage)
{
    using Counter = s::latch;
    auto* gate = ::new (storage) Counter(0);
    out[0] = gate->try_wait();
    gate->~Counter();
    gate = ::new (storage) Counter(Counter::max());
    out[1] = gate->try_wait();
    gate->count_down(Counter::max());
    out[2] = gate->try_wait();
    gate->~Counter();
}
```

## Related APIs

- [API list for this header](asc_std_latch.md)
