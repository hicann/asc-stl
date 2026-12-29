# asc::std::basic_string_view::copy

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

Copies a range of code units into a caller-provided buffer. The `constexpr` declaration is a migration extension in C++17.

## Function Prototype

The following declarations are members of `basic_string_view`.

```cpp
constexpr size_type copy(Character* destination, size_type count, size_type position = 0) const;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | Writable buffer for the copied code units. |
| `count` | Input | Maximum number of code units to copy. |
| `position` | Input | Zero-based starting position. Defaults to 0. |

## Return Value

Returns the number of code units copied, `min(count, size() - position)`. No extra null terminator is written.

## Constraints

- These declarations require C++17 or later and a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. These overloads are unavailable in freestanding builds, AI Core SIMD, pure SIMT and mixed translation units.
- Throws `std::out_of_range` if `position > size()`. Starting at `size()` copies zero code units.
- The destination must hold all copied code units. The source and destination ranges must not overlap. The operation follows the semantics of `Traits::copy`.

## Example

Only two code units remain at position 3. Request three and verify that the last sentinel in the buffer is unchanged.

```cpp
#include <asc/std/string_view>

int main()
{
    const asc::std::string_view text("id=42");
    char digits[3] = {'?', '?', '!'};
    const auto copied = text.copy(digits, 3, 3);
    return copied == 2 && digits[0] == '4' && digits[1] == '2' && digits[2] == '!' ? 0 : 1;
}
```

## Related APIs

- [`basic_string_view`](basic_string_view.md)
- [`basic_string_view::substr`](basic_string_view_substr.md)
- [Header API list](asc_std_string_view.md)
