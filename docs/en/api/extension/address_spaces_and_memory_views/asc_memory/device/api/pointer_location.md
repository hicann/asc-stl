# `asc::pointer_location`

## Product support

Host. Querying an allocation requires the ACL runtime.

## Description

Classify the memory location reported by the runtime.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
enum class pointer_location { unknown, host, device, unregistered, managed, host_numa };
```

## Constraints

Check the status of query_pointer_attributes. Optional attributes may be absent. Check the allocation() result separately before reading its range.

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
