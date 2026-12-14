# CANN_ASC_STL_HAS_SOURCE_LOCATION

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_SOURCE_LOCATION` to find out whether you can read the call site with `source_location::current()` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

The value is 1 in C++17 and C++20. A 950PR kernel can read the call-site line number. On the host, test `CANN_ASC_STL_LIB_source_location` separately for the complete revision, including file and function names.

## Example

### SIMT

A valid width reports diagnostic code zero. A negative width records its source line. The device subset reads line(); the separate full revision macro controls the availability of Host string information. Inputs [0, -1] produce [0, 14] with the snippet numbered as shown.

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_SOURCE_LOCATION
#include <asc/std/source_location>
#endif

__global__ void select_has_source_location(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
#if CANN_ASC_STL_HAS_SOURCE_LOCATION
    const auto here = asc::std::source_location::current();
    output[row] = input[row] < 0 ? static_cast<int>(here.line()) : 0;
#else
    output[row] = input[row] < 0 ? -1 : 0;
#endif
}
```

### HOST

Select a Host diagnostic detail level for an invalid width: level 2 has file and function names, while level 1 requires only a line number. Valid widths return zero. For width -1 this configuration returns 1 in C++17 and 2 in C++20.

```cpp
#include <asc/std/version>
#if CANN_ASC_STL_HAS_SOURCE_LOCATION
#include <asc/std/source_location>
#endif

long long prepare_host_location(int width)
{
    if (width >= 0) {
        return 0;
    }
#if defined(CANN_ASC_STL_LIB_source_location) && CANN_ASC_STL_LIB_source_location >= 201907L
    const auto site = asc::std::source_location::current();
    return site.file_name()[0] != 0 && site.function_name()[0] != 0 ? 2 : -1;
#elif CANN_ASC_STL_HAS_SOURCE_LOCATION
    return asc::std::source_location::current().line() != 0 ? 1 : -1;
#else
    return -1;
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
