# asc::std::basic_string::reserve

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

`asc::std::basic_string::reserve` requests storage capacity for at least the specified number of elements.

Standard semantics reference: [cppreference `string`](https://en.cppreference.com/w/cpp/header/string).

## Function Prototype

Member of: [`asc::std::basic_string`](basic_string.md).

```cpp
// Excerpt of the declaration inside class asc::std::basic_string; template parameters and other members are provided by the owning class.
void reserve(size_type requested);
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `requested` | Input | Minimum character capacity requested; requested + 1 must be representable by size_type and allocatable by the allocator. After a successful return, capacity() is not less than requested. |

## Return Value

No return value.

## Constraints

- Pure AI Core SIMT programming use must also follow the [toolchain verification boundaries](basic_string.md#toolchain-verification-boundaries-in-ai-core-simt-programming) of the owning type.

- The allocator must provide storage for at least requested + 1 characters, with the extra 1 position reserved for the terminating null character; terminate is called when the allocation returns a null pointer, and returning by exception is not guaranteed. terminate is also called when requested + 1 cannot be represented.

- Explicit-allocator construction of basic_string<char,Traits,A>.
- append/push_back/clear for plain/local character sources.
- size/capacity/data/c_str/iteration/indexing and destruction.
- Only the sufficient-capacity and non-throwing exception domains.

## Example

Each thread reads a four-byte ASCII tag, stopping at zero. String objects, allocator state and the 64-byte payload all reside in GM. Supply RowStorage-aligned workspace of at least count × sizeof(RowStorage) bytes. Reserve capacity for a future path component, write the current tag, and report its length. For “ab”, a full-width “xyzz”, and an all-zero field, the outputs are [2, 4, 0].

```cpp
#include <asc/std/string>
#include <asc/std/cstddef>
#include <asc/memory>

using Alloc = asc::arena_allocator<char>;
using Label = asc::std::basic_string<char, asc::std::char_traits<char>, Alloc>;
struct RowStorage {
    alignas(16) unsigned char bytes[64];
    asc::monotonic_arena arena;
    alignas(Label) unsigned char object[sizeof(Label)];
};

__global__ void labels_basic_string_reserve(const char* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    storage->arena = asc::monotonic_arena(storage->bytes, sizeof(storage->bytes));
    auto& tag = *::new (storage->object) Label{Alloc{storage->arena}};
    tag.reserve(32);
    for (unsigned k = 0; k < 4; ++k) {
        const char c = input[4 * row + k];
        if (c == 0) {
            break;
        }
        tag.push_back(c);
    }
    output[row] = static_cast<int>(tag.size());
    tag.~Label();
}
```

## Related APIs

- [`asc::std::basic_string`](basic_string.md)
- [API list for this header](asc_std_string.md)
