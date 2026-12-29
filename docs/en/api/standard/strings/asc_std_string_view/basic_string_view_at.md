# asc::std::basic_string_view::at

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

Checks the position and reads one code unit from the view.

## Function Prototype

The following declarations are members of `basic_string_view`.

```cpp
[[nodiscard]] constexpr const_reference at(size_type position) const;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `position` | Input | Zero-based code unit index. |

## Return Value

Returns a const reference to the selected code unit without copying it.

## Constraints

- These declarations require C++17 or later and a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. These overloads are unavailable in freestanding builds, AI Core SIMD, pure SIMT and mixed translation units.
- Throws `std::out_of_range` if `position >= size()`. Even if the underlying sequence is null-terminated, `at(size())` cannot access a terminator outside the view.
- The underlying character storage must remain valid while the reference is in use.

## Example

Pass an explicit length to keep the embedded null character. Read the final code unit and verify its address.

```cpp
#include <asc/std/string_view>
#include <stdexcept>

int main()
{
    const char tag[] = {'A', '\0', 'B'};
    const asc::std::string_view view(tag, 3);
    try {
        return view.at(view.size()) == 'B' ? 1 : 2;
    } catch (const std::out_of_range&) {
        return view.at(1) == '\0' && &view.at(2) == &tag[2] ? 0 : 3;
    }
}
```

## Related APIs

- [`basic_string_view`](basic_string_view.md)
- [`basic_string_view::substr`](basic_string_view_substr.md)
- [Header API list](asc_std_string_view.md)
