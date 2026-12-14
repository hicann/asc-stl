# asc::std::clock_t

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

`asc::std::clock_t` is the processor clock count type returned by clock(); Host reuses the platform time.h, and the device side uses long long.

Standard semantics reference: [cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime).

## Declaration

Host uses the same-named type from the system `<time.h>`; the device side uses `long long`.

```cpp
namespace asc::std {
// Host
using ::clock_t;
}
```

The corresponding type declaration on the device side is:

```cpp
namespace asc::std {
using clock_t = long long;
}
```

## Constraints

On device the type holds ticks. Compare values from the same counter and establish its time base before converting to time.

## Example

### SIMT · Flag work that exceeds a local tick budget

Inputs are nonnegative durations previously sampled on the same device counter. Convert to `clock_t` and compare against a budget of eight ticks. `[0,8,9]` gives `[0,0,1]`.

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void mark_slow_groups(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::clock_t elapsed = input[i];
    constexpr asc::std::clock_t budget = 8;
    output[i] = elapsed > budget;
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
