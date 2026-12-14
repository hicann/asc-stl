# asc::std::literals::string_view_literals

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

`asc::std::literals::string_view_literals` organizes the public namespace for the corresponding string view literal operators.

Standard semantics reference: [cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view).

## Declaration

```cpp
namespace asc::std {
inline namespace literals {
inline namespace string_view_literals {}
}
}
```

## Constraints

- Organizes the sv literal operators; the literal for each character type produces the corresponding basic_string_view, and no view member functions are provided. The view borrows the static storage of the string literal.
- AI Core SIMD programming supports only plain character pointers in the local or generic address space.

- Use `"A"sv`, `L"A"sv`, `u"A"sv` and `U"A"sv` for narrow, wide, UTF-16 and UTF-32 literals. In C++20, `u8"A"sv` returns `asc::std::u8string_view`. The suffix receives the code-unit count excluding the implicit trailing terminator.

## Example

### SIMT Match a four-character tag containing a zero byte

Input is grouped into four-byte tags. The target consists of A, a zero byte, B and !. The sv suffix constructs a view from the literal’s full length, including the embedded zero. Each thread returns a match flag. Records [65, 0, 66, 33] and [65, 0, 67, 33] produce [1, 0].

```cpp
#include <asc/std/string_view>

__global__ void match_binary_tag(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using asc::std::literals::string_view_literals::operator""sv;
    const auto target = "A\0B!"sv;
    const asc::std::string_view tag(input + 4 * i, 4);
    output[i] = tag == target;
}
```

## Related APIs

- [API list for this header](asc_std_string_view.md)
