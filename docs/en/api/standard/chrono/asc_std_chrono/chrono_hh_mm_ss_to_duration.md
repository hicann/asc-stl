# asc::std::chrono::hh_mm_ss::to_duration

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

`asc::std::chrono::hh_mm_ss::to_duration` combines the current time fields into a duration value.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`asc::std::chrono::hh_mm_ss`](chrono_hh_mm_ss.md).

```cpp
// Declaration excerpt from inside the asc::std::chrono::hh_mm_ss class; template parameters and other members are provided by the enclosing class.
[[nodiscard]] constexpr precision to_duration() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `precision` | Combines the hours, minutes, seconds, and fractional seconds with the recorded sign, returning the total duration at precision. |

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Each record supplies a known millisecond count. Reassemble the fields as signed milliseconds. Inputs [3661234, -2500, 0] produce [3661234, -2500, 0] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_hh_mm_ss_to_duration(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Parts = asc::std::chrono::hh_mm_ss<asc::std::chrono::milliseconds>;
    const Parts parts{asc::std::chrono::milliseconds{input[row]}};
    const Parts::precision interval = parts.to_duration();
    output[row] = static_cast<int>(interval.count());
}
```

## Related APIs

- [`asc::std::chrono::hh_mm_ss`](chrono_hh_mm_ss.md)
- [API list for this header](asc_std_chrono.md)
