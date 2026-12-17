# `asc::pointer_attributes`

## Product support

Host. Querying an allocation requires the ACL runtime.

## Description

Hold a host-side snapshot of location, device or NUMA identifier, page size and allocation range.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
struct pointer_attributes;
```

## Constraints

Check the status of query_pointer_attributes. Optional attributes may be absent. Check the allocation() result separately before reading its range.

## Example

The operator launcher receives an allocation base returned by aclrtMalloc and the requested output size in bytes. Build with asc_stl_lib_experimental_enable_acl=1. Check the target device and then check the allocation extent. This helper accepts only the allocation base so it can compare the full capacity safely.

```cpp
#include <asc/memory>

bool accepts_output(const void* base, unsigned device, asc::std::size_t bytes)
{
    asc::pointer_attributes attrs;
    if (!asc::query_pointer_attributes(base, attrs).success()) return false;
    const auto id = attrs.device_id();
    if (!id || *id != device) return false;
    const auto allocation = attrs.allocation();
    return allocation && allocation->base == base && bytes <= allocation->size_bytes;
}
```

[Full operator context](../pointer.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [Host pointer attributes](../pointer.md)

## Members

- [`pointer_attributes`](pointer_attributes_pointer_attributes.md)
- [`location`](pointer_attributes_location.md)
- [`device_id`](pointer_attributes_device_id.md)
- [`numa_node`](pointer_attributes_numa_node.md)
- [`page_size`](pointer_attributes_page_size.md)
- [`allocation`](pointer_attributes_allocation.md)
