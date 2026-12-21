# asc::std::map::`operator[]`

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

`asc::std::map::operator[]` looks up the mapped value by key: if the key already exists, it returns a reference to the corresponding mapped value; if the key does not exist, it inserts into the container an element consisting of that key and a default-constructed mapped value, and returns a reference to the newly inserted element's mapped value.

A missing key inserts a default-constructed mapped value. If a null allocation prevents insertion, the function calls `asc::std::terminate()` regardless of the assertion settings.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `map`](https://en.cppreference.com/w/cpp/header/map).

## Function Prototype

Member of: [`asc::std::map`](map.md).

```cpp
// Excerpt of the declaration inside class asc::std::map; template parameters and other members are provided by the owning class.
T& operator[](const Key& key);
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `key` | Input | Provides a reference to the object used to "look up the mapped value by key and insert an element when the key does not exist"; the referenced object must remain valid for the duration of the call. |

## Return Value

| Return type | Description |
| --- | --- |
| `T &` | Returns a reference to the corresponding mapped value if the key already exists; returns a reference to the newly inserted element's mapped value if the key does not exist. |

## Constraints

- In Host and AI Core SIMT programming, map<Key,T,Compare,A> requires an explicit GM arena.
- Construction with allocator, and with Compare+allocator.
- empty/size/begin/end/insert/find/count/`operator[]`/clear.
- AVL balancing with a logarithmic insertion/lookup core.
- Duplicate keys are rejected; ordered iteration, move, and destruction.
- Only in domains with sufficient capacity and non-throwing key/value, comparison, and allocator operations.
- Host and AI Core SIMT programming.

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes use the row’s 512-byte arena. Accumulate frequencies by subscript and retrieve label 2. A missing key is inserted with a zero count. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [2, 0, 0].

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

__global__ void group_map_operator_subscript(const int* input, int* output, unsigned char* workspace, unsigned count)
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
    output[row] = bins[2];
}
```

## Related APIs

- [`asc::std::map`](map.md)
- [API list for this header](asc_std_map.md)
