# `asc::allocation_range::base`

## Product support

Host. Querying an allocation requires the ACL runtime.

## Description

Point to the start of this allocation.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
const void* base = nullptr;
```

## Constraints

Check the status of query_pointer_attributes. Optional attributes may be absent. Check the allocation() result separately before reading its range.

## Example

```cpp
#include <asc/memory>

bool fits_output(const void* ptr, asc::std::size_t bytes)
{
    asc::pointer_attributes attrs;
    if (!asc::query_pointer_attributes(ptr, attrs).success()) return false;
    const auto range = attrs.allocation();
    if (!range) return false;
    const asc::allocation_range& buffer = *range;
    return ptr == buffer.base && bytes <= buffer.size_bytes;
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [Host pointer attributes](../pointer.md)
