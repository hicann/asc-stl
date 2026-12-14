# asc::std::launder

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

Header: `<asc/std/new>`. Including only `<asc/std/memory>` does not provide this function.

`asc::std::launder` obtains a pointer usable for accessing the new object after an object lifetime transition.

Standard semantics reference: [cppreference `launder`](https://en.cppreference.com/w/cpp/utility/launder).

## Function Prototype

```cpp
namespace asc::std {
template<class T> constexpr T* launder(T* pointer) noexcept;
}
```

This single template has been provided since C++17 and can be used in the corresponding pointer domains of Host, AI Core SIMD programming, and AI Core SIMT programming.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The type of the currently live object; must satisfy the object type and reachable-storage requirements. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | Points to the address of a live object of the corresponding type and must satisfy the object type and storage reachability conditions; creates no object and extends no lifetime. |

## Return Value

| Return type | Description |
| --- | --- |
| `T*` | A pointer to the currently live object at the same storage address. |

## Constraints

- Before the call, a type-compatible live object must already exist at the given address and the storage reachability conditions must hold; this function allocates no storage and starts no object lifetime.
- The returned pointer's usable period is limited by the lifetimes of the current object and the underlying storage; after destroying the object it must not be used for access again.
- The header and the pointer's execution location and address space must match; this call performs no GM/UB address-space conversion.

## Example

### SIMD programming: Reuse a tile record with a const field

Reconstruct a tile record at the original address and recover the new object from a saved const pointer. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"
#include <asc/std/new>

namespace launder_record_simd_detail {
struct Tile { const int length; };

__aicore__ int valid_length(int a, int b)
{
    alignas(Tile) unsigned char bytes[sizeof(Tile)];
    auto* first = ::new (static_cast<void*>(bytes)) Tile{a};
    const Tile* saved = first;
    const int previous = first->length;
    asc::std::destroy_at(first);
    auto* second = ::new (static_cast<void*>(bytes)) Tile{b};
    const int combined = previous + asc::std::launder(saved)->length;
    asc::std::destroy_at(second);
    return combined;
}
}

__global__ __vector__ void launder_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = launder_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
    if (count <= 0 || count > 8) { return; }

    __ubuf__ int values[8];
    const unsigned bytes = static_cast<unsigned>(count) * sizeof(int);
    asc_copy_gm2ub_align(values, input + 8 * row, bytes);
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + 8 * row, values, bytes);
    asc_sync();
}
```

### SIMT programming: Reuse a tile record with a const field

Reconstruct a tile record at the original address and recover the new object from a saved const pointer. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

namespace launder_record_simt_detail {
struct Tile { const int length; };

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    alignas(Tile) unsigned char bytes[sizeof(Tile)];
    auto* first = ::new (static_cast<void*>(bytes)) Tile{a};
    const Tile* saved = first;
    const int previous = first->length;
    asc::std::destroy_at(first);
    auto* second = ::new (static_cast<void*>(bytes)) Tile{b};
    const int combined = previous + asc::std::launder(saved)->length;
    asc::std::destroy_at(second);
    return combined;
}
}

__global__ void launder_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = launder_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list of the new header this interface belongs to](../../language_support/asc_std_new/asc_std_new.md)
- [Object construction and destruction interfaces](asc_std_memory.md)
