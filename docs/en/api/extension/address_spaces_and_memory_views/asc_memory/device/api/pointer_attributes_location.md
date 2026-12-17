# `asc::pointer_attributes::location`

## Product support

Host. Querying an allocation requires the ACL runtime.

## Description

Return the memory location recorded by the last successful query.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
pointer_location location() const noexcept;
```

## Parameters

None.

## Return value

Return the memory location recorded by the last successful query.

## Constraints

A null pointer yields invalid_argument. An unavailable ACL backend or an unrecognized location yields unsupported. A failing runtime call returns backend_error with its backend status. Check allocation() separately because the range query can fail independently.

## Example

```cpp
#include <asc/memory>

bool is_device_buffer(const void* p)
{
    asc::pointer_attributes attrs;
    return asc::query_pointer_attributes(p, attrs).success() && attrs.location() == asc::pointer_location::device;
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [Host pointer attributes](../pointer.md)
