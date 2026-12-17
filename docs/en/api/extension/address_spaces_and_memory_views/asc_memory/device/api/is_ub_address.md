# `asc::is_ub_address`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Test whether the pointer denotes unified buffer memory.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
__aicore__ bool is_ub_address(const void* pointer) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `pointer` | Pointer or integer address to query or convert. |

## Return value

Test whether the pointer denotes unified buffer memory.

## Constraints

Use in SIMT device code. A null pointer yields false.

## Example

```cpp
#include <asc/memory>

__global__ void classify_buffer(const float* samples, unsigned* flags)
{
    if (threadIdx.x == 0) flags[blockIdx.x] = asc::is_ub_address(samples);
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/simt_address_space.h)
- [Address spaces, alignment and temporary storage](../address.md)
