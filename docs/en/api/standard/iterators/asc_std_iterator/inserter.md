# asc::std::inserter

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

`inserter` creates an output iterator for the caller's container and insertion position; assigning to that iterator inserts at the current position and advances the position.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

```cpp
namespace asc::std {
template<class Container> constexpr asc::std::insert_iterator<Container> inserter(Container& container, typename Container::iterator position);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Container` | The container type that receives the inserted elements; it must support the insertion operation called by this adaptor. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `container` | Input/Output | The object reference used by "creates an output iterator for the caller's container and insertion position"; the referenced object must remain valid during the call. |
| `position` | Input | The iterator that points to the position for this operation; the pointed-to range must remain valid during the call. |

## Return Value

| Return type | Description |
| --- | --- |
| `asc::std::insert_iterator<Container>` | Returns the insert iterator that stores the target container and the insertion position. |

## Constraints

- The target container must support the corresponding `insert(position, value)` operation; the insert iterator stores the container's address and does not own the container.
- The container must remain valid while the adaptor is in use; insertion operations must also follow the target container's own iterator invalidation rules.

## Example

### SIMD programming: Collect accepted tiles

The caller-supplied Packet implements device-callable insert. It accepts up to four entries of value 4 or higher, then computes a position-weighted checksum. The adaptor preserves the selected order. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [31].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace inserter_tile_simd_detail {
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
    auto out = asc::std::inserter(packet, packet.begin());
    for (unsigned i = 0; i < 4; ++i) {
        if (row[i] >= 4) {
            *out++ = row[i];
        }
    }
    int checksum = 0;
    for (int i = 0; i < packet.used; ++i) {
        checksum += (i + 1) * packet.values[i];
    }
    return checksum;
}
}

__global__ __vector__ void inserter_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += inserter_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += inserter_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Collect accepted tiles

The caller-supplied Packet implements device-callable insert. It accepts up to four entries of value 4 or higher, then computes a position-weighted checksum. The adaptor preserves the selected order. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [16,15].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace inserter_tile_simt_detail {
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
    auto out = asc::std::inserter(packet, packet.begin());
    for (unsigned i = 0; i < 4; ++i) {
        if (row[i] >= 4) {
            *out++ = row[i];
        }
    }
    int checksum = 0;
    for (int i = 0; i < packet.used; ++i) {
        checksum += (i + 1) * packet.values[i];
    }
    return checksum;
}
}

__global__ void inserter_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = inserter_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
