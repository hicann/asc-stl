# asc::std::chrono::floor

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

Header: `<asc/std/chrono>`.

`asc::std::chrono::floor` converts a duration or time point to the specified precision, rounding toward negative infinity.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std::chrono {
template<class ToDuration, class Clock, class Duration> [[nodiscard]] constexpr time_point<Clock, ToDuration> floor(const time_point<Clock, Duration>& value);
} // namespace asc::std::chrono
```

### Prototype 2

```cpp
namespace asc::std::chrono {
template<class ToDuration, class Rep, class Period> [[nodiscard]] constexpr ToDuration floor(const duration<Rep, Period>& value);
} // namespace asc::std::chrono
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ToDuration` | The target duration type to convert to. |
| `Clock` | The clock type the time point belongs to, for example system_clock. |
| `Duration` | The duration type of the source time point. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The time point to be converted with rounding down. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ToDuration` | The duration type of the conversion result; it determines the result's count representation and timekeeping unit. |
| `Rep` | The count representation type of the input duration. |
| `Period` | The number of seconds corresponding to one count unit of the input duration, expressed as a ratio. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The duration to be converted with rounding down. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `time_point<Clock, ToDuration>` | Returns the duration or time point converted according to the selected precision and rounding rule. |
| Prototype 2 | `ToDuration` | Returns the duration or time point converted according to the selected precision and rounding rule. |

## Constraints

- Provides value operations and the six explicit relational operators.
- Supports user-defined clocks, value operations, and the six explicit relational operators.

## Example

### SIMT

Inputs are signed millisecond offsets. Round down to the containing second. Inputs [1500, 2500, -1500] produce [1, 2, -2] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_floor(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const asc::std::chrono::milliseconds tick{input[row]};
    output[row] = static_cast<int>(asc::std::chrono::floor<asc::std::chrono::seconds>(tick).count());
}
```

### SIMD

Each core floors a supplied millisecond offset to a one-second bucket and broadcasts the ID to eight consumer shards. Inputs 1500, 2500 and -1500 produce eight copies of 1, 2 and -2 respectively. Align the output to 32 bytes.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void broadcast_bucket(__ubuf__ int* buffer, int bucket)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t values;
    asc_duplicate_scalar(values, bucket, mask);
    asc_storealign(buffer, values, mask);
}

__global__ __vector__ void broadcast_second_bucket(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const asc::std::chrono::milliseconds offset{input[row]};
    const auto second = asc::std::chrono::floor<asc::std::chrono::seconds>(offset);
    __ubuf__ int buckets[8];
    broadcast_bucket(buckets, static_cast<int>(second.count()));
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, buckets, sizeof(buckets));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_chrono.md)
