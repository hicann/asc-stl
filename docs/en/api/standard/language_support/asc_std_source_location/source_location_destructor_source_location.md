# asc::std::source_location::~source_location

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

`asc::std::source_location::~source_location` destroys the `source_location` object and ends its lifetime.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

```cpp
#if __cplusplus >= 202002L
constexpr ~source_location() noexcept;
#else
~source_location() noexcept;
#endif
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

The destructor is implicitly generated and runs when an object leaves scope. It does not release the storage pointed to by either name.

## Example

### SIMT · Publish a line number after the local diagnostic object expires

A negative value marks a missing tile ID. The thread extracts the line inside the local scope and writes that integer after the location object is destroyed. Input `[3, -1]` produces `[0, L]`, where `L` is the line that creates `issue`. Cover `count` records with a one-dimensional grid and use separate buffers.

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void export_marker(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    unsigned marker = 0;
    if (values[i] < 0) {
        const auto issue = asc::std::source_location::current();
        marker = issue.line();
    }
    audit[i] = marker;
}
```

## Related APIs

- [API list for this header](asc_std_source_location.md)
