# asc::std::basic_string::basic_string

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

Header: `<asc/std/string>`.

`asc::std::basic_string::basic_string` initializes a `basic_string` object with the construction forms listed on this page.

Standard semantics reference: [cppreference `string`](https://en.cppreference.com/w/cpp/header/string).

## Function Prototype

### Prototype 1

```cpp
explicit basic_string(const Allocator& allocator) noexcept;
```

### Prototype 2

```cpp
basic_string(const CharT* pointer, const Allocator& allocator);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `allocator` | Input | Allocator responsible for allocating and freeing the object's storage. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | Source character sequence to copy; it must be zero-terminated when no length argument is given, and must contain at least the specified number of readable characters when a length argument is given. The call copies the characters and does not take ownership of the source storage. |
| `allocator` | Input | Allocator responsible for allocating and freeing the object's storage. |

## Return Value

No return value.

## Constraints

- Pure AI Core SIMT programming use must also follow the [toolchain verification boundaries](basic_string.md#toolchain-verification-boundaries-in-ai-core-simt-programming) of the owning type.

- Explicit-allocator construction of basic_string<char,Traits,A>.
- append/push_back/clear for plain/local character sources.
- size/capacity/data/c_str/iteration/indexing and destruction.
- Only the sufficient-capacity and non-throwing exception domains.

## Example

Each thread reads a four-byte ASCII tag, stopping at zero. Supply at least 64 × count bytes of GM workspace, with an independent 64-byte arena per row. Append a local terminator after the four-byte field, construct a string with the explicit allocator and report its length. For “ab”, a full-width “xyzz”, and an all-zero field, the outputs are [2, 4, 0].

```cpp
#include <asc/std/string>
#include <asc/std/cstddef>
#include <asc/memory>

using Alloc = asc::arena_allocator<char>;
using Label = asc::std::basic_string<char, asc::std::char_traits<char>, Alloc>;

__global__ void labels_basic_string_basic_string(const char* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    asc::monotonic_arena arena(workspace + 64 * row, 64);
    Alloc alloc{arena};
    char field[5]{};
    for (unsigned k = 0; k < 4; ++k) {
        field[k] = input[4 * row + k];
    }
    Label tag(field, alloc);
    output[row] = static_cast<int>(tag.length());
}
```

## Related APIs

- [API list for this header](asc_std_string.md)
