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

The kernel writes 2 integers to `out` in global memory. On device, clock_t is long long. The supplied readings 80 and 95 differ by 15 ticks. Converting the difference to time requires the time base of the counter in use. Expected output: `[1, 15]`.

```cpp
#include <asc/std/ctime>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_clock_t(__gm__ int* out)
{
    const s::clock_t start = 80;
    const s::clock_t finish = 95;
    out[0] = s::is_same_v<s::clock_t, long long>;
    out[1] = static_cast<int>(finish - start);
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
