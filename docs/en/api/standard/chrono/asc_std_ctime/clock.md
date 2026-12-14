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

### SIMT · Record local ticks around a window sum

Each thread sums four byte-valued integers. Output adjacent words for the sum and elapsed ticks from two calls to `clock()` on that thread, saturated at `INT_MAX`. `[1,2,3,4]` yields a sum of 10. The tick count depends on the hardware execution.

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void measure_window_sum(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto begin = static_cast<unsigned long long>(asc::std::clock());
    int sum = 0;
    for (unsigned j = 0; j < 4; ++j) {
        sum += input[4 * i + j];
    }
    const auto ticks = static_cast<unsigned long long>(asc::std::clock()) - begin;
    output[2 * i] = sum;
    output[2 * i + 1] = ticks > 2147483647ULL ? 2147483647 : static_cast<int>(ticks);
}
```

### SIMD · Capture local ticks for a vector-core feature copy

Each core copies eight integers and samples its own clock twice, waiting for the transfer to finish before the second sample. Allocate 16 output words per row. The first eight hold data, the ninth holds elapsed ticks saturated at `INT_MAX`, and the rest are zero. Align both buffers to 32 bytes and launch `count` vector cores.

```cpp
#include <asc/std/ctime>
#include "c_api/asc_simd.h"

__global__ __vector__ void time_feature_copy(__gm__ int* data, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    __ubuf__ int tile[8], report[8];
    const auto begin = static_cast<unsigned long long>(asc::std::clock());
    asc_copy_gm2ub(tile, data + 8 * row, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 16 * row, tile, sizeof(tile));
    asc_sync();
    const auto ticks = static_cast<unsigned long long>(asc::std::clock()) - begin;
    report[0] = ticks > 2147483647ULL ? 2147483647 : static_cast<int>(ticks);
    for (unsigned j = 1; j < 8; ++j) {
        report[j] = 0;
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 16 * row + 8, report, sizeof(report));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
