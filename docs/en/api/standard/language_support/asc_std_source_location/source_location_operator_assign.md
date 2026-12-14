# asc::std::source_location::operator=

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

Assignment replaces the destination’s file and function name pointers, line, and column with those from another location.

## Function Prototype

```cpp
constexpr source_location& operator=(const source_location&) noexcept;
constexpr source_location& operator=(source_location&&) noexcept;
```

## Parameters

The implicit copy assignment operator takes a const lvalue reference. The implicit move assignment operator takes an rvalue reference.

## Return Value

Both operators return a `source_location&` referring to the destination.

## Constraints

The destination must be mutable. Assignment copies the pointer values. Caller-supplied strings must still be valid when they are read.

## Example

### SIMT · Retain the highest-priority shape error location

Bit 0 marks an invalid rank and bit 1 an invalid axis. Copy-assign the named rank rule or move-assign a temporary axis location to preserve the higher-priority error. Flags `[0, 2, 3]` yield rule lines `[0, 31, 12]`. Cover `count` records with a one-dimensional grid and use separate buffers.

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void select_issue_site(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto bad_rank = asc::std::source_location::current("shape.rules", "rank", 12, 4);
    asc::std::source_location selected{};
    if (values[i] & 1) {
        selected = bad_rank;
    } else if (values[i] & 2) {
        selected = asc::std::source_location::current("shape.rules", "axis", 31, 6);
    }
    audit[i] = selected.line();
}
```

## Related APIs

- [API list for this header](asc_std_source_location.md)
