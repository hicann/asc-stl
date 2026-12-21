# asc::std::char_traits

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

`asc::std::char_traits` defines the operation policy for character comparison, copying, and length computation.

Standard semantics reference: [cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view).

## Declaration

```cpp
namespace asc::std {
template<class CharT> class char_traits;
} // namespace asc::std
```

## Constraints

- For a positive count both ranges must be valid. `move` accepts overlapping ranges and distinct arrays, including during constant evaluation. `copy` requires disjoint ranges. Both return the original destination pointer.
- Provides the character type and its integer representation type, plus static character operations such as assign, eq, lt, compare, length, find, move, and copy; it does not itself hold a string view or own character storage.
- AI Core SIMD programming supports only plain character pointers in the local or generic address space.
- `compare` compares up to `count` code units in order. The first unequal pair is ordered by `lt`. If all pairs are equal, the result is zero. For `char16_t` and `char32_t`, `0x00FF` precedes `0x0100`. For `wchar_t`, the order follows the values of that type.

## Example

### SIMT Remove the namespace prefix from fixed-width tags

Each input and output record holds six chars. One thread copies a row, finds its first colon, moves the suffix over the prefix and fills the remaining slots with spaces. move handles the overlap. Input "a:relu" produces "relu  ", while "linear" passes through unchanged.

```cpp
#include <asc/std/string_view>

__global__ void strip_namespace(const char* input, char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Traits = asc::std::char_traits<char>;
    char tag[6];
    Traits::copy(tag, input + 6 * i, 6);
    const char* colon = Traits::find(tag, 6, ':');
    if (colon != nullptr) {
        const auto length = (tag + 6) - (colon + 1);
        Traits::move(tag, colon + 1, length);
        Traits::assign(tag + length, 6 - length, ' ');
    }
    Traits::copy(output + 6 * i, tag, 6);
}
```

## Related APIs

- [API list for this header](asc_std_string_view.md)
