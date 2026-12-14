# asc::std::alignment_of_v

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

`asc::std::alignment_of_v` obtains the alignment requirement of a type at compile time, providing the result as a size_t variable template.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

The following declaration summary uses the `value` of the public trait class to express the equivalent constant value.

```cpp
namespace asc::std {
template<class T>
inline constexpr size_t alignment_of_v = alignment_of<T>::value;
} // namespace asc::std
```

## Constraints

- `T` must make `alignof(T)` valid, for example a complete object type, a reference to a valid object type, or an array whose element type is complete. `void`, functions, and incomplete classes must not be used.
- The result is in bytes and represents the alignment requirement of an object of the type; the query allocates no memory.

## Example

### SIMT programming: Select aligned buffer offsets

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the result using the type rule shown.

```cpp
#include <asc/std/type_traits>

namespace traits_alignment_of_v {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    constexpr auto alignment = asc::std::alignment_of_v<T>;
    return static_cast<T>(x % alignment == 0);
}
}

__global__ void run_alignment_of_v(const unsigned* left, const unsigned* right,
                          unsigned* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_alignment_of_v::evaluate(left[i], right[i]);
    }
}
```

### SIMD programming: Select aligned tiles by byte offset

Each vector core selects a row from an index table and transfers 32 contiguous bytes. The input must cover every referenced tile.

```cpp
#include <asc/std/type_traits>
#include "c_api/asc_simd.h"

__global__ __vector__ void transfer_alignment_of_v(__gm__ float* input, __gm__ unsigned* offsets, __gm__ float* output)
{
    asc_init();
    const unsigned row = block_idx;
    constexpr auto alignment = asc::std::alignment_of_v<float[8]>;
    const unsigned delta = offsets[row];
    if ((delta % alignment) != 0 || (delta % 32) != 0) {
        return;
    }
    const unsigned first = delta / sizeof(float);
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
