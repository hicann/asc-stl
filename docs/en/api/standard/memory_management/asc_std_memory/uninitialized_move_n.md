# asc::std::uninitialized_move_n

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

`asc::std::uninitialized_move_n` moves at most `count` objects starting from `first`, constructs objects one by one in the uninitialized storage starting at `result`, and returns the respective ends of the input and output. A non-positive count constructs no objects.

## Function Prototype

```cpp
namespace asc::std {
template<class InputIterator, class Size, class ForwardIterator> pair<InputIterator, ForwardIterator> uninitialized_move_n(InputIterator first, Size count, ForwardIterator result);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | The iterator type used to read the input range's elements; must satisfy the traversal capabilities required by the prototype. |
| `Size` | Integer type of the element count. |
| `ForwardIterator` | Forward iterator into uninitialized output storage. Copy, increment, comparison and dereference must not throw. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The start iterator or pointer of the input range. |
| `count` | Input | The number of elements participating in the operation. |
| `result` | Output | Start of the uninitialized destination storage. |

## Return Value

| Return type | Description |
| --- | --- |
| `pair<InputIterator, ForwardIterator>` | The `first` member is the input iterator after the move completes, and the `second` member is the past-the-end iterator of the constructed output range; the two belong to the input and output ranges respectively. |

## Constraints

- This function can be called directly from a vector function (VF) in mixed SIMT code. Iterator operations, construction and destruction must also be valid in the VF.
- The storage is provided by the caller and satisfies the alignment requirements.
- On Host with exceptions enabled, if construction or input iterator increment throws, the function destroys all destination objects it constructed and propagates the exception. The operations must not throw on Device.

## Example

### SIMD programming: Build staged tile values

Move two move-only tile records into uninitialized storage and check the moved-from state. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace uninitialized_move_n_record_simd_detail {
struct Item {
    int length;
    __aicore__ explicit Item(int value) : length(value) {}
    __aicore__ Item(Item&& other) noexcept : length(other.length) { other.length = 0; }
};

__aicore__ int valid_length(int a, int b)
{
    Item source[2] = {Item(a), Item(b)};
    alignas(Item) unsigned char bytes[2 * sizeof(Item)];
    auto* dst = reinterpret_cast<Item*>(bytes);
    auto end = asc::std::uninitialized_move_n(source, 2, dst);
    const bool complete = end.first == source + 2 && end.second == dst + 2;
    const int result = complete && source[0].length == 0 && source[1].length == 0 ? dst[0].length + dst[1].length : -1;
    asc::std::destroy_n(dst, 2);
    return result;
}
}

__global__ __vector__ void uninitialized_move_n_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = uninitialized_move_n_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

Move two move-only tile records into uninitialized storage and check the moved-from state. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace uninitialized_move_n_record_simt_detail {
struct Item {
    int length;
    asc_stl_lib_simt_api explicit Item(int value) : length(value) {}
    asc_stl_lib_simt_api Item(Item&& other) noexcept : length(other.length) { other.length = 0; }
};

asc_stl_lib_simt_api int valid_length(int a, int b)
{
    Item source[2] = {Item(a), Item(b)};
    alignas(Item) unsigned char bytes[2 * sizeof(Item)];
    auto* dst = reinterpret_cast<Item*>(bytes);
    auto end = asc::std::uninitialized_move_n(source, 2, dst);
    const bool complete = end.first == source + 2 && end.second == dst + 2;
    const int result = complete && source[0].length == 0 && source[1].length == 0 ? dst[0].length + dst[1].length : -1;
    asc::std::destroy_n(dst, 2);
    return result;
}
}

__global__ void uninitialized_move_n_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = uninitialized_move_n_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_memory.md)
