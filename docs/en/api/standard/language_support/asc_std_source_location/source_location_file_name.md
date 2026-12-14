# asc::std::source_location::file_name

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/source_location>`.

`asc::std::source_location::file_name` returns the file name stored in the source location.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

Member of: [`asc::std::source_location`](source_location.md).

```cpp
[[nodiscard]] constexpr const char* file_name() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `const char *` | Returns the stored name pointer. Its validity depends on the underlying string storage. An explicitly supplied null pointer is returned as null. |

## Constraints

The default name points to an empty string. Check for null before reading characters if the caller supplied nullptr. Copying a location copies the pointer value, so a caller-supplied string must still be valid when read.

## Example

### SIMT · Attach a source-file identifier to bad rows

The diagnostic table reserves one 32-bit unsigned integer per record. A negative row ID receives the FNV-1a hash of the current source basename so the host can consult a file table for the same build. Other records receive 0. File-table lookup must account for possible hash collisions. Cover `count` records with a one-dimensional grid and use separate buffers.

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

CANN_ASC_STL_API constexpr unsigned basename_hash(const char* path)
{
    unsigned hash = 2166136261u;
    while (*path) {
        const char c = *path++;
        if (c == '/' || c == '\\') {
            hash = 2166136261u;
        } else {
            hash = (hash ^ static_cast<unsigned char>(c)) * 16777619u;
        }
    }
    return hash;
}

__global__ void tag_bad_rows(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto site = asc::std::source_location::current();
    constexpr unsigned file_id = basename_hash(site.file_name());
    audit[i] = values[i] < 0 ? file_id : 0;
}
```

## Related APIs

- [`asc::std::source_location`](source_location.md)
- [API list for this header](asc_std_source_location.md)
