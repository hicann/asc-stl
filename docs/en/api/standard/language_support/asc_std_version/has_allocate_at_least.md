# CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST` to find out whether you can request at least the specified number of elements from an allocator in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

For a single-core launch, `out` must hold at least 2 `int` values. The flag is 1. LocalAllocator borrows space for three int values and only provides allocate(size_t). For a request of two elements the adapter calls that member and returns the original pointer and a count of two. Expected output: `[1, 2]`.

```cpp
#include <asc/std/version>
#include <asc/std/memory>

namespace s = asc::std;

struct LocalAllocator {
    using value_type = int;
    int* storage;
    CANN_ASC_STL_API int* allocate(s::size_t) { return storage; }
};

extern "C" __global__ __vector__ void example_version_has_allocate_at_least(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST
    int buffer[3] = {};
    LocalAllocator alloc{buffer};
    const auto result = s::allocate_at_least(alloc, 2);
    out[0] = result.ptr == buffer;
    out[1] = static_cast<int>(result.count);
    #else
    out[0] = -1;
    #endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
