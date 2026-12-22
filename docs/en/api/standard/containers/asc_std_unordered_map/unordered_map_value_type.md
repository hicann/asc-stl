# asc::std::unordered_map::value_type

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

Header: `<asc/std/unordered_map>`.

`asc::std::unordered_map::value_type` designates the value type of elements or results.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `unordered_map`](https://en.cppreference.com/w/cpp/header/unordered_map).

## Declaration

value_type is the key-value entry type exposed by the container. The following shows the public type query; entry_type is just an example alias.

```cpp
template<class Key, class T, class Hash, class Equal, class Allocator>
using entry_type =
    typename asc::std::unordered_map<Key, T, Hash, Equal, Allocator>::value_type;
```

## Constraints

- Entries have `const Key first` and `T second` members.
- Entries should be constructed with the container's value_type; it must not be assumed to be the same type as `asc::std::pair<const Key, T>`.

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Exclude `INT_MIN` from the input labels to avoid signed overflow during negation. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes and buckets use the row’s 512-byte arena. Sum labels weighted by their frequency independently of hash-table iteration order. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [9, 0, 10].

```cpp
#include <asc/std/unordered_map>
#include <asc/std/cstddef>
#include <asc/memory>
#include <asc/std/functional>

struct RowStorage {
    alignas(16) unsigned char bytes[512];
    asc::monotonic_arena arena;
};
using Alloc = asc::arena_allocator<unsigned char>;
using Table = asc::std::unordered_map<int, int, asc::std::hash<int>, asc::std::equal_to<int>, Alloc>;

__global__ void group_unordered_map_value_type(const int* input, int* output, unsigned char* workspace, unsigned count)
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
        result += it->first * it->second;
    }
    output[row] = result;
}
```

## Related APIs

- [`asc::std::unordered_map`](unordered_map.md)
- [API list for this header](asc_std_unordered_map.md)
