# asc::std::unordered_set::insert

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

Header: `<asc/std/unordered_set>`.

`asc::std::unordered_set::insert` inserts an element only if no equivalent key exists. For a duplicate key it returns an iterator to the existing element and `false`, leaving the element unchanged.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `unordered_set`](https://en.cppreference.com/w/cpp/header/unordered_set).

## Function Prototype

Member of: [`unordered_set`](unordered_set.md). The return type is summarized as auto in the signature: the actual result object has first of iterator type and second of bool type, and is not asc::std::pair.

### Prototype 1

```cpp
auto insert(const Key& key);
```

### Prototype 2

```cpp
auto insert(Key&& key);
```

## Parameters

### Parameters of Prototype 1

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `key` | Input | The key to be inserted; a new element is copy-constructed when the key does not exist, and nothing is inserted when it already exists. |

### Parameters of Prototype 2

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `key` | Input | The key to be inserted; a new element is move-constructed when the key does not exist and the source object may be moved; the source is not consumed when the key already exists. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `Result object with first/second` | Check `first != end()` before using `second` to distinguish insertion from a duplicate key. |
| Prototype 2 | `Result object with first/second` | Check `first != end()` before using `second` to distinguish insertion from a duplicate key. |

## Constraints

- Insertion returns `{new_iterator, true}`. A duplicate returns `{existing_iterator, false}`. A null bucket or node allocation returns `{end(), false}`.
- In Host and AI Core SIMT programming, unordered_set<Key,Hash,Equal,A> requires an explicit GM arena.
- empty/size/bucket_count/begin/end/insert/find/count/clear.
- The allocator rebinds for the bucket array and automatically rehashes at the default load-factor threshold.
- Collision chains, duplicate-key rejection, stable node addresses across rehash, old iterators remaining valid after move, and destruction.
- Key, hash, equality and allocator operations must be nonthrowing.
- Host and AI Core SIMT programming.
- This operation uses the container's selected `Hash` and `Equal` to locate the key; equivalent keys must produce the same hash, and the key-related state must remain valid. For the requirements on custom keys, ignored fields, and the object-bytes fallback, see the [unordered_set constraints](unordered_set.md).

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Exclude `INT_MIN` from the input labels to avoid signed overflow during negation. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes and buckets use the row’s 512-byte arena. Insert positive IDs directly and normalized negative IDs by value. Count duplicates from the insertion result. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [1, 0, 2].

```cpp
#include <asc/std/unordered_set>
#include <asc/std/cstddef>
#include <asc/memory>
#include <asc/std/functional>

struct RowStorage {
    alignas(16) unsigned char bytes[512];
    asc::monotonic_arena arena;
};
using Alloc = asc::arena_allocator<unsigned char>;
using Table = asc::std::unordered_set<int, asc::std::hash<int>, asc::std::equal_to<int>, Alloc>;

__global__ void group_unordered_set_insert(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    storage->arena = asc::monotonic_arena(storage->bytes, sizeof(storage->bytes));
    Alloc alloc{storage->arena};
    Table bins{alloc};
    int duplicates = 0;
    for (unsigned c = 0; c < 4; ++c) {
        const int label = input[4 * row + c];
        if (label != 0) {
            auto hit = label > 0 ? bins.insert(label) : bins.insert(-label);
            if (!hit.second) {
                ++duplicates;
            }
        }
    }
    output[row] = duplicates;
}
```

## Related APIs

- [`asc::std::unordered_set`](unordered_set.md)
- [API list for this header](asc_std_unordered_set.md)
