# `asc::as_tensor`

## Product support

Ascend 950PR / 950DT, AIV control code or the VF context indicated in the declaration.

## Description

Construct a rank-one unit-stride Tensor API view over the same GM or UB storage as the span.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T, asc::std::size_t Extent, asc::std::enable_if_t<detail::span_tensor_element<T>, int> = 0>
__aicore__ auto as_tensor(asc::std::span<__gm__ T, Extent> src) noexcept;

template <class T, asc::std::size_t Extent, asc::std::enable_if_t<detail::span_tensor_element<T>, int> = 0>
__aicore__ constexpr auto as_tensor(asc::std::span<__ubuf__ T, Extent> src) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `src` | Register or view supplying input elements. |

## Return value

The GM overload returns a rank-one te::global_tensor and the UB overload a rank-one te::local_tensor. Both reference the original elements.

## Constraints

- A rank-one tensor requires unit stride. A non-unit static stride is rejected at compile time. A non-unit runtime stride or a negative extent yields an empty span.
- Higher ranks require scalar extents and strides in contiguous row-major order. Singleton axes may have arbitrary strides. A zero extent preserves the start address and yields a zero length. Padding, transposed or other noncontiguous layouts, negative extents, and an overflowing element count yield empty spans.
- Fixed-extent destinations, nested layouts, other memory spaces such as L1, and nibble-addressed packed elements are excluded at compile time. Read-only elements retain their const qualification.
- `asc::as_tensor(src)` accepts static- and dynamic-extent GM/UB spans. It returns an official one-dimensional, unit-stride tensor with the same start, length and element access. Both conversions reuse the original storage.

## Example

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline void set_first_channel(__ubuf__ float* channels, unsigned n, float gain)
{
    if (n == 0) return;
    auto tile = asc::as_tensor(asc::std::span(channels, n));
    tile[asc::te::make_coord(0)] = gain;
}
#endif
```

### Example use

This single-core kernel extracts a row from a contiguous GM matrix into a separate output buffer with room for `columns` elements. For input `[[1,2],[3,4],[5,6]]`, selecting row 1 returns `[3,4]`.

```cpp
#include <asc/memory>
#include <tensor_api/tensor.h>

extern "C" __global__ __vector__ void extract_row(
    __gm__ const float* input, __gm__ float* output, unsigned rows, unsigned columns, unsigned row)
{
#if defined(__NPU_ARCH__)
    namespace te = asc::te;
    if (row >= rows || columns == 0) {
        return;
    }
    auto matrix = te::make_tensor(te::make_mem_ptr<te::location::gm>(input),
        te::make_shape(rows, columns), te::make_stride(columns, te::_1{}));
    asc::std::span elements = matrix;
    if (elements.empty()) {
        return;
    }
    auto selected = asc::as_tensor(elements.subspan(static_cast<asc::std::size_t>(row) * columns, columns));
    for (unsigned col = 0; col < columns; ++col) {
        output[col] = selected[te::make_coord(col)];
    }
#endif
}
```

[Full operator context](../indexed.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/tensor_api.h)
- [Tensor views and indexed UB access](../indexed.md)
