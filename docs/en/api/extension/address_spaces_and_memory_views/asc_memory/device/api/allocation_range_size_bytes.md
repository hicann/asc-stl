# `asc::allocation_range::size_bytes`

## Product support

Host. Querying an allocation requires the ACL runtime.

## Description

Report the storage size in bytes.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
asc::std::size_t size_bytes = 0;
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
- [Address spaces, alignment and temporary storage](../address.md)
- [Host pointer attributes](../pointer.md)
