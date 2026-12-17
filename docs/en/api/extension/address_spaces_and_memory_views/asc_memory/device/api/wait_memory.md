# `asc::wait_memory`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

Wait for memory accesses in the selected space, either global or unified_buffer.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <memory_space Space,
    asc::std::enable_if_t<Space == memory_space::global || Space == memory_space::unified_buffer, int> = 0>
__aicore__ void wait_memory() noexcept;
```

## Parameters

None.

## Return value

Returns void. The operation acts through its writable arguments or memory ordering.

## Constraints

In AIV control code, `gather` performs `dst[i] = src[indices[i]]` and `scatter` performs `dst[indices[i]] = src[i]`. Use dynamic-extent UB spans and integer indices. An undersized gather destination or scatter source yields `insufficient_storage`. Out-of-range indices or duplicate scatter destinations yield `invalid_argument`. On these errors the destination retains its contents. Check the returned `status` with `success()`. Call `wait_memory<asc::memory_space::global>()` or `wait_memory<asc::memory_space::unified_buffer>()` to wait for accesses to the corresponding space.

## Example

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline void finish_ub_writes()
{
    asc::wait_memory<asc::memory_space::unified_buffer>();
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/ordering.h)
- [Tensor views and indexed UB access](../indexed.md)
