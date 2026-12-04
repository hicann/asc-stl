# asc::std::timespec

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

`asc::std::timespec` stores a time value in seconds and nanoseconds fields.

Standard semantics reference: [cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime).

## Declaration

The following is the device declaration. The Host uses the system timespec type.

```cpp
namespace asc::std {
struct timespec {
    time_t tv_sec;
    long tv_nsec;
};
} // namespace asc::std
```

## Constraints

Store whole seconds in tv_sec and the remaining nanoseconds in tv_nsec. For a normalized time the nanosecond field ranges from 0 through 999999999.

## Example

The kernel writes 3 integers to `out` in global memory. On device tv_sec is time_t and tv_nsec is long. One nanosecond after 2 seconds and 999999999 nanoseconds is represented as 3 seconds and 0 nanoseconds. The example updates the fields explicitly. Expected output: `[2, 999999999, 3]`.

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_timespec(__gm__ int* out)
{
    s::timespec stamp{2, 999999999L};
    out[0] = static_cast<int>(stamp.tv_sec);
    out[1] = static_cast<int>(stamp.tv_nsec);
    stamp.tv_sec += 1;
    stamp.tv_nsec = 0;
    out[2] = static_cast<int>(stamp.tv_sec);
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
