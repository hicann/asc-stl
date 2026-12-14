# asc::std::map::value_type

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

Header: `<asc/std/map>`.

`asc::std::map::value_type` designates the value type of elements or results.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `map`](https://en.cppreference.com/w/cpp/header/map).

## Declaration

value_type is the key-value entry type exposed by the container. The following shows the public type query; entry_type is just an example alias.

```cpp
template<class Key, class T, class Compare, class Allocator>
using entry_type =
    typename asc::std::map<Key, T, Compare, Allocator>::value_type;
```

## Constraints

- Entries have `const Key first` and `T second` members.
- Entries should be constructed with the container's value_type; it must not be assumed to be the same type as `asc::std::pair<const Key, T>`.

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes use the row’s 512-byte arena. Traverse keys in ascending order and encode the single-digit labels as decimal digits. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [25, 0, 14].

```cpp
#include <asc/std/map>
#include <asc/std/cstddef>
#include <asc/memory>
#include <asc/std/functional>

struct RowStorage {
    alignas(16) unsigned char bytes[512];
    asc::monotonic_arena arena;
};
using Alloc = asc::arena_allocator<unsigned char>;
using Table = asc::std::map<int, int, asc::std::less<int>, Alloc>;

__global__ void group_map_value_type(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    storage->arena = asc::monotonic_arena(storage->bytes, sizeof(storage->bytes));
    Alloc alloc{storage->arena};
    Table bins{alloc};
    for (unsigned c = 0; c < 4; ++c) {
        const int label = input[4 * row + c];
        if (label != 0) {
            const int id = label < 0 ? -label : label;
            Table::value_type entry(id, 1);
            auto result = bins.insert(entry);
            if (!result.second) {
                ++result.first->second;
            }
        }
    }
    int result = 0;
    for (auto it = bins.begin(); it != bins.end(); ++it) {
        result = 10 * result + it->first;
    }
    output[row] = result;
}
```

## Related APIs

- [`asc::std::map`](map.md)
- [API list for this header](asc_std_map.md)
