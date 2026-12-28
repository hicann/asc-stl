# asc::std::uninitialized_fill_n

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

Header: `<asc/std/memory>`.

`asc::std::uninitialized_fill_n` performs, on the specified number of objects in uninitialized storage, the construction, copy, or move operation named by the interface.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Function Prototype

```cpp
namespace asc::std {
template<class ForwardIterator, class Size, class T> ForwardIterator uninitialized_fill_n(ForwardIterator first, Size count, const T& value);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ForwardIterator` | The iterator type pointing to the uninitialized target storage; must satisfy the traversal capabilities required by the prototype. |
| `Size` | The type representing the number of objects to construct, usually an integer type or an iterator difference type. |
| `T` | The type of object to construct in the storage, i.e. the type of value. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The start iterator or pointer of the target storage range; the pointed-to storage has no constructed objects yet. |
| `count` | Input | The number of objects starting from first to construct with value. |
| `value` | Input | The value to copy-construct at every position. |

## Return Value

| Return type | Description |
| --- | --- |
| `ForwardIterator` | Returns the position past the last fully constructed object; on construction failure, handled according to the exception constraints on this page. |

## Constraints

- This function can be called directly from a vector function (VF) in mixed SIMT code. Iterator operations, construction and destruction must also be valid in the VF.
- The storage is provided by the caller and satisfies the alignment requirements.
- When a rollback would throw, the related operations on the device side must not throw.

## Example

### SIMD programming: Build staged tile values

Construct two slots with the initial tile length, then replace the last slot with the known tail length. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace uninitialized_fill_n_record_simd_detail {
__aicore__ int valid_length(int a, int b)
{
    alignas(int) unsigned char bytes[2 * sizeof(int)];
    auto* dst = reinterpret_cast<int*>(bytes);
    auto* end = asc::std::uninitialized_fill_n(dst, 2, a);
    if (end != dst + 2) { return -1; }
    dst[1] = b;
    const int result = dst[0] + dst[1];
    asc::std::destroy_n(dst, 2);
    return result;
}
}

__global__ __vector__ void uninitialized_fill_n_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = uninitialized_fill_n_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT programming: Build staged tile values

Construct two slots with the initial tile length, then replace the last slot with the known tail length. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace uninitialized_fill_n_record_simt_detail {
asc_stl_lib_simt_api int valid_length(int a, int b)
{
    alignas(int) unsigned char bytes[2 * sizeof(int)];
    auto* dst = reinterpret_cast<int*>(bytes);
    auto* end = asc::std::uninitialized_fill_n(dst, 2, a);
    if (end != dst + 2) { return -1; }
    dst[1] = b;
    const int result = dst[0] + dst[1];
    asc::std::destroy_n(dst, 2);
    return result;
}
}

__global__ void uninitialized_fill_n_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = uninitialized_fill_n_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_memory.md)
