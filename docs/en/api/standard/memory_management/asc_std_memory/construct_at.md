# asc::std::construct_at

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

`asc::std::construct_at` constructs a `T` object with the forwarded arguments in caller-provided storage satisfying `T`'s alignment requirements. After successful construction the object can be accessed through the returned pointer; `destroy_at` can be called when the object's lifetime ends.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Function Prototype

```cpp
namespace asc::std {
template<class T, class ...Args> constexpr T* construct_at(T* location, Args&&... args);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The type of object to construct in the target storage. |
| `Args` | The list of argument types passed to `T`'s constructor. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `location` | Output | The address of uninitialized storage satisfying the target object's size and alignment; the call starts the object's lifetime there, and the construction arguments determine its initial value. |
| `args` | Input/Output | Arguments forwarded with their original value categories for parenthesized direct initialization of `T`. |

## Return Value

| Return type | Description |
| --- | --- |
| `T *` | Returns a pointer to the newly constructed object, at the same address as `location`. |

## Constraints

- The storage is provided by the caller and satisfies the alignment requirements.
- On Host with exceptions enabled, constructor exceptions propagate to the caller. Construction must not throw on Device.

## Example

### SIMD programming: Construct tile bounds in place

Start the tile descriptor’s lifetime in aligned local storage once the offset and length are known. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace construct_at_record_simd_detail {
struct Bounds {
    int begin;
    int length;
    __aicore__ Bounds(int start, int count) : begin(start), length(count) {}
};

__aicore__ int valid_length(int a, int b)
{
    alignas(Bounds) unsigned char bytes[sizeof(Bounds)];
    auto* tile = asc::std::construct_at(reinterpret_cast<Bounds*>(bytes), a, b);
    const int end = tile->begin + tile->length;
    asc::std::destroy_at(tile);
    return end;
}
}

__global__ __vector__ void construct_at_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = construct_at_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT programming: Construct tile bounds in place

Start the tile descriptor’s lifetime in aligned local storage once the offset and length are known. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace construct_at_record_simt_detail {
struct Bounds {
    int begin;
    int length;
    CANN_ASC_STL_SIMT_API Bounds(int start, int count) : begin(start), length(count) {}
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    alignas(Bounds) unsigned char bytes[sizeof(Bounds)];
    auto* tile = asc::std::construct_at(reinterpret_cast<Bounds*>(bytes), a, b);
    const int end = tile->begin + tile->length;
    asc::std::destroy_at(tile);
    return end;
}
}

__global__ void construct_at_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = construct_at_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [asc::std::destroy_at](destroy_at.md)
