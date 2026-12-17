# `asc::temporary_storage_ref::size_bytes`

## Product support

C++17 / C++20.

## Description

Report the storage size in bytes.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
constexpr asc::std::size_t size_bytes() const noexcept;
```

## Parameters

None.

## Return value

Report the storage size in bytes.

## Constraints

The view records the address, size and memory space of existing storage. The caller owns allocation, alignment and release.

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
- [Host pointer attributes](../pointer.md)
