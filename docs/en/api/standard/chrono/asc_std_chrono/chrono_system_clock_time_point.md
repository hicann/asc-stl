# asc::std::chrono::system_clock::time_point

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

`asc::std::chrono::system_clock::time_point` is the time point type with `Clock` being `system_clock` and `Duration` being `nanoseconds`.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Declaration

Member of: [`asc::std::chrono::system_clock`](chrono_system_clock.md).

```cpp
// Declaration excerpt from inside the asc::std::chrono::system_clock class; template parameters and other members are provided by the enclosing class.
using time_point = ::asc::std::chrono::time_point<system_clock>;
```

## Constraints

- Arithmetic on calendar fields and timekeeping values can be used on the Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.
- This type provides the time point, the time unit, and related type aliases; the callable clock operations are governed by the corresponding member descriptions.

## Example

Inputs are system timestamps already captured on the Host, in nanoseconds. Represent each tick count as a device-side time point and export its epoch offset. Inputs [0, 1709164800000000345, -1] produce [0, 1709164800000000345, -1] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_system_clock_time_point(const long long* input, long long* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Clock = asc::std::chrono::system_clock;
    const Clock::rep raw = input[row];
    const Clock::time_point report{Clock::duration{raw}};
    output[row] = static_cast<long long>(report.time_since_epoch().count());
}
```

## Related APIs

- [`asc::std::chrono::system_clock`](chrono_system_clock.md)
- [API list for this header](asc_std_chrono.md)
