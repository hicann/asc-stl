# Header asc/std/string_view

Provides non-owning read-only views of existing character sequences

## Usage

```cpp
#include <asc/std/string_view>
```

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::basic_string_view](basic_string_view.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::basic_string_view::at](basic_string_view_at.md) | Member function | C++17+ | Host (exceptions enabled) | Ascend 950 |
| [asc::std::basic_string_view::copy](basic_string_view_copy.md) | Member function | C++17+ | Host (exceptions enabled) | Ascend 950 |
| [asc::std::basic_string_view::substr](basic_string_view_substr.md) | Member function | C++17+ | Host (exceptions enabled) | Ascend 950 |
| [asc::std::basic_string_view::compare](basic_string_view_compare.md) | Member function | C++17+ | Host (exceptions required for positional overloads), AI Core SIMD and SIMT (entire views only) | Ascend 950 |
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
