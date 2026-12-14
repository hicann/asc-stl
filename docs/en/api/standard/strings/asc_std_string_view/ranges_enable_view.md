# asc::std::ranges::enable_view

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

`asc::std::ranges::enable_view<basic_string_view<C,T>>` is provided by `<asc/std/string_view>`, originates from the C++20 view registration, and ASC-STL provides it in both C++17 and C++20

Standard semantics reference: [cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view).

## Declaration

```cpp
namespace asc::std::ranges {
template<class CharT, class Traits>
inline constexpr bool enable_view<asc::std::basic_string_view<CharT, Traits>> = true;
} // namespace asc::std::ranges
```

This is a variable template specialization with the value `true`, indicating that the type satisfies the corresponding view/borrowed-range registration.

## Constraints

- Originates from the C++20 view registration; ASC-STL provides it in both C++17 and C++20.

## Example

### SIMT Pass a view by value to remove a field prefix

Each input tag occupies six chars. The helper accepts a registered view by value. On finding a colon, it removes the prefix and returns the remaining view. The original view still points to the full tag. For "op:add" and "nospec" the (offset, length) values are (3, 3) and (0, 6).

```cpp
#include <asc/std/string_view>

template <class View>
CANN_ASC_STL_API View after_colon(View tag)
{
    static_assert(asc::std::ranges::enable_view<View>);
    const auto pos = tag.find(':');
    if (pos != View::npos) {
        tag.remove_prefix(pos + 1);
    }
    return tag;
}

__global__ void value_suffix(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::string_view record(input + 6 * i, 6);
    const auto field = after_colon(record);
    output[2 * i] = static_cast<unsigned>(field.data() - record.data());
    output[2 * i + 1] = static_cast<unsigned>(field.size());
}
```

## Related APIs

- [API list for this header](asc_std_string_view.md)
