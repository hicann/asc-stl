# `asc::pointer_attributes::page_size`

## Product support

Host. Querying an allocation requires the ACL runtime.

## Description

Return the page size in bytes when supplied by the runtime.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
asc::std::optional<asc::std::size_t> page_size() const noexcept;
```

## Parameters

None.

## Return value

Return the page size in bytes when supplied by the runtime.

## Constraints

Check the status of query_pointer_attributes. Optional attributes may be absent. Check the allocation() result separately before reading its range.

## Example

```cpp
#include <asc/memory>

auto buffer_page_bytes(const void* input)
{
    asc::pointer_attributes attrs;
    if (!asc::query_pointer_attributes(input, attrs).success()) return decltype(attrs.page_size()){};
    return attrs.page_size();
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [Host pointer attributes](../pointer.md)
