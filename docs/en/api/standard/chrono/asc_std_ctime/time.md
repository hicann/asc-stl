# asc::std::time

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

`asc::std::time` is provided by `<asc/std/ctime>`; it returns the calendar time value since the epoch and is available on the host side.

Standard semantics reference: [cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime).

## Function Prototype

The following entry point is provided only on the Host.

```cpp
namespace asc::std {
[[nodiscard]] time_t time(time_t* timer) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `timer` | Output | May be null; when non-null, the calendar time equal to the return value is written to it. |

## Return Value

| Return type | Description |
| --- | --- |
| `time_t` | The current calendar time; returns time_t(-1) when it cannot be obtained. When timer is non-null, the result is also written to *timer. |

## Constraints

- Returns the calendar time value since the epoch, available on the host side.

## Host Example

Passing `&stored` returns the calendar time and stores the same value in `stored` on success.

```cpp
#include <asc/std/ctime>

bool example()
{
    asc::std::time_t stored{};
    const auto observed = asc::std::time(&stored);
    return observed != static_cast<asc::std::time_t>(-1) && stored == observed;
}
```

## Example

Run on one AI Core with space for 1 int value at out in global memory. Only the Host provides time(time_t*). A kernel can use a calendar-second value obtained by the caller. The fixed value 42 demonstrates how to consume that input without querying a calendar clock. Expected output: `[42]`.

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_time(__gm__ int* out)
{
    const s::time_t supplied = 42;
    out[0] = static_cast<int>(supplied);
}
```

This device compilation example passes a valid time_t pointer. The device header has no time declaration, so the call must be rejected.

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_ctime_time(__gm__ int* out)
{
    s::time_t stored{};
    out[0] = static_cast<int>(s::time(&stored));
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
