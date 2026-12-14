# asc::std::source_location::source_location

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

`asc::std::source_location::source_location` initializes a `source_location` object with the construction forms listed on this page.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

```cpp
constexpr source_location() noexcept = default;
constexpr source_location(const source_location&) noexcept;
constexpr source_location(source_location&&) noexcept;
```

## Parameters

Default construction takes no arguments. The implicit copy constructor takes a const lvalue reference to a location. The implicit move constructor takes an rvalue reference. Both copy the name pointers and unsigned coordinates into the new object.

## Return Value

No return value.

## Constraints

The default object holds two empty strings and zero for both coordinates. Use current() to supply names and coordinates. Constructing the location allocates no storage for the strings.

## Example

### SIMT · Construct a diagnostic record for publication

Each thread reads one tile ID. A negative ID copies the rule location and a valid ID default-constructs an empty location. Move the pending location into the diagnostic record and publish its line and column. Input `[3, -1]` yields `[(0, 0), (24, 6)]`. Allocate `count` input integers and `2 × count` output words. Cover all slots with a one-dimensional grid.

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>
#include <asc/std/utility>

__global__ void init_trace_slots(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Location = asc::std::source_location;
    struct TraceRecord {
        Location site;
    };
    constexpr auto rule = Location::current("tile.rules", "id", 24, 6);
    Location pending = values[i] < 0 ? Location{rule} : Location{};
    TraceRecord published{asc::std::move(pending)};
    audit[2 * i] = published.site.line();
    audit[2 * i + 1] = published.site.column();
}
```

## Related APIs

- [API list for this header](asc_std_source_location.md)
