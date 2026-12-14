# asc::std::is_sufficiently_aligned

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

`asc::std::is_sufficiently_aligned` determines whether a pointer satisfies the specified compile-time alignment requirement.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Function Prototype

```cpp
namespace asc::std {
template<size_t ByteAlignment, class ElementType> [[nodiscard]] bool is_sufficiently_aligned(ElementType* pointer) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ByteAlignment` | The required byte alignment; must satisfy the compile-time validity conditions below. |
| `ElementType` | The element type accessed by the view, which determines the types of reads, transformations, and returned values. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | Only checks whether the address satisfies the byte alignment specified by ByteAlignment; does not read the pointed-to object and does not adjust the address. |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` when the condition holds, otherwise `false`. |

## Constraints

- This overload accepts only raw object pointers `ElementType*`, not fancy pointer objects.
- `ByteAlignment` must be a non-negative integer power of two; when the element type is not void, it must also be no less than `alignof(ElementType)`.
- Only checks whether the address value satisfies the specified byte alignment; does not read the object and does not guarantee sufficient storage at the address or the existence of a live object.

## Example

### SIMD programming: Read aligned tile metadata

Check actual alignment before using a 16-byte aligned local array. The second int is one element past its base. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace is_sufficiently_aligned_record_simd_detail {
__aicore__ int valid_length(int a, int b)
{
    alignas(16) int words[4] = {a, b, 0, 0};
    if (!asc::std::is_sufficiently_aligned<16>(words) ||
        asc::std::is_sufficiently_aligned<16>(words + 1)) { return -1; }
    const int* aligned = asc::std::assume_aligned<16>(static_cast<const int*>(words));
    return aligned[0] + aligned[1];
}
}

__global__ __vector__ void is_sufficiently_aligned_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = is_sufficiently_aligned_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT programming: Read aligned tile metadata

Check actual alignment before using a 16-byte aligned local array. The second int is one element past its base. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace is_sufficiently_aligned_record_simt_detail {
CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    alignas(16) int words[4] = {a, b, 0, 0};
    if (!asc::std::is_sufficiently_aligned<16>(words) ||
        asc::std::is_sufficiently_aligned<16>(words + 1)) { return -1; }
    const int* aligned = asc::std::assume_aligned<16>(static_cast<const int*>(words));
    return aligned[0] + aligned[1];
}
}

__global__ void is_sufficiently_aligned_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = is_sufficiently_aligned_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_memory.md)
