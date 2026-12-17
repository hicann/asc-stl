# Tensor views and indexed UB access

## Product support

Ascend 950PR and 950DT. Include `<asc/memory>` and the SDK header `<tensor_api/tensor.h>` in AIV device code to enable tensor conversion.

## Description

Initialize a dynamic-extent view with `asc::std::span elements = tensor;` or pass the tensor to a function taking a compatible dynamic span. A contiguous `asc::te::global_tensor` yields a GM view. A contiguous `asc::te::local_tensor` in UB yields a UB view. The physical element pointer determines the address space and const qualification. The underlying storage must outlive every access.

## Declarations

Template constraints are omitted below.

```cpp
// asc::std::span<T, asc::std::dynamic_extent>
template <class Tensor>
__aicore__ span(const Tensor& tensor) noexcept;

namespace asc {
template <class T, asc::std::size_t N>
__aicore__ auto as_tensor(asc::std::span<__gm__ T, N> src) noexcept;
template <class T, asc::std::size_t N>
__aicore__ constexpr auto as_tensor(asc::std::span<__ubuf__ T, N> src) noexcept;

template <class T, class Index>
__aicore__ status gather(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> src,
    asc::std::span<__ubuf__ const Index> indices) noexcept;
template <class T, class Index>
__aicore__ status scatter(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> src,
    asc::std::span<__ubuf__ const Index> indices) noexcept;
template <memory_space Space>
__aicore__ void wait_memory() noexcept;
}
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| tensor | Contiguous GM or UB tensor. |
| src, dst | Input and output views. |
| indices | Integer indices in UB, in access order. |
| Space | Memory space whose accesses must complete. |

## Return values

In AIV control code, `gather` performs `dst[i] = src[indices[i]]` and `scatter` performs `dst[indices[i]] = src[i]`. Use dynamic-extent UB spans and integer indices. An undersized gather destination or scatter source yields `insufficient_storage`. Out-of-range indices or duplicate scatter destinations yield `invalid_argument`. On these errors the destination retains its contents. Check the returned `status` with `success()`. Call `wait_memory<asc::memory_space::global>()` or `wait_memory<asc::memory_space::unified_buffer>()` to wait for accesses to the corresponding space.

## Constraints

- A rank-one tensor requires unit stride. A non-unit static stride is rejected at compile time. A non-unit runtime stride or a negative extent yields an empty span.
- Higher ranks require scalar extents and strides in contiguous row-major order. Singleton axes may have arbitrary strides. A zero extent preserves the start address and yields a zero length. Padding, transposed or other noncontiguous layouts, negative extents, and an overflowing element count yield empty spans.
- Fixed-extent destinations, nested layouts, other memory spaces such as L1, and nibble-addressed packed elements are excluded at compile time. Read-only elements retain their const qualification.
- `asc::as_tensor(src)` accepts static- and dynamic-extent GM/UB spans. It returns an official one-dimensional, unit-stride tensor with the same start, length and element access. Both conversions reuse the original storage.

## Examples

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

This UB helper permutes channels using separate input, output, and index regions. An RGB input and the index table `{2, 1, 0}` produce BGR output.

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::status reorder_channels(__ubuf__ float* dst, __ubuf__ const float* src,
    __ubuf__ const unsigned* order, unsigned channels)
{
    return asc::gather(asc::std::span(dst, channels), asc::std::span(src, channels),
        asc::std::span(order, channels));
}
#endif
```

## Write channels using an inverse map

Use the scalar scatter overload when each source channel has a destination index. With src=[R,G,B] and to=[2,0,1], dst receives [G,B,R]. Use three independent UB regions. A duplicate or out-of-range destination returns invalid_argument and preserves dst.

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::status map_channels(__ubuf__ float* dst, __ubuf__ const float* src,
                                           __ubuf__ const unsigned* to, unsigned channels)
{
    return asc::scatter(asc::std::span(dst, channels), asc::std::span(src, channels),
                        asc::std::span(to, channels));
}
#endif
```

## Related APIs

[make_tensor](https://asc.gitcode.com/api/SIMD-API/tensor_api/tensor/make_tensor.html) · [make_mem_ptr](https://asc.gitcode.com/api/SIMD-API/tensor_api/tensor/make_mem_ptr.html) · [Header index](../asc_memory.md)

## Individual API reference

- [`as_tensor`](api/as_tensor.md)
- [`gather`](api/gather.md)
- [`scatter`](api/scatter.md)
- [`span`](api/span.md)
- [`wait_memory`](api/wait_memory.md)
