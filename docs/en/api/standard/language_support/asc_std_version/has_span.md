# CANN_ASC_STL_HAS_SPAN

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_SPAN` to find out whether you can access a contiguous sequence of elements through `span` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

For a single-core launch, `out` must hold at least 2 `int` values. The flag is 1 for contiguous views. A span<int> over a three-element array has size three. Index one refers to the second int in the original array, whose value is 6. Expected output: `[3, 6]`.

```cpp
#include <asc/std/version>
#include <asc/std/span>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_span(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_SPAN
    int cells[]{3, 6, 9};
    s::span<int> view(cells);
    out[0] = static_cast<int>(view.size());
    out[1] = view[1];
    #else
    out[0] = -1;
    #endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
