# Logical cores and AIV sub-blocks

## Product support

Ascend 950PR and 950DT.

## Description

Read the logical group index and count from `block_idx` and `block_num`. The AIV sub-block index and count come from `asc_get_sub_block_id()` and `asc_get_sub_block_num()`.

## Declaration

```cpp
namespace asc {
unsigned int sub_block_count() noexcept;
unsigned int sub_block_index() noexcept;
unsigned core_count() noexcept;
unsigned core_index() noexcept;
}  // namespace asc
```

## Usage constraints

These queries take no arguments. AIC has index 0 and count 1 within its group. Indices start at zero.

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

**Expected result.** Two logical groups cover 128 elements. For input −64 through 63, the first 65 outputs are zero and the rest are 1 through 63.

## Related APIs

- [Device interface list](../device_apis.md)

## Individual API reference

- [`core_count`](api/core_count.md)
- [`core_index`](api/core_index.md)
- [`sub_block_count`](../sub_block_count.md)
- [`sub_block_index`](../sub_block_index.md)
