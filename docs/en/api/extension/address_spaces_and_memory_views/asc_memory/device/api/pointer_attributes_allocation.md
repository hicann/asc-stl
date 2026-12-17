# `asc::pointer_attributes::allocation`

## Product support

Host. Querying an allocation requires the ACL runtime.

## Description

Return the allocation range or the error reported by the range query.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
result<allocation_range> allocation() const;
```

## Parameters

None.

## Return value

Return the allocation range or the error reported by the range query.

## Constraints

A null pointer yields invalid_argument. An unavailable ACL backend or an unrecognized location yields unsupported. A failing runtime call returns backend_error with its backend status. Check allocation() separately because the range query can fail independently.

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
