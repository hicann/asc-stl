# asc::std::unordered_map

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

`asc::std::unordered_map` organizes key-value pairs into hash buckets.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `unordered_map`](https://en.cppreference.com/w/cpp/header/unordered_map).

## Declaration

```cpp
namespace asc::std {
template<class Key, class T, class Hash, class Equal, class Allocator> class unordered_map;
} // namespace asc::std
```

## Constraints

- In Host and AI Core SIMT programming, unordered_map<Key,T,Hash,Equal,A> requires an explicit GM arena.
- empty/size/bucket_count/begin/end/insert/find/count/`operator[]`/clear.
- The container uses a rebound allocator for the bucket array and grows it when the default load-factor threshold is exceeded. If several keys share a bucket, a lookup may call `Equal` more than once.
- Collision chains, duplicate-key rejection, stable node addresses across rehash, old iterators remaining valid after move, and destruction.
- Only in domains with sufficient capacity and no exceptions thrown.
- Host and AI Core SIMT programming.
- `Hash` and `Equal` must be default-constructible, copyable, and able to handle the corresponding keys at the call location; this container requires these calls not to throw. `Equal` must constitute an equivalence relation on keys, and whenever `Equal(a, b)` holds, `Hash(a)` and `Hash(b)` must be the same.
- Hash only the key values that participate in the equality test; if a key contains padding, cached fields ignored by the equality test, or non-trivial state, an appropriate `Hash` must be explicitly provided. For the conditions of the generic object-bytes fallback, see the [hash description](../../utilities/asc_std_bitset/hash.md).
- While a key is in the container, the content the selected `Hash` or `Equal` depends on must not be modified; different keys with the same hash value are further distinguished by `Equal`.

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Exclude `INT_MIN` from the input labels to avoid signed overflow during negation. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes and buckets use the row’s 512-byte arena. Report the highest occurrence count among labels in the row. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [2, 0, 2].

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

__global__ void group_unordered_map(const int* input, int* output, unsigned char* workspace, unsigned count)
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
            ++bins[id];
        }
    }
    int largest = 0;
    for (auto it = bins.begin(); it != bins.end(); ++it) {
        if (it->second > largest) {
            largest = it->second;
        }
    }
    output[row] = largest;
}
```

## Related APIs

- [API list for this header](asc_std_unordered_map.md)
