# asc::std::clock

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

Header: `<asc/std/ctime>`.

`asc::std::clock` returns the processor clock tick count of the current execution environment.

Standard semantics reference: [cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime).

## Function Prototype

```cpp
namespace asc::std {
clock_t clock() noexcept;
} // namespace asc::std
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `clock_t` | Returns the processor clock tick count of the current execution environment. |

## Constraints

A SIMD kernel reads get_sys_cnt and a SIMT kernel reads clock64. Compare readings of the same counter and account for wraparound. Converting the difference to seconds requires the time base of that counter.

The Host forwards to ::clock(), which reports processor time consumed by the program and may return clock_t(-1) when unavailable.

## Example

The kernel writes one integer to `out` in global memory. Read the local counter twice on the same execution unit. Over this interval without wraparound, the second reading may equal or exceed the first. The readings are ticks and do not identify a calendar date. Expected output: `[1]`.

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_clock(__gm__ int* out)
{
    const s::clock_t begin = s::clock();
    const s::clock_t end = s::clock();
    out[0] = end >= begin;
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
