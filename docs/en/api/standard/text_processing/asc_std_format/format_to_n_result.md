# asc::std::format_to_n_result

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

Header: `<asc/std/format>`.

`asc::std::format_to_n_result` holds the output position and the full result size of bounded formatting.

This result type is provided starting from C++17; creating a result object performs no formatting or format string validation.

Standard semantics reference: [cppreference `format`](https://en.cppreference.com/w/cpp/header/format).

## Declaration

```cpp
namespace asc::std {
template<class Out>
struct format_to_n_result {
    Out out;
    ptrdiff_t size;
};
} // namespace asc::std
```

## Constraints

- `Out` is the output position type; `out` records the end position of the write, and `size` records the untruncated result length.
- The aggregate itself does not own the output buffer. A pointer-form `out` is usable only while the corresponding buffer is still valid.
- Typed formatting calls such as `format_to_n` still require C++20 and compiler support for `consteval`, preserving immediate format string validation. The result type being available in C++17 does not mean these calls are also available.

## Example

### SIMT programming · mark truncation in a three-character field

Each input is a length from zero to four. The destination field fits three characters. The C++20 branch calls `format_to_n`. The C++17 branch copies the bounded prefix and constructs the same result type. The consumer compares the written and full lengths to flag truncation.

```cpp
#include <asc/std/format>
#include <asc/std/cstddef>

__global__ void flag_short_slots(const unsigned char* lengths, char* slots, unsigned char* truncated,
                                 unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned length = lengths[i];
    char text[5] = "ABCD";
    text[length] = '\0';
    char* first = slots + 4 * i;
#if __cplusplus >= 202002L
    asc::std::format_to_n_result<char*> result = asc::std::format_to_n(first, 3, "{}", text);
#else
    const unsigned written = length < 3 ? length : 3;
    for (unsigned j = 0; j < written; ++j) {
        first[j] = text[j];
    }
    asc::std::format_to_n_result<char*> result{first + written, static_cast<asc::std::ptrdiff_t>(length)};
#endif
    *result.out = '\0';
    truncated[i] = result.out - first < result.size;
}
```

Use a one-dimensional grid covering `count` records. Allocate `4 × count` characters for `slots` and `count` flags. Input `[0, 3, 4]` gives slots `""`, `"ABC"`, `"ABC"` and flags `[0, 0, 1]`.

## Related APIs

- [API list for this header](asc_std_format.md)
