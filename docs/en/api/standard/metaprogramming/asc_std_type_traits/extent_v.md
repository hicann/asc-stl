# asc::std::extent_v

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

Header: `<asc/std/type_traits>`.

`asc::std::extent_v` obtains the number of elements along the specified array dimension, providing the result as a size_t variable template.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

The following declaration summary uses the `value` of the public trait class to express the equivalent constant value.

```cpp
namespace asc::std {
template<class T, unsigned int Index = 0>
inline constexpr size_t extent_v = extent<T, Index>::value;
} // namespace asc::std
```

## Constraints

- Provides the trait class and the _v helper form.

## Example

### SIMT programming: Flatten a record index using its static shape

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the result using the type rule shown.

```cpp
#include <asc/std/type_traits>

namespace traits_extent_v {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    constexpr auto width = asc::std::extent_v<T[2][3], 1>;
    return x * static_cast<T>(width) + y;
}
}

__global__ void run_extent_v(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_extent_v::evaluate(left[i], right[i]);
    }
}
```

### SIMD programming: Copy feature tiles using the static row width

Each vector core selects a row from an index table and transfers 32 contiguous bytes. The input must cover every referenced tile.

```cpp
#include <asc/std/type_traits>
#include "c_api/asc_simd.h"

__global__ __vector__ void transfer_extent_v(__gm__ float* input, __gm__ unsigned* offsets, __gm__ float* output)
{
    asc_init();
    const unsigned row = block_idx;
    constexpr auto width = asc::std::extent_v<float[2][8], 1>;
    const unsigned first = offsets[row] * width;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + first, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * 8, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
