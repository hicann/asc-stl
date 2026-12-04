# TIME_UTC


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

The global macro `TIME_UTC` identifies the UTC time base. The Host function timespec_get accepts this value as its second argument.

## Declaration

```cpp
#if (defined(__CCE__) || defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)) && !defined(TIME_UTC)
#define TIME_UTC 1
#endif
```

## Constraints

The Host uses the definition from <time.h>. Device compilation supplies 1 when the macro is undefined. This value identifies a time base. A kernel can consume a timestamp with its base supplied separately.

## Example

Run on one AI Core with room for 3 int values at out in global memory. The supplied record pairs 4 seconds and 125000000 nanoseconds with the UTC base. After checking its base, the kernel writes the whole seconds and remaining milliseconds. Expected output: `[1, 4, 125]`.

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_time_utc(__gm__ int* out)
{
    constexpr int requested = TIME_UTC;
    const s::timespec supplied{4, 125000000L};
    const int base = TIME_UTC;
    out[0] = requested > 0;
    out[1] = base == requested ? static_cast<int>(supplied.tv_sec) : -1;
    out[2] = base == requested ? static_cast<int>(supplied.tv_nsec / 1000000L) : -1;
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
