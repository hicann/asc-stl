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

## Example

### Host · Timestamp a host dispatch record

Before dispatching work, fill a trace record with calendar time. A failure sentinel prevents publication. On success the returned value equals the stored timestamp.

```cpp
#include <asc/std/ctime>

bool stamp_dispatch()
{
    struct Dispatch {
        asc::std::time_t submitted;
    };
    Dispatch trace{};
    const auto result = asc::std::time(&trace.submitted);
    return result != static_cast<asc::std::time_t>(-1) && trace.submitted == result;
}
```

### 拒编 · Device calendar-time boundary

Pass calendar timestamps in from the host. Attempting to query the host calendar clock in device code diagnoses a missing member.

```cpp
#include <asc/std/ctime>

__global__ __vector__ void rejected_device_time(__gm__ int* output)
{
    asc::std::time_t stamp{};
    output[0] = asc::std::time(&stamp) != -1;
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
