# asc::std::lcm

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

Header: `<asc/std/numeric>`.

`asc::std::lcm` computes the least common multiple of two integers.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

```cpp
namespace asc::std {
template<class T, class U> constexpr common_type_t<T, U> lcm(T left, U right);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The integer type of the left operand; excludes bool. |
| `U` | The integer type of the right operand; excludes bool. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left integer operand for computing the least common multiple. |
| `right` | Input | The right integer operand for computing the least common multiple. |

## Return Value

| Return type | Description |
| --- | --- |
| `common_type_t<T, U>` | The computed least common multiple of the two integers. |

## Constraints

- The template parameters `T` and `U` must be integer types and not `bool`; otherwise a compile-time assertion is triggered.
- The absolute values of both parameters and the least common multiple result must all be representable by the common result type `common_type_t<T, U>`; when this precondition is violated, the result is not guaranteed.

## Example

### SIMT · Find a common period for cycling samplers

Two samplers start together and update every a and b steps respectively. Each thread finds the first positive step at which both update again. Periods (6, 8) and (4, 12) yield [24, 12]. Both periods are positive and their least common multiple must fit in unsigned.

Launch a one-dimensional grid with at least `count` threads. Use separate input and output buffers.

```cpp
#include <asc/std/numeric>

__global__ void common_period(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = asc::std::lcm(input[2 * i], input[2 * i + 1]);
}
```

### SIMD · Copy aligned tiles from interleaved RGB data

Each RGB pixel occupies three unsigned values. Transfers use 32-byte units of eight unsigned values. The control code uses lcm at compile time to find the smallest aligned tile containing whole pixels: 24 elements or eight pixels. Each core skips one input tile then copies the next. Use separate 32-byte-aligned GM buffers holding 2 × count input tiles and count output tiles. With increasing inputs starting at zero and count = 2, the output contains 24…47 and 72…95.

Launch `count` vector cores and use separate input and output buffers.

```cpp
#include <asc/std/numeric>
#include "c_api/asc_simd.h"

__global__ __vector__ void extract_rgb_tile(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    constexpr unsigned elements = asc::std::lcm(3u, 32u / sizeof(unsigned));
    __ubuf__ unsigned staging[elements];
    asc_copy_gm2ub(staging, input + (2 * row + 1) * elements, sizeof(staging));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * elements, staging, sizeof(staging));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
