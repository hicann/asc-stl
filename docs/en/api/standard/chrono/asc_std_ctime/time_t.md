# asc::std::time_t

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

`asc::std::time_t` is the calendar time value type; Host reuses the platform time.h, and the device side provides the long long type but does not provide the wall-clock time() entry.

Standard semantics reference: [cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime).

## Declaration

Host uses the same-named type from the system `<time.h>`; the device side uses `long long`.

```cpp
namespace asc::std {
// Host
using ::time_t;
}
```

The corresponding type declaration on the device side is:

```cpp
namespace asc::std {
using time_t = long long;
}
```

## Constraints

Device code can store a caller-supplied value in seconds and pass it to difftime. Obtain the current calendar time on the Host before passing it to a kernel.

## Example

The kernel writes 3 integers to `out` in global memory. The device uses signed long long for the supplied seconds. The value −1 remains negative and the difference from −1 to 2 is three seconds. Here −1 is input data. Expected output: `[1, 1, 3]`.

```cpp
#include <asc/std/ctime>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_time_t(__gm__ int* out)
{
    const s::time_t before = -1;
    const s::time_t after = 2;
    out[0] = s::is_same_v<s::time_t, long long>;
    out[1] = before < 0;
    out[2] = static_cast<int>(after - before);
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
