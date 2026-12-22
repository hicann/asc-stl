# asc::std::map::insert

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

`asc::std::map::insert` inserts only if there is no equivalent key. It returns the element position and a flag indicating whether insertion took place.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `map`](https://en.cppreference.com/w/cpp/header/map).

## Function Prototype

Member of: [`asc::std::map`](map.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside class asc::std::map; template parameters and other members are provided by the owning class.
pair<iterator, bool> insert(const value_type& value);
```

### Prototype 2

```cpp
// Excerpt of the declaration inside class asc::std::map; template parameters and other members are provided by the owning class.
pair<iterator, bool> insert(value_type&& value);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The key-value pair to be inserted (using the container's own value_type, with first as the key and second as the value member); when the key does not exist, a new element is copy-constructed; when the key already exists, nothing is inserted. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input/Output | The key-value pair to be inserted; when the key does not exist, a new element is constructed by moving; when the key already exists, nothing is inserted and the source object is not consumed. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `pair<iterator, bool>` | Returns an iterator to the element with the key and a bool indicating whether a new element was inserted; when the key already exists, the bool is false. |
| Prototype 2 | `pair<iterator, bool>` | Returns an iterator to the element with the key and a bool indicating whether a new element was inserted; when the key already exists, the bool is false. |

## Constraints

- Insertion returns `{new_iterator, true}`. A duplicate returns `{existing_iterator, false}`. A null node allocation calls `asc::std::terminate()` regardless of the assertion settings.
- In Host and AI Core SIMT programming, map<Key,T,Compare,A> requires an explicit GM arena.
- Construction with allocator, and with Compare+allocator.
- empty/size/begin/end/insert/find/count/`operator[]`/clear.
- AVL balancing with a logarithmic insertion/lookup core.
- Duplicate keys are rejected; ordered iteration, move, and destruction.
- Only in domains with sufficient capacity and non-throwing key/value, comparison, and allocator operations.
- Host and AI Core SIMT programming.

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes use the row’s 512-byte arena. Insert positive IDs directly and normalized negative IDs by value. Update the existing frequency on duplicate keys and report the distinct count. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [2, 0, 2].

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

__global__ void group_map_insert(const int* input, int* output, unsigned char* workspace, unsigned count)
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

- [`asc::std::map`](map.md)
- [API list for this header](asc_std_map.md)
