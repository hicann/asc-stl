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

### SIMT · Advance sample timestamps by 250 milliseconds

Each input is a millisecond within the same second, from 0 to 999. Add 250 milliseconds, normalize, and output seconds and residual milliseconds. `[0, 749, 750, 999]` produces `[10,250, 10,999, 11,0, 11,249]`.

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void normalize_deadlines(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::timespec deadline{10, static_cast<long>(input[i]) * 1000000L};
    deadline.tv_nsec += 250000000L;
    if (deadline.tv_nsec >= 1000000000L) {
        ++deadline.tv_sec;
        deadline.tv_nsec -= 1000000000L;
    }
    output[2 * i] = static_cast<int>(deadline.tv_sec);
    output[2 * i + 1] = static_cast<int>(deadline.tv_nsec / 1000000L);
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
