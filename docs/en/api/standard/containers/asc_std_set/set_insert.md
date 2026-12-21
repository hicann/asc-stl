# asc::std::set::insert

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

Header: `<asc/std/set>`.

`asc::std::set::insert` inserts an element at the specified position and updates iterators according to the container's rules.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `set`](https://en.cppreference.com/w/cpp/header/set).

## Function Prototype

Member of: [`asc::std::set`](set.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside class asc::std::set; template parameters and other members are provided by the owning class.
pair<iterator, bool> insert(Key&& key);
```

### Prototype 2

```cpp
// Excerpt of the declaration inside class asc::std::set; template parameters and other members are provided by the owning class.
pair<iterator, bool> insert(const Key& key);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `key` | Input/Output | Provides a reference to the object used by "inserting an element at the specified position and updating iterators according to the container's rules"; the referenced object must be valid for the duration of the call. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `key` | Input | Provides a reference to the object used by "inserting an element at the specified position and updating iterators according to the container's rules"; the referenced object must be valid for the duration of the call. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `pair<iterator, bool>` | Returns the insertion position and whether a new element was added; the exact result form is determined by the selected prototype. |
| Prototype 2 | `pair<iterator, bool>` | Returns the insertion position and whether a new element was added; the exact result form is determined by the selected prototype. |

## Constraints

- Insertion returns `{new_iterator, true}`. A duplicate returns `{existing_iterator, false}`. A null node allocation calls `asc::std::terminate()` regardless of the assertion settings.
- In Host and AI Core SIMT programming, set<Key,Compare,A> uses an explicit GM arena.
- Construction from an allocator and from Compare+allocator.
- empty/size/begin/end/insert/find/count/clear.
- AVL balancing with a logarithmic-time insertion/lookup core.
- Duplicate-key rejection, ordered iteration, move, and destruction.
- Only the domain where capacity is sufficient and keys/comparators/allocators do not throw.
- Host and AI Core SIMT programming.

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes use the row’s 512-byte arena. Insert positive IDs directly and normalized negative IDs by value. Count duplicates from the insertion result. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [1, 0, 2].

```cpp
#include <asc/std/set>
#include <asc/std/cstddef>
#include <asc/memory>
#include <asc/std/functional>

struct RowStorage {
    alignas(16) unsigned char bytes[512];
    asc::monotonic_arena arena;
};
using Alloc = asc::arena_allocator<unsigned char>;
using Table = asc::std::set<int, asc::std::less<int>, Alloc>;

__global__ void group_set_insert(const int* input, int* output, unsigned char* workspace, unsigned count)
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

- [`asc::std::set`](set.md)
- [API list for this header](asc_std_set.md)
