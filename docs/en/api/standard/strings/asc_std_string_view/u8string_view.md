# asc::std::u8string_view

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

`asc::std::u8string_view` provides the non-owning string view alias for the corresponding character type.

This interface is provided starting from C++20+ mode.

Standard semantics reference: [cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view).

## Declaration

```cpp
namespace asc::std {
using u8string_view = basic_string_view<char8_t>;
} // namespace asc::std
```

## Constraints

- This type does not own the character storage. The storage of the original character array or string must cover the entire period of use of the view, pointers, and iterators; after the original storage is destroyed or invalidated by reallocation, it must not be accessed further through the view.

- Supports construction, iteration, subscripting, `remove_prefix`, `remove_suffix`, `swap`, `data`, `size`, `starts_with`, `ends_with`, whole-view comparison and search.
- [`at`](basic_string_view_at.md), [`copy`](basic_string_view_copy.md), [`substr`](basic_string_view_substr.md) and the positional [`compare`](basic_string_view_compare.md) overloads require a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available.
- AI Core SIMD programming supports only plain character pointers in the local or generic address space.

- `asc::std::u8string_view` uses the C++20 type `char8_t`. The header can be included in C++17. Enable C++20 to use this alias.

## Example

### SIMT Locate a UTF-8 path field in bytes

Each row holds five char8_t code units and uses an explicit length without a terminator. Each thread returns the first ASCII slash position in code units, or 5 if absent. The UTF-8 encoding of 猫 uses three code units, so “猫/X” produces 3 and “abcde” produces 5. This example requires C++20.

```cpp
#include <asc/std/string_view>

__global__ void utf8_field_end(const char8_t* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::u8string_view path(input + 5 * i, 5);
    const auto end = path.find(u8'/');
    output[i] = static_cast<unsigned>(end == asc::std::u8string_view::npos ? path.size() : end);
}
```

## Related APIs

- [API list for this header](asc_std_string_view.md)
