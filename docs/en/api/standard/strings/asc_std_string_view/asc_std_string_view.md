# Header asc/std/string_view

Provides non-owning read-only views of existing character sequences

## Usage

```cpp
#include <asc/std/string_view>
```

Construct a view over a fixed-width field from its pointer and code-unit count, without adding a terminator. The SIMT examples parse tags, key-value fields or encoded text per thread. The SIMD examples copy a GM header into a local character array before selecting a payload or expanding a tile mask. The backing character storage must remain valid while the view is used.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::basic_string_view](basic_string_view.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::char_traits](char_traits.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::literals::string_view_literals](literals_string_view_literals.md) | Namespace | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::enable_borrowed_range](ranges_enable_borrowed_range.md) | Variable template specialization | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::enable_view](ranges_enable_view.md) | Variable template specialization | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::string_view](string_view.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::u16string_view](u16string_view.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::u32string_view](u32string_view.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::u8string_view](u8string_view.md) | Type alias | C++20+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wstring_view](wstring_view.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator==` (string_view)](operator_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator!=` (string_view)](operator_not_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator<` (string_view)](operator_less.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator<=` (string_view)](operator_less_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator>` (string_view)](operator_greater.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator>=` (string_view)](operator_greater_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
