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

### SIMT · Flag batches that missed a deadline

The host supplies submission timestamps as seconds relative to the batch origin. The deadline is three seconds after that origin. `[2, 3, 4]` yields `[0, 0, 1]`. The device compares the supplied values.

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void classify_late_batches(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::time_t origin = 1700000000;
    const asc::std::time_t submitted = origin + input[i];
    output[i] = submitted > origin + 3;
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
