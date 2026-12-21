# asc::std::set::iterator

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

`asc::std::set::iterator` is a forward iterator that visits keys in comparator order. For a dereferenceable iterator, `it++` returns a copy of the previous position and advances `it` to the next key or to `end()`. Iterators obtained from `begin()`, `find()` and the result of `insert()` provide read-only access to the key. `*it` returns `const Key&` and `it.operator->()` returns `const Key*`.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `set`](https://en.cppreference.com/w/cpp/header/set).

## Declaration

Member of: [`asc::std::set`](set.md).

```cpp
// Excerpt of the declaration inside class asc::std::set; template parameters and other members are provided by the owning class.
using iterator = typename tree_type::iterator;
```

## Constraints

- `end()` can be compared. Dereference, member access and increment require an iterator referring to a live node. Library assertions diagnose a null node for these operations.
- In Host and AI Core SIMT programming, set<Key,Compare,A> uses an explicit GM arena.
- Construction from an allocator and from Compare+allocator.
- empty/size/begin/end/insert/find/count/clear.
- AVL balancing with a logarithmic-time insertion/lookup core.
- Duplicate-key rejection, ordered iteration, move, and destruction.
- Only the domain where capacity is sufficient and keys/comparators/allocators do not throw.
- Host and AI Core SIMT programming.

## Example

Each SIMT thread processes four group labels, ignores zero and normalizes negative labels by magnitude. Allocate RowStorage-aligned GM workspace of at least count × sizeof(RowStorage) bytes. Nodes use the row’s 512-byte arena. Traverse keys in ascending order and encode the single-digit labels as decimal digits. Rows [-2,2,5,0], all zeros, and [4,-1,4,1] produce [25, 0, 14].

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

__global__ void group_set_iterator(const int* input, int* output, unsigned char* workspace, unsigned count)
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
            bins.insert(id);
        }
    }
    int result = 0;
    for (Table::iterator it = bins.begin(); it != bins.end(); ++it) {
        result = 10 * result + *it;
    }
    output[row] = result;
}
```

## Related APIs

- [`asc::std::set`](set.md)
- [API list for this header](asc_std_set.md)
