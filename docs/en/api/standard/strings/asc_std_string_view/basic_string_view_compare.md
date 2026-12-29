# asc::std::basic_string_view::compare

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

Compares two sequences in lexicographical order. It uses `Traits::compare` on the shared length. If those code units match, the shorter sequence comes first.

## Function Prototype

The following declarations are members of `basic_string_view`.

Compare two entire views. This overload is available on Host, AI Core SIMD and AI Core SIMT.

```cpp
constexpr int compare(basic_string_view other) const noexcept;
```

Compare part of this view with all of `other`. The following four overloads require a host-only translation unit with exceptions enabled.

```cpp
[[nodiscard]] constexpr int compare(size_type position, size_type count, basic_string_view other) const;
```

Specify a range in each view.

```cpp
[[nodiscard]] constexpr int compare(size_type position, size_type count, basic_string_view other,
                                    size_type other_position, size_type other_count) const;
```

Compare with a null-terminated string.

```cpp
[[nodiscard]] constexpr int compare(size_type position, size_type count, const Character* text) const;
```

Compare with an explicit number of code units.

```cpp
[[nodiscard]] constexpr int compare(size_type position, size_type count, const Character* text,
                                    size_type other_count) const;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `position` | Input | Zero-based starting position in this view. |
| `count` | Input | Maximum number of code units to select from this view. |
| `other` | Input | The other view to compare. |
| `other_position` | Input | Zero-based starting position in `other`. |
| `text` | Input | Pointer to a readable sequence. If `other_count` is omitted, the sequence must be null-terminated. |
| `other_count` | Input | Maximum number of code units to select from `other`, or the exact number to read from `text`, including embedded nulls. |

## Return Value

Returns a negative value if the left sequence precedes the right, zero if they match, and a positive value otherwise. Use only the sign to determine the order.

## Constraints

- The positional overloads require C++17 or later and a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. These overloads are unavailable in freestanding builds, AI Core SIMD, pure SIMT and mixed translation units.
- Throws `std::out_of_range` if `position > size()` or `other_position > other.size()`. A position equal to the corresponding view length selects an empty range.
- View ranges stop at the end of each view, as for [`substr`](basic_string_view_substr.md). For a pointer and length, the caller must ensure the entire range is readable.

## Example

Compare the tag field `AB` with a view, a field of another tag, a string and a buffer without a terminator. All four comparisons return zero.

```cpp
#include <asc/std/string_view>

int main()
{
    const asc::std::string_view tag("id=AB");
    const asc::std::string_view field("AB");
    const asc::std::string_view other("AB-01");
    const char raw[2] = {'A', 'B'};
    const bool match = tag.compare(3, 2, field) == 0 && tag.compare(3, 2, other, 0, 2) == 0 &&
        tag.compare(3, 2, "AB") == 0 && tag.compare(3, 2, raw, 2) == 0;
    return match && tag.compare(field) > 0 ? 0 : 1;
}
```

## Related APIs

- [`basic_string_view`](basic_string_view.md)
- [`basic_string_view::substr`](basic_string_view_substr.md)
- [`char_traits`](char_traits.md)
- [Header API list](asc_std_string_view.md)
