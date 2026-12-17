# `asc::temporary_storage_ref::space`

## Product support

C++17 / C++20.

## Description

Return the memory space of the storage.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
constexpr memory_space space() const noexcept;
```

## Parameters

None.

## Return value

Return the memory space of the storage.

## Constraints

To reconstruct a pointer, use the same space that produced its integer address. is_aligned returns false for zero alignment. Its integral overload requires the same integer type for both arguments.

## Example

```cpp
#include <asc/memory>

bool can_stage_tile(void* data, asc::std::size_t bytes)
{
    asc::temporary_storage_ref tile(data, bytes, asc::memory_space::local);
    return !tile.empty() && tile.data() == data && tile.size_bytes() >= 32 && tile.space() == asc::memory_space::local;
}
```

## Related APIs

- [Header declaration](../../../../../../../../include/asc/__memory/storage_ref.h)
- [Address spaces, alignment and temporary storage](../address.md)
