# Host pointer attributes

## Product support

Ascend 950PR and 950DT.

## Description

Query a pointer for its memory location, optional device or NUMA identifiers, page size and allocation range.

## Declaration

```cpp
namespace asc {
enum class pointer_location { unknown, host, device, unregistered, managed, host_numa };
struct allocation_range {
    const void* base = nullptr;
    asc::std::size_t size_bytes = 0;
};
struct pointer_attributes {
    pointer_attributes() noexcept = default;
    pointer_location location() const noexcept;
    asc::std::optional<asc::std::uint32_t> device_id() const noexcept;
    asc::std::optional<asc::std::uint32_t> numa_node() const noexcept;
    asc::std::optional<asc::std::size_t> page_size() const noexcept;
    result<allocation_range> allocation() const;
};
status query_pointer_attributes(const void* pointer, pointer_attributes& output);
}  // namespace asc
```

## Constraints

A null pointer yields invalid_argument. An unavailable ACL backend or an unrecognized location yields unsupported. A failing runtime call returns backend_error with its backend status. Check allocation() separately because the range query can fail independently.

## Check an operator output allocation on the host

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

## Related APIs

- [Device interface list](../device_apis.md)

## Individual API reference

- [`allocation_range`](api/allocation_range.md)
- [`pointer_attributes`](api/pointer_attributes.md)
- [`pointer_location`](api/pointer_location.md)
- [`query_pointer_attributes`](api/query_pointer_attributes.md)
