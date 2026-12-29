# asc::std::span::at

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

Include `<asc/std/span>`.

Checks the index before accessing the underlying element. ASC-STL provides this migration extension for fixed and dynamic extents in C++17 and C++20.

## Function Prototype

The following declarations are members of `span`.

```cpp
[[nodiscard]] constexpr reference at(size_type index) const;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `index` | Input | Zero-based element index. |

## Return Value

Returns `T&`. The element type determines whether a write is permitted. A `const span<int>` allows writes to the original integers, while a `span<const int>` provides read-only access.

## Constraints

- These declarations require C++17 or later and a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. These overloads are unavailable in freestanding builds, AI Core SIMD, pure SIMT and mixed translation units.
- Throws `std::out_of_range` if `index >= size()`. An empty span has no valid index.
- Keep the underlying element alive and its address valid while using the reference.

## Example

Update a sample through a fixed-extent span. Check its value and address through a read-only dynamic span.

```cpp
#include <asc/std/span>
#include <stdexcept>

int main()
{
    int samples[] = {4, 7, 9};
    const asc::std::span<int, 3> edit(samples);
    const asc::std::span<const int> read(samples);
    edit.at(1) = 8;
    try {
        edit.at(edit.size()) = 0;
    } catch (const std::out_of_range&) {
        return &read.at(1) == &samples[1] && samples[1] == 8 ? 0 : 1;
    }
    return 2;
}
```

## Related APIs

- [`span`](span.md)
- [Span element access](span_access.md)
- [Header API list](asc_std_span.md)
