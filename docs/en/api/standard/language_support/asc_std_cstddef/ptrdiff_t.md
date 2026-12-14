# asc::std::ptrdiff_t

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

`asc::std::ptrdiff_t` The signed integer result type of subtracting two pointers into the same array.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
using ::ptrdiff_t;
} // namespace asc::std
```

## Constraints

Pointers may refer to elements or the one-past-the-end position of the same array. The difference counts elements and must be representable in ptrdiff_t.

## Example

### SIMT programming: Find the signed displacement of a local peak

Each thread processes a row of three integer samples. It finds the first maximum, then subtracts the pointer to the center sample from the peak pointer. The signed distance in elements is −1 to the left or 1 to the right. Rows `[8, 4, 3]`, `[1, 2, 5]` and `[1, 9, 3]` give `[-1, 1, 0]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `3 × count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void peak_displacement(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 3 * i;
    const int* peak = row;
    for (unsigned col = 1; col < 3; ++col) {
        if (row[col] > *peak) {
            peak = row + col;
        }
    }
    const asc::std::ptrdiff_t displacement = peak - (row + 1);
    output[i] = static_cast<int>(displacement);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
