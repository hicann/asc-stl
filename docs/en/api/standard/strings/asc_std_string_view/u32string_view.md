# asc::std::u32string_view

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

`asc::std::u32string_view` provides the non-owning string view alias for the corresponding character type.

Standard semantics reference: [cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view).

## Declaration

```cpp
namespace asc::std {
using u32string_view = basic_string_view<char32_t>;
} // namespace asc::std
```

## Constraints

- This type does not own the character storage. The storage of the original character array or string must cover the entire period of use of the view, pointers, and iterators; after the original storage is destroyed or invalidated by reallocation, it must not be accessed further through the view.

- Supports construction, iteration, subscripting, `remove_prefix`, `remove_suffix`, `swap`, `data`, `size`, `starts_with`, `ends_with`, whole-view comparison and search.
- [`at`](basic_string_view_at.md), [`copy`](basic_string_view_copy.md), [`substr`](basic_string_view_substr.md) and the positional [`compare`](basic_string_view_compare.md) overloads require a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available.
- AI Core SIMD programming supports only plain character pointers in the local or generic address space.

## Example

### SIMT Find the suffix after the last UTF-32 separator

Each thread handles a four-unit record. U+1F4CD is the field separator and occupies one char32_t unit in UTF-32. Return the suffix length following the last separator. [65, 0x1F4CD, 66, 67] gives 2. A trailing separator gives 0 and a missing one gives 4.

```cpp
#include <asc/std/string_view>

__global__ void utf32_suffix(const char32_t* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::u32string_view row(input + 4 * i, 4);
    const auto pos = row.rfind(U'\U0001F4CD');
    const auto length = pos == asc::std::u32string_view::npos ? row.size() : row.size() - pos - 1;
    output[i] = static_cast<unsigned>(length);
}
```

## Related APIs

- [API list for this header](asc_std_string_view.md)
