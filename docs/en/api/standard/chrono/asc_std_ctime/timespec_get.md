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

- Assertions check that `ts` is non-null. Unsupported time bases still return `0`.
- A successful Host call writes the time into the supplied timespec and returns its time base.

## Example

### Host · Capture seconds and nanoseconds at batch submission

The host samples the batch submission time with `TIME_UTC`. Check the returned base and a nanosecond field in `[0, 1000000000)`. The two fields can then be passed to the kernel as metadata.

```cpp
#include <asc/std/ctime>

bool timestamp_batch()
{
    asc::std::timespec submitted{};
    const int base = asc::std::timespec_get(&submitted, TIME_UTC);
    return base == TIME_UTC && submitted.tv_nsec >= 0 && submitted.tv_nsec < 1000000000L;
}
```

### 拒编 · Device calendar-time boundary

Pass calendar timestamps in from the host. Attempting to query the host calendar clock in device code diagnoses a missing member.

```cpp
#include <asc/std/ctime>

__global__ __vector__ void rejected_device_timespec_get(__gm__ int* output)
{
    asc::std::timespec stamp{};
    output[0] = asc::std::timespec_get(&stamp, TIME_UTC);
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
