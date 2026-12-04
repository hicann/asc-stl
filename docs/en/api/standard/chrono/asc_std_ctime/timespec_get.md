# asc::std::timespec_get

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

On the Host, timespec_get forwards the timespec pointer and the requested time base to the system function. Use TIME_UTC to request the current calendar time.

Standard semantics reference: [cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime).

## Function Prototype

The following entry point is provided only on the Host.

```cpp
namespace asc::std {
[[nodiscard]] int timespec_get(timespec* ts, int base) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `ts` | Output | The output time structure; must point to a valid writable timespec object. |
| `base` | Input | The time base; use TIME_UTC to request the current calendar time. Unsupported bases return 0. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | On success, returns base and writes to ts; on failure, returns 0. |

## Constraints

- A successful Host call writes the time into the supplied timespec and returns its time base.

## Host Example

Read the current UTC time. On success the return value is `TIME_UTC` and the nanoseconds field lies between 0 and 999999999.

```cpp
#include <asc/std/ctime>

bool example()
{
    asc::std::timespec value{};
    const int status = asc::std::timespec_get(&value, TIME_UTC);
    return status == TIME_UTC && value.tv_nsec >= 0 && value.tv_nsec < 1000000000L;
}
```

## Example

For a single-core launch, `out` must hold at least 2 `int` values. A kernel can use a timespec supplied by its caller. This example separates 3 seconds and 250000000 nanoseconds into whole seconds and remaining milliseconds, giving 3 and 250. Query the calendar clock with timespec_get and TIME_UTC on the Host. Expected output: `[3, 250]`.

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_timespec_get(__gm__ int* out)
{
    const s::timespec supplied{3, 250000000L};
    out[0] = static_cast<int>(supplied.tv_sec);
    out[1] = static_cast<int>(supplied.tv_nsec / 1000000L);
}
```

This compilation example supplies a writable timespec pointer and TIME_UTC. Device code cannot make this query because its header has no timespec_get declaration.

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_ctime_timespec_get(__gm__ int* out)
{
    s::timespec stamp{};
    out[0] = s::timespec_get(&stamp, TIME_UTC);
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
