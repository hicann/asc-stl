# `asc::vector_memory_barrier`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

Order vector memory accesses within a VF according to the requested dependency.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class Dependency>
__simd_callee__ void vector_memory_barrier(Dependency kind) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `kind` | Vector memory dependency, for example VST_VLD. |

## Return value

Returns void. The operation acts through its writable arguments or memory ordering.

## Constraints

Use inside the VF, for example with VST_VLD between a vector store and a dependent reload from UB.

## Example

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__simd_callee__ inline void order_tile_reload()
{
    asc::vector_memory_barrier(VST_VLD);
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/ordering.h)
- [Indexed and strided register loads and stores](../registers.md)
