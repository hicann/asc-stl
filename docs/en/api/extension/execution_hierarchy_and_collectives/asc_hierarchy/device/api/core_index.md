# `asc::core_index`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

Return block_idx, the logical core index in this launch.

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
unsigned core_index() noexcept;
```

## Parameters

None.

## Return value

Return block_idx, the logical core index in this launch.

## Constraints

Use inside a launched SIMD kernel. Distinguish AIV sub-blocks of a mixed kernel with sub_block_index().

## Example

In a 1:2 mixed kernel, each AIV applies ReLU to a distinct 32-element tile. Both arrays start on cache-line boundaries.

```cpp
#include <asc/hierarchy>
#include <c_api/asc_simd.h>

extern "C" __global__ __mix__(1, 2) void relu_tiles(__gm__ const float* input, __gm__ float* output)
{
#if defined(__NPU_ARCH__)
    if ASC_IS_AIV {
        const unsigned tile = asc::core_index() * asc::sub_block_count() + asc::sub_block_index();
        const unsigned begin = tile * 32;
        for (unsigned i = begin; i < begin + 32; ++i) {
            const float x = input[i];
            output[i] = x > 0.0f ? x : 0.0f;
        }
    }
#endif
}
```

[Full operator context](../cores.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/core.h)
- [Logical cores and AIV sub-blocks](../cores.md)
