# asc::std::difftime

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

`asc::std::difftime` computes the difference in seconds between two time values.

Standard semantics reference: [cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime).

## Function Prototype

```cpp
namespace asc::std {
constexpr double difftime(time_t end, time_t start) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `end` | Input | The calendar time of the end instant (time_t, in seconds). |
| `start` | Input | The calendar time of the start instant (time_t, in seconds); returns the difference in seconds of end minus start. |

## Return Value

| Return type | Description |
| --- | --- |
| `double` | The difference `end - start` in seconds. The result is negative when `end` is earlier than `start` and zero when they are equal. |

## Constraints

Supply two values that use the same time origin and are expressed in seconds. The function subtracts these inputs without reading a clock.

The implementation finds the magnitude of the integer difference before converting to double. Two adjacent large timestamps therefore differ by one second. Differences beyond the exact integer range of double may be rounded.

## Example

### SIMT · Measure signed lag between adjacent samples

Each record holds two sample offsets from the same origin. An origin of `2^54` seconds illustrates that subtracting the integers first preserves adjacent ticks. Offset pairs `[(4,5),(8,6)]` yield double-precision durations `[1.0,-2.0]`.

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void lag_in_seconds(const int* input, double* seconds, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::time_t origin = 1LL << 54;
    const auto first = origin + input[2 * i];
    const auto second = origin + input[2 * i + 1];
    seconds[i] = asc::std::difftime(second, first);
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
