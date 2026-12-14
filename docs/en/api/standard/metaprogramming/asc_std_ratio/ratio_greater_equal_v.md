# asc::std::ratio_greater_equal_v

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

Header: `<asc/std/ratio>`.

`asc::std::ratio_greater_equal_v` compares the numerical values of the ratio types `R1` and `R2`. The result is true for `R1 >= R2`. Read the Boolean variable directly.

Standard semantics reference: [cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio).

## Declaration

```cpp
namespace asc::std {
template<class R1, class R2> inline constexpr bool ratio_greater_equal_v = ratio_greater_equal<R1, R2>::value;
} // namespace asc::std
```

## Constraints

Supply two `ratio` types. Comparison uses the reduced numerator and denominator, so `ratio<2, 4>` and `ratio<1, 2>` compare equal.

## Example

### SIMT programming: Select a calibration table by sampling period

The two input tables hold standard and alternative calibration values. Select the alternative table when the sampling periods satisfy source >= threshold. A source period of 3/40 seconds and a threshold of 1/10 seconds select the standard table. Launch a one-dimensional grid over the actual element count. Extra threads return before accessing either buffer.

```cpp
#include <asc/std/ratio>

__global__ void apply_ratio_greater_equal_v(const float* standard, const float* alternative, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using source = asc::std::ratio<3, 40>;
    using threshold = asc::std::ratio<1, 10>;
    constexpr bool use_alternative = asc::std::ratio_greater_equal_v<source, threshold>;
    output[i] = use_alternative ? alternative[i] : standard[i];
}
```

### SIMD programming: Select a calibration table by sampling period for tiled input

The two input tables hold standard and alternative calibration values. Select the alternative table when the sampling periods satisfy source >= threshold. A source period of 3/40 seconds and a threshold of 1/10 seconds select the standard table. Each core transfers one 32-byte tile from the selected table.

```cpp
#include <asc/std/ratio>
#include "c_api/asc_simd.h"

__global__ __vector__ void apply_ratio_greater_equal_v_tile(__gm__ float* standard, __gm__ float* alternative,
                                               __gm__ float* output)
{
    asc_init();
    using source = asc::std::ratio<3, 40>;
    using threshold = asc::std::ratio<1, 10>;
    constexpr bool use_alternative = asc::std::ratio_greater_equal_v<source, threshold>;
    const unsigned offset = 8 * block_idx;
    __gm__ float* input = use_alternative ? alternative : standard;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + offset, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_ratio.md)
