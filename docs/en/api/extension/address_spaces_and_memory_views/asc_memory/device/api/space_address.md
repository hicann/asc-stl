# `asc::space_address`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Convert a pointer to an integer address in the selected space. Address increments are in bytes.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <memory_space Space, class T,
    asc::std::enable_if_t<Space == memory_space::global || Space == memory_space::unified_buffer, int> = 0>
__aicore__ asc::std::uintptr_t space_address(T* pointer) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `pointer` | Pointer or integer address to query or convert. |

## Return value

Convert a pointer to an integer address in the selected space. Address increments are in bytes.

## Constraints

Set Space to global or unified_buffer and use the same space for both directions of an address conversion.

## Example

Launch 32 threads per block. The source and destination arrays must be disjoint and the destination must include room for the offset.

```cpp
#include <asc/memory>
#include <simt_api/asc_simt.h>

__global__ void copy_at_offset(const unsigned* src, unsigned* dst, unsigned offset, unsigned count)
{
    using space = asc::memory_space;
    const unsigned i = blockIdx.x * 32 + threadIdx.x;
    if (i < count) {
        const auto base = asc::space_address<space::global>(dst);
        auto* output = asc::pointer_from_address<space::global, unsigned>(
            base + static_cast<asc::std::uintptr_t>(offset) * sizeof(unsigned));
        output[i] = src[i];
    }
}
```

[Full operator context](../address.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/simt_address_space.h)
- [Address spaces, alignment and temporary storage](../address.md)
