# asc::std::insert_iterator::`operator=`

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

Header: `<asc/std/iterator>`.

`asc::std::insert_iterator::operator=` updates the object through the selected assignment overload and returns the specified result.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`asc::std::insert_iterator`](insert_iterator.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside asc::std::insert_iterator; template parameters and other members are provided by the enclosing class.
constexpr insert_iterator<Container>& operator=(const typename Container::value_type& value);
```

### Prototype 2

```cpp
// Excerpt of the declaration inside asc::std::insert_iterator; template parameters and other members are provided by the enclosing class.
constexpr insert_iterator<Container>& operator=(typename Container::value_type&& value);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The element value to be inserted at the container's current insertion position; it is inserted by copy by calling `container->insert(iter, value)`, and the stored position is updated to the position after the returned one. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input/Output | The element value to be inserted at the container's current insertion position; it is inserted by move by calling `container->insert(iter, asc::std::move(value))`, and the stored position is updated to the position after the returned one; the moved-from state of the value follows its type's conventions. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `insert_iterator<Container> &` | Returns a reference to the updated current object; assignment or compound operations can continue on it. |
| Prototype 2 | `insert_iterator<Container> &` | Returns a reference to the updated current object; assignment or compound operations can continue on it. |

## Constraints

- The target container must support the corresponding `insert(position, value)` operation; the insert iterator stores the container's address and does not own the container.
- The container must remain valid while the adaptor is in use; insertion operations must also follow the target container's own iterator invalidation rules.

## Example

### SIMD programming: Collect accepted tiles

The caller-supplied Packet implements device-callable insert. It accepts up to four entries of value 4 or higher, then computes a position-weighted checksum. The adaptor preserves the selected order. The assignment invokes the adaptor assignment operation shown on this page. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [31].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace insert_iterator_operator_assign_tile_simd_detail {
struct Packet {
    using value_type = int;
    using iterator = int*;
    int values[4]{};
    int used = 0;
    __aicore__ int* begin() { return values; }
    __aicore__ int* end() { return values + used; }
    __aicore__ iterator insert(iterator pos, int value)
    {
        const auto index = pos - values;
        for (int i = used; i > index; --i) { values[i] = values[i - 1]; }
        values[index] = value;
        ++used;
        return values + index;
    }
};

__aicore__ int tile_score(int (&row)[4])
{
    using Writer = asc::std::insert_iterator<Packet>;
    Packet packet{};
    Writer out(packet, packet.begin());
    for (unsigned i = 0; i < 4; ++i) {
        if (row[i] >= 4) {
            if (i % 2 == 0) { out = static_cast<const int&>(row[i]); }
            else { out = int(row[i]); }
        }
    }
    int checksum = 0;
    for (int i = 0; i < packet.used; ++i) {
        checksum += (i + 1) * packet.values[i];
    }
    return checksum;
}
}

__global__ __vector__ void insert_iterator_operator_assign_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    __ubuf__ int staged[8];
    int sum = 0;
    const unsigned paired = tiles - tiles % 2;
    for (unsigned tile = 0; tile < paired; tile += 2) {
        asc_copy_gm2ub(staged, input + 4ULL * tile, sizeof(staged));
        asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);
        for (unsigned half = 0; half < 2; ++half) {
            int row[4];
            for (unsigned j = 0; j < 4; ++j) { row[j] = staged[4 * half + j]; }
            sum += insert_iterator_operator_assign_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += insert_iterator_operator_assign_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Collect accepted tiles

The caller-supplied Packet implements device-callable insert. It accepts up to four entries of value 4 or higher, then computes a position-weighted checksum. The adaptor preserves the selected order. The assignment invokes the adaptor assignment operation shown on this page. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [16,15].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace insert_iterator_operator_assign_tile_simt_detail {
struct Packet {
    using value_type = int;
    using iterator = int*;
    int values[4]{};
    int used = 0;
    CANN_ASC_STL_SIMT_API int* begin() { return values; }
    CANN_ASC_STL_SIMT_API int* end() { return values + used; }
    CANN_ASC_STL_SIMT_API iterator insert(iterator pos, int value)
    {
        const auto index = pos - values;
        for (int i = used; i > index; --i) { values[i] = values[i - 1]; }
        values[index] = value;
        ++used;
        return values + index;
    }
};

CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Writer = asc::std::insert_iterator<Packet>;
    Packet packet{};
    Writer out(packet, packet.begin());
    for (unsigned i = 0; i < 4; ++i) {
        if (row[i] >= 4) {
            if (i % 2 == 0) { out = static_cast<const int&>(row[i]); }
            else { out = int(row[i]); }
        }
    }
    int checksum = 0;
    for (int i = 0; i < packet.used; ++i) {
        checksum += (i + 1) * packet.values[i];
    }
    return checksum;
}
}

__global__ void insert_iterator_operator_assign_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = insert_iterator_operator_assign_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [`asc::std::insert_iterator`](insert_iterator.md)
- [API list for this header](asc_std_iterator.md)
