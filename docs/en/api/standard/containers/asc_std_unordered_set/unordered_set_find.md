# asc::std::unordered_set::find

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

`asc::std::unordered_set::find` returns the position of the element matching the key or target value.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `unordered_set`](https://en.cppreference.com/w/cpp/header/unordered_set).

## Function Prototype

Member of: [`asc::std::unordered_set`](unordered_set.md).

```cpp
// Excerpt of the declaration inside class asc::std::unordered_set; template parameters and other members are provided by the owning class.
iterator find(const Key& key) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `key` | Input | Provides a reference to the object used to "find the position of the element matching the key or target value"; the referenced object must remain valid for the duration of the call. |

## Return Value

| Return type | Description |
| --- | --- |
| `iterator` | Returns the position of the element matching the key or target value. |

## Constraints

- In Host and AI Core SIMT programming, unordered_set<Key,Hash,Equal,A> requires an explicit GM arena.
- empty/size/bucket_count/begin/end/insert/find/count/clear.
- The allocator rebinds for the bucket array and automatically rehashes at the default load-factor threshold.
- Collision chains, duplicate-key rejection, stable node addresses across rehash, old iterators remaining valid after move, and destruction.
- Only in domains with sufficient capacity and no exceptions thrown.
- Host and AI Core SIMT programming.
- This operation uses the container's selected `Hash` and `Equal` to locate the key; equivalent keys must produce the same hash, and the key-related state must remain valid. For the requirements on custom keys, ignored fields, and the object-bytes fallback, see the [unordered_set constraints](unordered_set.md).

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Exclude `INT_MIN` from the input labels to avoid signed overflow during negation. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes and buckets use the row’s 512-byte arena. Find label 2 and report its ID, or zero on a miss. Each four-label row is followed by the lookup key, which is 2 in this example. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [2, 0, 0].

```cpp
#include <asc/std/unordered_set>
#include <asc/std/cstddef>
#include <asc/memory>
#include <asc/std/functional>

using Alloc = asc::arena_allocator<unsigned char>;
using Table = asc::std::unordered_set<int, asc::std::hash<int>, asc::std::equal_to<int>, Alloc>;
struct RowStorage {
    alignas(16) unsigned char bytes[512];
    asc::monotonic_arena arena;
    alignas(Table) unsigned char table[sizeof(Table)];
};

__global__ void group_unordered_set_find(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    storage->arena = asc::monotonic_arena(storage->bytes, sizeof(storage->bytes));
    Alloc alloc{storage->arena};
    auto& bins = *::new (storage->table) Table{alloc};
    for (unsigned c = 0; c < 4; ++c) {
        const int label = input[5 * row + c];
        if (label != 0) {
            const int id = label < 0 ? -label : label;
            bins.insert(id);
        }
    }
    auto hit = bins.find(input[5 * row + 4]);
    output[row] = hit == bins.end() ? 0 : *hit;
    bins.~Table();
}
```

## Related APIs

- [`asc::std::unordered_set`](unordered_set.md)
- [API list for this header](asc_std_unordered_set.md)
