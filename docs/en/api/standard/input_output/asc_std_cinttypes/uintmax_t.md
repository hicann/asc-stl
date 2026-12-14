# asc::std::uintmax_t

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

Include `<asc/std/cinttypes>` or `<asc/std/cstdint>`.

`asc::std::uintmax_t` can represent every value of every standard unsigned integer type on the target. On 950PR its underlying type is `unsigned long`.

## Declaration

The target compiler provides the underlying integer type.

```cpp
namespace asc::std {
using uintmax_t = __UINTMAX_TYPE__;
}
```

## Constraints

uintmax_t is unsigned and its arithmetic wraps modulo one more than its maximum value.

## Example

### SIMT programming: build byte offsets for a pitched tensor

During index preprocessing, each thread multiplies one unsigned 32-bit row index by the row pitch to obtain a byte offset from the tensor start. Widening the row index to `asc::std::uintmax_t` before multiplication preserves offsets greater than 32 bits. The product of two unsigned 32-bit values fits the 64-bit `uintmax_t` on 950PR.

`rows` and `offsets` each hold `count` elements. Launch a one-dimensional grid covering the row indices. With `rows = [0, 65536, 65537]` and `row_stride_bytes = 65536`, the output is `[0, 4294967296, 4295032832]`. The kernel builds the offset table without allocating the tensor described by those offsets.

```cpp
#include <asc/std/cinttypes>

__global__ void row_byte_offsets(const unsigned* rows, asc::std::uintmax_t* offsets,
                                 unsigned count, unsigned row_stride_bytes)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    offsets[i] = static_cast<asc::std::uintmax_t>(rows[i]) * row_stride_bytes;
}
```

## Related APIs

- [Compute and print a row offset wider than 32 bits in vector-core control code.](priumax.md)
- [API list for this header](asc_std_cinttypes.md)
