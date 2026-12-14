# asc::std::size_t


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

Including <asc/std/ctime> makes size_t available for object sizes in bytes. Its type matches the unsigned integer returned by sizeof.

## Declaration

```cpp
namespace asc::std {
#if defined(__CCE__) || defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
using size_t = __SIZE_TYPE__;
#else
using ::size_t;
#endif
}
```

## Constraints

The Host imports the system type from <time.h>. Device code uses the compiler’s size type. Use the field types of timespec for seconds and nanoseconds.

## Example

### SIMT · Gather the final sample of a trace window

Each record holds a length from 0 to 3 and three reserved sample slots. Use `size_t` for the record and final sample offsets. An empty window yields -1. Records `[2,5,8,0]` and `[0,0,0,0]` yield `[8,-1]`.

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void gather_latest_tick(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::size_t base = 4 * i;
    const auto length = static_cast<asc::std::size_t>(input[base]);
    output[i] = length == 0 ? -1 : input[base + length];
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
