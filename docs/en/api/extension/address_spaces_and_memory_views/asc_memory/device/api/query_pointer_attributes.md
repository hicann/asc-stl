# `asc::query_pointer_attributes`

## Product support

Host. Querying an allocation requires the ACL runtime.

## Description

Query pointer location and available allocation attributes on the host, updating output on success.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
status query_pointer_attributes(const void* pointer, pointer_attributes& output);
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `pointer` | Pointer or integer address to query or convert. |
| `output` | Output object receiving the result. |

## Return value

Check success() on the returned status before consuming the destination.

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
