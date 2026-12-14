# asc::std::basic_format_string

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

`asc::std::basic_format_string` holds a format string whose syntax can be checked at compile time.

This interface is provided starting from C++20+ mode.

Standard semantics reference: [cppreference `format`](https://en.cppreference.com/w/cpp/header/format).

## Declaration

```cpp
namespace asc::std {
template<class CharT, class ...Args> class basic_format_string;
} // namespace asc::std
```

## Constraints

- The compile-time char-array constructor and the format_string alias of basic_format_string<char,Args...>.
- format_to_n_result<char*> and its out/size members.
- Inside the format string, only the validated {} placeholders, escaped braces, and the standard integer d/x/X/o/b syntax for types other than bool/char are accepted.
- Host, AI Core SIMD programming, and AI Core SIMT programming.

## Example

### SIMT programming · label tile diagnostic records

Each thread writes one eight-byte diagnostic slot. Declare a checked format string accepting one unsigned integer. The label begins with T followed by the decimal tile ID. Each input ID is one byte and has at most three decimal digits. Cover all `count` IDs with a one-dimensional grid.

```cpp
#include <asc/std/format>
#include <asc/std/cstddef>

__global__ void label_tile_ids(const unsigned char* input, char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::basic_format_string<char, unsigned> pattern("T{}");
    char* first = output + 8 * i;
    char* end = asc::std::format_to(first, pattern, static_cast<unsigned>(input[i]));
    *end = '\0';
}
```

IDs `[7, 255]` yield `T7` and `T255` in separate slots. The kernel appends the terminator and leaves later bytes untouched.

## Related APIs

- [API list for this header](asc_std_format.md)
