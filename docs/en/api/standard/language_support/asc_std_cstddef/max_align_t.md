# asc::std::max_align_t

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

Header: `<asc/std/cstddef>`.

`asc::std::max_align_t` A type aligned at least as strictly as every scalar type.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
using ::max_align_t;
} // namespace asc::std
```

## Constraints

Types with stricter explicit alignas requirements may need separate handling.

## Example

### SIMT programming: Align a temporary record in each row workspace

Each row workspace starts at an address aligned for `max_align_t`. Its mask occupies `input[i]` bytes, followed by a temporary record requiring ordinary scalar alignment. A thread rounds the mask size up and returns the record’s byte offset from the row base. For `A = alignof(asc::std::max_align_t)`, lengths 0, 1 and A give offsets 0, A and A. The workspace must allow for padding and the record. On the 950PR device target used here, A is 8.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void align_row_workspace(const unsigned* input, asc::std::size_t* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto alignment = alignof(asc::std::max_align_t);
    const asc::std::size_t bytes = input[i];
    const auto padding = (alignment - bytes % alignment) % alignment;
    output[i] = bytes + padding;
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
