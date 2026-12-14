# ::operator new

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

Header: `<asc/std/new>`.

The global placement `operator new` returns the storage address provided by the caller for explicit object construction; the interface does not allocate memory.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Function Prototype

```cpp
void* operator new(__SIZE_TYPE__, void* ptr) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| Unnamed `size_t` | Input | Requested size of the object in bytes. The function returns the supplied address without allocating this many bytes. |
| `ptr` | Input | A `void*` pointing to caller-provided storage, large enough for the object and aligned for its type. |

## Return Value

| Return type | Description |
| --- | --- |
| `void*` | Returns the placement storage address provided by the caller. |

## Constraints

- Provides placement object lifetime interfaces and interfaces without dynamic allocation.

Calling ::operator new(size, ptr) directly returns ptr. A placement new expression then constructs an object in that storage. Explicitly destroy objects that need destruction before reusing or returning the storage. The scope owns the local byte buffer.

## Example

### SIMD programming: Reuse storage for a tile descriptor

Call placement operator new to obtain the provided address, then construct two consecutive tile records there. The first record is destroyed before the second is constructed. Input [7,2,5,4] gives [9,9].

Store each pair of input integers consecutively and reserve one output integer per tile. The two buffers are separate and start on 32-byte boundaries. Each vector core loads up to eight pairs into UB in one transfer and stores the results together. Launch two cores for 11 tiles. They process eight and three pairs respectively, and the last core writes only three results.

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"

namespace operator_new_tiles_simd_detail {
struct Tile { int count; };

__aicore__ int process(int a, int b)
{
    alignas(Tile) unsigned char bytes[sizeof(Tile)];
    void* address = ::operator new(sizeof(Tile), static_cast<void*>(bytes));
    auto* first = ::new (address) Tile{a};
    const int before = first->count;
    first->~Tile();
    auto* second = ::new (address) Tile{b};
    const int total = before + second->count;
    second->~Tile();
    return total;
}
}

__global__ __vector__ void operator_new_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    const unsigned first = 8 * block_idx;
    if (first >= tiles) { return; }
    const unsigned count = tiles - first < 8 ? tiles - first : 8;
    __ubuf__ int pairs[16];
    __ubuf__ int results[8];
    asc_copy_gm2ub_align(pairs, input + 2 * first, 2 * count * sizeof(int));
    asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);

    for (unsigned i = 0; i < count; ++i) {
        results[i] = operator_new_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT programming: Reuse storage for a tile descriptor

Call placement operator new to obtain the provided address, then construct two consecutive tile records there. The first record is destroyed before the second is constructed. Input [7,2,5,4] gives [9,9].

Each SIMT thread handles one tile. Launch a grid covering tiles entries. Each tile consumes two adjacent integers. Local records belong to that invocation. Pass tiles = 0 for an empty batch.

```cpp
#include <asc/std/new>
#include "simt_api/asc_simt.h"

namespace operator_new_tiles_simt_detail {
struct Tile { int count; };

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    alignas(Tile) unsigned char bytes[sizeof(Tile)];
    void* address = ::operator new(sizeof(Tile), static_cast<void*>(bytes));
    auto* first = ::new (address) Tile{a};
    const int before = first->count;
    first->~Tile();
    auto* second = ::new (address) Tile{b};
    const int total = before + second->count;
    second->~Tile();
    return total;
}
}

__global__ void operator_new_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = operator_new_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
