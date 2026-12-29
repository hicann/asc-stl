# asc::std::array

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

Include `<asc/std/array>` and use C++17 or later. The explicitly typed `asc::std::array<T, Size>` is available in host, AI Core SIMD and AI Core SIMT code.

An `array` stores a fixed number of contiguous elements inside the object. For example, an `asc::std::array<unsigned, 3>` can hold the three channels of a pixel or the order in which to copy three image planes.

Standard semantics reference: [cppreference `array`](https://en.cppreference.com/w/cpp/header/array).

## Declaration

```cpp
namespace asc::std {
template<class T, size_t Size> struct array;
template<class T> struct array<T, 0>;

template<class T, class... Args, enable_if_t<(is_same_v<T, Args> && ...), int> = 0>
array(T, Args...) -> array<T, 1 + sizeof...(Args)>;
} // namespace asc::std
```

## Template parameters

| Parameter | Meaning |
| --- | --- |
| `T` | Element type. For example, use `unsigned` for channel indices or `float` for pixel values. |
| `Size` | Compile-time element count of type `asc::std::size_t`. Zero is allowed. |

## Constraints

- [`array::at`](array_at.md) requires a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. It throws `std::out_of_range` on an invalid index.
- In host-only builds with a standard library, ASC-STL supports structured bindings. Provide one name per element. Reference bindings refer to the original elements and preserve their constness.
- Specify the type and length on the device, for example `asc::std::array<unsigned, 3> color{{10, 20, 30}};`. The deduction guide in this version is host-only and requires initializers of the same type.

- `Size` is the number of elements determined at compile time and can be `0`. When `Size == 0`, there are no accessible elements, and the subscript, `front`, `back`, or `get` cannot be used to access elements.
- When `Size > 0`, `T` must be usable as the element type of a built-in array; operations such as fill, comparison, and swap additionally require `T` to support the corresponding element operations.
- The element storage is located inside the `array` object and is not dynamically allocated by the container; the resource operations of the element type itself are still determined by `T`.
- The exception specification is subject to the declaration of each operation. For example, `fill` for a non-empty array is not declared `noexcept`, and whether the member `swap` is `noexcept` depends on whether the elements can be swapped without throwing. Element operations used on the device side must not throw.

## Example

Both kernels convert RGB to BGR. With planar input, each core can copy an entire plane. With interleaved input, each thread can load the three channels of one pixel and write them to a separate output buffer.

### SIMD programming: reorder the channel planes of an image row

A row has eight pixels stored as eight R values, eight G values and eight B values. Launch three vector cores, one per output plane. The control code indexes `source_plane` by output channel. The entries `{2, 1, 0}` select the B, G and R input planes in order. The calls to `asc_copy_gm2ub` and `asc_copy_ub2gm` move the data.

Use separate, 32-byte-aligned global buffers for `rgb` and `bgr`, each holding 24 floats. Each core transfers 32 bytes. The event orders the outbound copy after the inbound copy has populated the on-chip buffer.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void reorder_planes(__gm__ float* rgb, __gm__ float* bgr)
{
    asc_init();
    constexpr unsigned pixels = 8;
    const asc::std::array<unsigned, 3> source_plane{{2, 1, 0}};
    const unsigned plane = block_idx;
    __ubuf__ float row[pixels];

    asc_copy_gm2ub(row, rgb + source_plane[plane] * pixels, sizeof(row));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(bgr + plane * pixels, row, sizeof(row));
    asc_sync();
}
```

| Output positions | Input selected by `source_plane` | Eight output values |
| --- | --- | --- |
| `bgr[0..7]` | B plane | `[30, 31, 32, 33, 34, 35, 36, 37]` |
| `bgr[8..15]` | G plane | `[20, 21, 22, 23, 24, 25, 26, 27]` |
| `bgr[16..23]` | R plane | `[10, 11, 12, 13, 14, 15, 16, 17]` |

The input planes in this example hold R values `10…17`, G values `20…27` and B values `30…37`. Pixel order within each plane is preserved.

### SIMT programming: swap red and blue for each pixel

The input stores three adjacent unsigned values per RGB pixel. Use a one-dimensional grid with at least `pixels` threads and global thread indices representable as `unsigned`. The separate `rgb` and `bgr` buffers each hold `3 × pixels` elements.

Each active thread loads one pixel into its own `color` array. Here `front()` is R, `color[1]` is G and `back()` is B. The thread writes these in reverse order. Threads beyond the pixel count return before reading.

```cpp
#include <asc/std/array>

__global__ void reorder_pixels(const unsigned* rgb, unsigned* bgr, unsigned pixels)
{
    const unsigned pixel = blockIdx.x * blockDim.x + threadIdx.x;
    if (pixel >= pixels) {
        return;
    }
    const auto base = static_cast<asc::std::size_t>(pixel) * 3;
    const asc::std::array<unsigned, 3> color{{rgb[base], rgb[base + 1], rgb[base + 2]}};
    bgr[base] = color.back();
    bgr[base + 1] = color[1];
    bgr[base + 2] = color.front();
}
```

For `pixels = 2`, the input `[10, 20, 30, 4, 5, 6]` contains two pixels. Thread 0 writes `[30, 20, 10]` and thread 1 writes `[6, 5, 4]`, producing `[30, 20, 10, 6, 5, 4]`.

### Device deduction restriction (expected compile failure)

Specify the type and length on the device, for example `asc::std::array<int, 3>`. The following uses the host-only class template deduction guide.

```cpp
#include <asc/std/array>

extern "C" __global__ __vector__ void rejected_example_array_array(__gm__ int* out)
{
    asc::std::array values{2, 4, 6};
    out[0] = values[0];
}
```

## Related APIs

- [`value_type`, `size_type`, `difference_type`, `reference`, `const_reference`, `pointer`, `const_pointer`, `iterator`, `const_iterator`, `reverse_iterator`, `const_reverse_iterator`](array_member_types.md)
- [`operator[]`, `front`, `back`, `data`, `elements`](array_element_access.md)
- [`begin`, `end`, `cbegin`, `cend`, `rbegin`, `rend`, `crbegin`, `crend`](array_iterators.md)
- [`empty`, `size`, `max_size`](array_capacity.md)
- [`fill`, `swap`](array_modifiers.md)

- [API list for this header](asc_std_array.md)

[Complete usage example](../../../../../../examples/standard/array_statistics/README_en.md).
