# asc::std::ranges::enable_borrowed_range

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

`asc::std::ranges::enable_borrowed_range<basic_string_view<C,T>>` is provided by `<asc/std/string_view>`, originates from the C++20 borrowed-range registration, and ASC-STL provides it in both C++17 and C++20

Standard semantics reference: [cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view).

## Declaration

```cpp
namespace asc::std::ranges {
template<class CharT, class Traits>
inline constexpr bool enable_borrowed_range<asc::std::basic_string_view<CharT, Traits>> = true;
} // namespace asc::std::ranges
```

This is a variable template specialization with the value `true`, indicating that the type satisfies the corresponding view/borrowed-range registration.

## Constraints

- borrowed_range only indicates that the iterator does not depend on the view object itself and does not extend the lifetime of the external character storage; the underlying characters must still be valid during access.

- Originates from the C++20 borrowed-range registration; ASC-STL provides it in both C++17 and C++20.

## Example

### SIMT Return a delimiter position from a temporary tag view

The helper returns an iterator only for a registered borrowed range. Each thread passes a temporary view over a four-byte record and uses the returned pointer to compute the first slash offset. The backing input remains alive. A missing delimiter yields the one-past offset 4. "a/bc" and "node" produce [1, 4].

```cpp
#include <asc/std/string_view>

template <class Range>
CANN_ASC_STL_API auto delimiter(Range tag)
{
    static_assert(asc::std::ranges::enable_borrowed_range<Range>);
    auto it = tag.begin();
    while (it != tag.end() && *it != '/') {
        ++it;
    }
    return it;
}

__global__ void find_tag_delimiter(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = input + 4 * i;
    const char* slash = delimiter(asc::std::string_view(first, 4));
    output[i] = static_cast<unsigned>(slash - first);
}
```

## Related APIs

- [API list for this header](asc_std_string_view.md)
