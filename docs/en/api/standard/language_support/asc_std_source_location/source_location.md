# asc::std::source_location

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

`asc::std::source_location` holds the file, function, line, and column information of the call site.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Declaration

```cpp
namespace asc::std {
class source_location;
} // namespace asc::std
```

## Constraints

In a default-constructed location the names are empty strings and the line and column are zero. Use `current()` to record a call site. If the compiler cannot report the column, `column()` returns zero.

## Example

### SIMT · Record the type and location of a tile extent error

Valid extents range from 0 to 64. Each output record holds two unsigned integers. For `[8, -1, 65]`, expect `(0, 0)`, `(1, line of the negative branch)` and `(2, line of the oversized branch)`. The default location marks a valid record. Cover `count` records with a one-dimensional grid and use separate buffers.

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void audit_extents(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    struct Issue {
        unsigned code;
        asc::std::source_location where;
    };
    Issue issue{};
    if (values[i] < 0) {
        issue = {1, asc::std::source_location::current()};
    } else if (values[i] > 64) {
        issue = {2, asc::std::source_location::current()};
    }
    audit[2 * i] = issue.code;
    audit[2 * i + 1] = issue.where.line();
}
```

## Related APIs

- [API list for this header](asc_std_source_location.md)
