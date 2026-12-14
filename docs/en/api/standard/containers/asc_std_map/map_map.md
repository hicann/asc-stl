# asc::std::map::map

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

`asc::std::map::map` initializes a `map` object according to the construction forms listed on this page.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `map`](https://en.cppreference.com/w/cpp/header/map).

## Function Prototype

### Prototype 1

```cpp
explicit map(const Allocator& allocator);
```

### Prototype 2

```cpp
map(const Compare& compare, const Allocator& allocator);
```

### Prototype 3

```cpp
map(map<Key, T, Compare, Allocator>&& other) noexcept;
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `allocator` | Input | The allocator responsible for allocating and freeing the object's storage. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `compare` | Input | The comparison object used to determine the order of elements. |
| `allocator` | Input | The allocator responsible for allocating and freeing the object's storage. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | The object to construct from; this object is initialized from the corresponding members or underlying state, and an rvalue form may move that state. |

## Return Value

No return value.

## Constraints

- In Host and AI Core SIMT programming, map<Key,T,Compare,A> requires an explicit GM arena.
- Construction with allocator, and with Compare+allocator.
- empty/size/begin/end/insert/find/count/`operator[]`/clear.
- AVL balancing with a logarithmic insertion/lookup core.
- Duplicate keys are rejected; ordered iteration, move, and destruction.
- Only in domains with sufficient capacity and non-throwing key/value, comparison, and allocator operations.
- Host and AI Core SIMT programming.

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes use the row’s 512-byte arena. Move the completed table into the dispatch stage and report its distinct count. The row storage outlives that stage. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [2, 0, 2].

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

__global__ void group_map_map(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    storage->arena = asc::monotonic_arena(storage->bytes, sizeof(storage->bytes));
    Alloc alloc{storage->arena};
    Table bins{asc::std::less<int>{}, alloc};
    for (unsigned c = 0; c < 4; ++c) {
        const int label = input[4 * row + c];
        if (label != 0) {
            const int id = label < 0 ? -label : label;
            ++bins[id];
        }
    }
    Table dispatch(static_cast<Table&&>(bins));
    output[row] = static_cast<int>(dispatch.size());
}
```

## Related APIs

- [API list for this header](asc_std_map.md)
