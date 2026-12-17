# `asc::pointer_attributes::numa_node`

## Product support

Host. Querying an allocation requires the ACL runtime.

## Description

Return the optional NUMA node when the location is host_numa.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
asc::std::optional<asc::std::uint32_t> numa_node() const noexcept;
```

## Parameters

None.

## Return value

Return the optional NUMA node when the location is host_numa.

## Constraints

Check the status of query_pointer_attributes. Optional attributes may be absent. Check the allocation() result separately before reading its range.

## Example

```cpp
#include <asc/memory>

auto input_node(const void* input)
{
    asc::pointer_attributes attrs;
    if (!asc::query_pointer_attributes(input, attrs).success()) return decltype(attrs.numa_node()){};
    return attrs.numa_node();
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [Host pointer attributes](../pointer.md)
