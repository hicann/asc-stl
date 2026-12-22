# asc::std::unordered_map::insert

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

`asc::std::unordered_map::insert` inserts an element only if no equivalent key exists. For a duplicate key it returns an iterator to the existing element and `false`, leaving the element unchanged.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `unordered_map`](https://en.cppreference.com/w/cpp/header/unordered_map).

## Function Prototype

Member of: [`asc::std::unordered_map`](unordered_map.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside class asc::std::unordered_map; template parameters and other members are provided by the owning class.
pair<iterator, bool> insert(const value_type& value);
```

### Prototype 2

```cpp
// Excerpt of the declaration inside class asc::std::unordered_map; template parameters and other members are provided by the owning class.
pair<iterator, bool> insert(value_type&& value);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The key-value pair to be inserted (using the container's own value_type, with first as the key and second as the value member); the target bucket is located by the key's hash value, a new element is copy-constructed when the key does not exist, and nothing is inserted when the key already exists. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input/Output | The key-value pair to be inserted; the target bucket is located by the key's hash value, a new element is constructed by moving when the key does not exist, and when the key already exists nothing is inserted and the source object is not consumed. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `pair<iterator, bool>` | Check `first != end()` before using `second` to distinguish insertion from a duplicate key. |
| Prototype 2 | `pair<iterator, bool>` | Check `first != end()` before using `second` to distinguish insertion from a duplicate key. |

## Constraints

- Insertion returns `{new_iterator, true}`. A duplicate returns `{existing_iterator, false}`. A null bucket or node allocation returns `{end(), false}`.
- In Host and AI Core SIMT programming, unordered_map<Key,T,Hash,Equal,A> requires an explicit GM arena.
- empty/size/bucket_count/begin/end/insert/find/count/`operator[]`/clear.
- The allocator rebinds for the bucket array and automatically rehashes at the default load-factor threshold.
- Collision chains, duplicate-key rejection, stable node addresses across rehash, old iterators remaining valid after move, and destruction.
- Key, hash, equality and allocator operations must be nonthrowing.
- Host and AI Core SIMT programming.
- This operation uses the container's selected `Hash` and `Equal` to locate the key; equivalent keys must produce the same hash, and the key-related state must remain valid. For the requirements on custom keys, ignored fields, and the object-bytes fallback, see the [unordered_map constraints](unordered_map.md).

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Exclude `INT_MIN` from the input labels to avoid signed overflow during negation. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes and buckets use the row’s 512-byte arena. Insert positive IDs directly and normalized negative IDs by value. Update the existing frequency on duplicate keys and report the distinct count. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [2, 0, 2].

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

__global__ void group_unordered_map_insert(const int* input, int* output, unsigned char* workspace, unsigned count)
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
            Table::value_type original(label, 1);
            auto hit = label > 0 ? bins.insert(original) : bins.insert(Table::value_type(id, 1));
            if (!hit.second) {
                ++hit.first->second;
            }
        }
    }
    output[row] = static_cast<int>(bins.size());
}
```

## Related APIs

- [`asc::std::unordered_map`](unordered_map.md)
- [API list for this header](asc_std_unordered_map.md)
