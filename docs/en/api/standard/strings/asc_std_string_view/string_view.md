# asc::std::string_view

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

Header: `<asc/std/string_view>`.

`asc::std::string_view` provides the non-owning string view alias for the corresponding character type.

Standard semantics reference: [cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view).

## Declaration

```cpp
namespace asc::std {
using string_view = basic_string_view<char>;
} // namespace asc::std
```

## Constraints

- This type does not own the character storage. The storage of the original character array or string must cover the entire period of use of the view, pointers, and iterators; after the original storage is destroyed or invalidated by reallocation, it must not be accessed further through the view.

- Supports construction, iteration, subscripting, `remove_prefix`, `remove_suffix`, `swap`, `data`, `size`, `starts_with`, `ends_with`, whole-view comparison and search.
- [`at`](basic_string_view_at.md), [`copy`](basic_string_view_copy.md), [`substr`](basic_string_view_substr.md) and the positional [`compare`](basic_string_view_compare.md) overloads require a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available.
- AI Core SIMD programming supports only plain character pointers in the local or generic address space.

## Example

### SIMT Locate the value field in key-value records

Records have a fixed width of eight bytes. Each thread constructs a string_view with its explicit length, locates the first equals sign and writes the value offset and length as two unsigned values. A missing separator denotes an empty field. The eight bytes "id=2=3  " produce [3, 5], and "no_sep  " produces [8, 0]. Trailing spaces are retained.

```cpp
#include <asc/std/string_view>

__global__ void parse_field_offsets(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::string_view record(input + 8 * i, 8);
    const auto separator = record.find('=');
    const auto offset = separator == asc::std::string_view::npos
                      ? record.size() : separator + 1;
    output[2 * i] = static_cast<unsigned>(offset);
    output[2 * i + 1] = static_cast<unsigned>(record.size() - offset);
}
```

## Related APIs

- [API list for this header](asc_std_string_view.md)
