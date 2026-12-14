# asc::std::chrono::local_time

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

`asc::std::chrono::local_time` combines `Duration` with the `local_t` tag into a local time point type and performs no time zone conversion; its epoch count is obtained through `time_since_epoch()`.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Declaration

```cpp
namespace asc::std::chrono {
template<class Duration> using local_time = time_point<local_t, Duration>;
} // namespace asc::std::chrono
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Duration` | The duration type of the local time point; Clock is fixed to local_t. |

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Advance each local timeline boundary by one second. Inputs [-1, 0, 2] produce [0, 1, 3] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_local_time(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Edge = asc::std::chrono::local_time<asc::std::chrono::seconds>;
    const Edge start{asc::std::chrono::seconds{input[row]}};
    const auto end = start + asc::std::chrono::seconds{1};
    output[row] = static_cast<int>(end.time_since_epoch().count());
}
```

## Related APIs

- [API list for this header](asc_std_chrono.md)
