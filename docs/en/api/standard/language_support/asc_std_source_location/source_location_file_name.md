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

The kernel writes 2 integer values to `out` in global memory. file_name() returns a const char* to the filename. The example compares its characters at compile time with BiSheng’s filename at this call site, so temporary paths and renamed sources work. Passing nullptr explicitly records a null pointer. Expected output: `[1, 1]`.

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

CANN_ASC_STL_API constexpr bool same_name(const char* a, const char* b)
{
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

extern "C" __global__ __vector__ void example_source_location_source_location_file_name(__gm__ int* out)
{
    constexpr auto captured = s::source_location::current();
    constexpr auto omitted = s::source_location::current(nullptr);
    constexpr bool matches = same_name(captured.file_name(), __builtin_FILE());
    out[0] = matches;
    out[1] = omitted.file_name() == nullptr;
}
```

## Related APIs

- [`asc::std::source_location`](source_location.md)
- [API list for this header](asc_std_source_location.md)
