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

### SIMT · Select UTC-tagged trace records

Each record contains a time base and nanoseconds within a second. Convert `TIME_UTC` records to milliseconds and mark other bases with -1. The default device configuration defines `TIME_UTC` as 1, so `[(1,250000000),(0,250000000)]` yields `[250,-1]`.

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void decode_trace_time(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int base = input[2 * i];
    const int nanos = input[2 * i + 1];
    output[i] = base == TIME_UTC ? nanos / 1000000 : -1;
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
