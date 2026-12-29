# asc::std::basic_string_view::substr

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

Include `<asc/std/string_view>`.

Returns a subview that shares the original character storage.

## Function Prototype

The following declarations are members of `basic_string_view`.

```cpp
[[nodiscard]] constexpr basic_string_view substr(size_type position = 0, size_type count = npos) const;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `position` | Input | Zero-based starting position. Defaults to 0. |
| `count` | Input | Requested number of code units. The default `npos` selects the remainder of the view. |

## Return Value

Returns a subview of length `min(count, size() - position)`. The result is empty if `position == size()`.

## Constraints

- These declarations require C++17 or later and a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. These overloads are unavailable in freestanding builds, AI Core SIMD, pure SIMT and mixed translation units.
- Throws `std::out_of_range` if `position > size()`.
- A subview does not extend the lifetime of the underlying character storage. Keep that storage valid while using the subview.

## Example

Extract the value after the equals sign, verify its starting address, and take an empty subview at the end.

```cpp
#include <asc/std/string_view>

int main()
{
    const asc::std::string_view text("rows=64");
    const auto value = text.substr(5);
    return value == "64" && value.data() == text.data() + 5 && text.substr(text.size()).empty() ? 0 : 1;
}
```

## Related APIs

- [`basic_string_view`](basic_string_view.md)
- [`basic_string_view::copy`](basic_string_view_copy.md)
- [`basic_string_view::compare`](basic_string_view_compare.md)
- [Header API list](asc_std_string_view.md)
