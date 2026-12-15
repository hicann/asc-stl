# `asc::core_count`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

Return block_num, the number of logical cores in this launch.

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
unsigned core_count() noexcept;
```

## Parameters

None.

## Return value

Return block_num, the number of logical cores in this launch.

## Constraints

Use inside a launched SIMD kernel. Distinguish AIV sub-blocks of a mixed kernel with sub_block_index().

## Example

```cpp
#include <asc/hierarchy>

__global__ __vector__ void add_bias(__gm__ float* output, unsigned n, float bias)
{
    for (auto i = asc::core_index(); i < n; i += asc::core_count()) output[i] += bias;
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/core.h)
- [Logical cores and AIV sub-blocks](../cores.md)
