# asc::std::basic_string_view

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

`asc::std::basic_string_view` observes a contiguous character sequence in a non-owning way.

Standard semantics reference: [cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view).

## Declaration

```cpp
namespace asc::std {
template<class CharT, class Traits = char_traits<CharT>> class basic_string_view;
} // namespace asc::std
```

## Constraints

- This type does not own the character storage. The storage of the original character array or string must cover the entire period of use of the view, pointers, and iterators; after the original storage is destroyed or invalidated by reallocation, it must not be accessed further through the view.
- For string tensors with separate lengths, construct a view from a pointer and a count; no terminating `'\0'` is required, and an embedded null character remains part of the data. `find_first_not_of`/`find_last_not_of` with `remove_prefix`/`remove_suffix` can trim whitespace without copying. Handle an all-whitespace field, for which the search returns `npos`, before computing removal counts; never remove more than the current `size()`.

- The default hash is available only for views using `char_traits<CharT>`. With custom `Traits`, supply a hash function that maps equal views to the same hash value.
- Supports construction, iteration, subscripting, `remove_prefix`, `remove_suffix`, `swap`, `data`, `size`, `starts_with`, `ends_with`, whole-view comparison and search.
- [`at`](basic_string_view_at.md), [`copy`](basic_string_view_copy.md), [`substr`](basic_string_view_substr.md) and the positional [`compare`](basic_string_view_compare.md) overloads require a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available.
- AI Core SIMD programming supports only plain character pointers in the local or generic address space.

## Example

### SIMD Select a payload half from the row header

Each input row occupies 96 bytes. Its 32-byte header begins with a four-byte LEFT or RGHT tag and is followed by two 32-byte payloads. Each core reads four characters into a local array, constructs a plain-pointer view in control code and selects the right payload for RGHT or the left one otherwise. The separate 32-byte-aligned buffers occupy 96 × count input bytes and 32 × count output bytes. With payloads A/B and C/D tagged RGHT and LEFT, the output tiles contain B and C.

```cpp
#include <asc/std/string_view>
#include "c_api/asc_simd.h"

__global__ __vector__ void pack_tagged_half(__gm__ unsigned char* input, __gm__ unsigned char* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const auto base = 96 * row;
    char header[4];
    for (unsigned j = 0; j < 4; ++j) {
        header[j] = static_cast<char>(input[base + j]);
    }
    const asc::std::basic_string_view<char> tag(header, 4);
    const char right[] = {'R', 'G', 'H', 'T'};
    const unsigned offset = tag == asc::std::basic_string_view<char>(right, 4) ? 64 : 32;
    __ubuf__ unsigned char staging[32];
    asc_copy_gm2ub(staging, input + base + offset, sizeof(staging));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 32 * row, staging, sizeof(staging));
    asc_sync();
}
```

### SIMT Locate the unpadded part of a tag

Each tag occupies six chars with no extra terminator. One thread constructs a pointer-and-count view, trims ASCII spaces at both ends and returns the offset and length. Embedded zero bytes remain part of the data. Input bytes [32, 65, 0, 66, 32, 32] yield [1, 3]. An all-space row yields [6, 0].

```cpp
#include <asc/std/string_view>

__global__ void trimmed_token_bounds(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Tag = asc::std::basic_string_view<char>;
    const char* first = input + 6 * i;
    Tag tag(first, 6);
    const auto start = tag.find_first_not_of(' ');
    if (start == Tag::npos) {
        output[2 * i] = 6;
        output[2 * i + 1] = 0;
        return;
    }
    tag.remove_prefix(start);
    const auto end = tag.find_last_not_of(' ');
    tag.remove_suffix(tag.size() - 1 - end);
    output[2 * i] = static_cast<unsigned>(tag.data() - first);
    output[2 * i + 1] = static_cast<unsigned>(tag.size());
}
```

## Related APIs

- [API list for this header](asc_std_string_view.md)
