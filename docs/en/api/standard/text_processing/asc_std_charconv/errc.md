# asc::std::errc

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

Header: `<asc/std/charconv>`, `<asc/std/system_error>`.

`asc::std::errc` lists the error values supported by the integer conversions and the lightweight error interfaces in this release.

Standard semantics reference: [cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv).

## Declaration

```cpp
namespace asc::std {
enum class errc;
} // namespace asc::std
```

This prototype corresponds to the headers: `<asc/std/charconv>`, `<asc/std/system_error>`.

## Constraints

- Supports all standard signed/unsigned integer types and bases 2 through 36.
- In AI Core SIMD programming, the buffer must be a plain char pointer in the local or generic address space.
- Provides the invalid_argument, result_out_of_range, and value_too_large error values, the corresponding traits, and enumeration comparison operations.

## Example

### SIMT programming: Classify parsing errors in intensity fields

Each thread parses a three-character ASCII field as an unsigned-byte pixel intensity. Output status 0 means the whole field was consumed, 1 means no digits, 2 means an out-of-range value and 3 means trailing text. Input `["042", "x03", "999", "42x"]` gives `[0, 1, 2, 3]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void classify_byte_fields(const char* fields, unsigned char* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = fields + 3 * i;
    const char* last = first + 3;
    unsigned char intensity = 0;
    const auto result = asc::std::from_chars(first, last, intensity);
    if (result.ec == asc::std::errc::invalid_argument) {
        status[i] = 1;
    } else if (result.ec == asc::std::errc::result_out_of_range) {
        status[i] = 2;
    } else {
        status[i] = result.ptr == last ? 0 : 3;
    }
}
```

## Related APIs

- [API list for this header](asc_std_charconv.md)
