# asc::std::span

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

Header: `<asc/std/span>`.

`asc::std::span` observes a contiguous sequence of elements in a non-owning way.

Standard semantics reference: [cppreference `span`](https://en.cppreference.com/w/cpp/header/span).

On Ascend 950, including the extension header `<asc/memory>` in AIV control code enables implicit construction of dynamic-extent spans from contiguous Tensor API GM/UB tensors. See [Tensor views and indexed UB access](../../../extension/address_spaces_and_memory_views/asc_memory/device/indexed.md).

## Declaration

```cpp
namespace asc::std {
template<class T, size_t Extent = dynamic_extent> class span;
} // namespace asc::std
```

## Constraints

- [`span::at`](span_at.md) requires a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. It throws `std::out_of_range` on an invalid index.
- A nonempty view requires valid storage. Host library assertions check for a null pointer when constructing a nonempty view from a pointer and count. A null pointer with a zero count forms an empty view. The caller is responsible for the device address space and available capacity.
- Both C++17 and C++20 support construction from a pointer or contiguous iterator plus a count, a contiguous iterator plus a sized sentinel, an array, another compatible span, and a contiguous sized range.
- The element reference of the iterator or range must be convertible to the element type corresponding to `T`; when constructing a writable span, the `const` of elements must not be removed, and derived-class elements must not be converted to base-class elements in array fashion.
- A non-borrowed range must be an lvalue, or the span's element type must be `const`. A span does not own the data; the original elements must remain valid for the whole duration of access.
- A fixed extent must match the input count. Arrays and fixed spans whose static extent does not match do not participate in construction; dynamic counts and range counts are guaranteed correct by the caller.
- A second argument convertible to a count is treated as the count; a heterogeneous sentinel must support two-way distance operations with the iterator.
- On the host, construction propagates exceptions from sentinel subtraction and from obtaining the range data pointer or size. On the device, these operations must not throw.
- In Ascend 950 AIV control code, a qualified pointer and a count deduce a span with the same GM or UB element address space.
- Template slicing of a dynamic-extent span requires valid runtime bounds. For `first<Count>()` and `last<Count>()`, `Count` must not exceed `size()`. For `subspan<Offset, Count>()`, `Offset` must not exceed `size()`, and an explicit `Count` must not exceed `size()` minus `Offset`.

## Key Features

On Host with C++20, the view can be constructed from a contiguous range from the system standard library, such as an lvalue `std::vector<T>`.

Both C++17 and C++20 provide class template argument deduction. Built-in arrays and `asc::std::array` deduce a fixed extent, and generic contiguous ranges deduce a dynamic extent. When an iterator is combined with an integral-constant-class count, the constant value of the count object can be used to deduce a fixed extent; an ordinary runtime count keeps a dynamic extent. Availability of these library interfaces does not require enabling the C++26 language mode.

Both specializations can be copied and assigned. The table lists the construction arguments used in the kernel below. It denotes a contiguous iterator, and End a sized sentinel for it.

| Construction form | Arguments and conditions |
| --- | --- |
| `span()` | Default construction is available for dynamic extent and fixed extent zero. |
| `span(It first, size_type count)` | Observe count elements at first. A fixed view requires count to equal Extent. |
| `span(U* first, V* last)` | Pointer pair for a fixed extent. Both pointers belong to the same array (one-past is allowed) and their distance equals `Extent`. |
| `span(It first, End last)` | Use the distance over [first,last). The fixed view has a dedicated pointer/pointer overload. Its separate non-pointer-pair sentinel constructor is explicit. |
| `span(U (&a)[N])` | Built-in array; element constness is preserved. |
| `span(array<U,N>& a), span(const array<U,N>& a)` | Separate overloads take mutable and const arrays. A fixed view must match N. |
| `span(const span<U,N>& other)` | Element types must be array-pointer compatible. Conversion from dynamic to fixed extent is explicit and requires matching counts. |
| `span(Range&& range)` | A sized contiguous range. The fixed view has an explicit range constructor. A temporary non-borrowed range requires read-only elements and storage that survives access. |

### Fixed- and dynamic-extent views on the host

Normalize four samples in place. The array constructor preserves extent 4. The pointer and count pass the same storage to a function taking a dynamic-extent span.

```cpp
#include <asc/std/span>
#include <cstdio>

void scale(asc::std::span<float> samples, float gain)
{
    for (float& sample : samples) {
        sample *= gain;
    }
}

int main()
{
    float data[] = {1, 2, 3, 4};
    asc::std::span fixed = data;
    scale(asc::std::span(data + 0, fixed.size()), 0.25f);
    for (float sample : fixed) {
        std::printf("%.2f ", sample);
    }
}
```

The output is `0.25 0.50 0.75 1.00`.

### Deduction from GM and UB pointers in AIV control code

This single-core kernel reverses four channels. Input and output each address four elements. The UB tile holds the channels in reverse order.

```cpp
#include <asc/std/span>
#include <tensor_api/tensor.h>

extern "C" __global__ __vector__ void reverse_channels(__gm__ const unsigned* input, __gm__ unsigned* output)
{
#if defined(__NPU_ARCH__)
    auto* ub = asc::te::make_mem_ptr<asc::te::location::ub, unsigned>(0).get();
    asc::std::span src(input, 4);
    asc::std::span tile(ub, 4);
    asc::std::span dst(output, 4);
    for (unsigned i = 0; i < 4; ++i) {
        tile[i] = src[3 - i];
    }
    for (unsigned i = 0; i < 4; ++i) {
        dst[i] = tile[i];
    }
#endif
}
```

Input `{10,20,30,40}` produces `{40,30,20,10}`. In AIV control code `src` and `tile` retain their distinct address spaces.

### Deduction from generic pointers in SIMT

Launch one block of 32 threads to double an unsigned integer tile. Each thread processes one element through its corresponding slot in UB.

```cpp
#include <asc/std/span>
#include <simt_api/asc_simt.h>

extern "C" __global__ void scale_tile(const unsigned* input, unsigned* output)
{
    __ubuf__ unsigned local[32];
    asc::std::span src(input, 32);
    asc::std::span dst(output, 32);
    asc::std::span tile(local + 0, 32);
    const unsigned lane = threadIdx.x;
    tile[lane] = src[lane] * 2;
    dst[lane] = tile[lane];
}
```

Input `{1,2,3,...}` gives `{2,4,6,...}`. In pure SIMT, GM and UB pointers may deduce the same span type. Query the actual location with `asc::is_gm_address` or `asc::is_ub_address` when needed.

## Example

### SIMD programming

Extract odd-numbered rows from 2 × count rows of eight unsigned values each. Each core constructs a fixed GM view from two pointers and a UB view from a pointer and count. The two asc_copy calls move the data. With input rows 0…7, 8…15, 16…23, 24…31, two cores output 8…15 and 24…31.

Launch one vector core per output row and set count to the number of output rows. Use separate, 32-byte-aligned GM input and output buffers.

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_odd_rows(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    __gm__ unsigned* first = input + (2 * row + 1) * 8;
    asc::std::span<__gm__ unsigned, 8> src(first, first + 8);
    __ubuf__ unsigned staging[8];
    asc::std::span<__ubuf__ unsigned, 8> buffer(staging, 8);
    asc_copy_gm2ub(buffer.data(), src.data(), buffer.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, buffer.data(), buffer.size_bytes());
    asc_sync();
}
```

### SIMT programming

Each thread normalizes an interval. It loads its two endpoints into a private array and deduces a writable fixed span. If needed, it swaps the endpoints through that view, then writes them out through a read-only dynamic view of the same storage. Intervals (8, 2) and (3, 5) produce (2, 8) and (3, 5).

Use a one-dimensional grid with at least `count` threads. Allocate separate input and output buffers large enough for all records.

```cpp
#include <asc/std/span>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void normalize_intervals(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 2> endpoints{{input[2 * i], input[2 * i + 1]}};
    asc::std::span bounds(endpoints);
    asc::std::span<const unsigned> read(bounds);
    if (bounds.front() > bounds.back()) {
        asc::std::swap(bounds.front(), bounds.back());
    }
    output[2 * i] = read.front();
    output[2 * i + 1] = read.back();
}
```

### Construction and extent

The types below belong to `asc::std`. Let `raw` be an `int[4]`, `p` a pointer to its first element and `a` an `array<int, 4>`.

| Source | Construction | Result |
| --- | --- | --- |
| Built-in array | `asc::std::span fixed(raw)` | Deduces `span<int, 4>`. |
| array or a const reference to it | `asc::std::span view(a)` | A mutable array yields a mutable view. A const array yields a read-only view. |
| First pointer and count | `asc::std::span view(p, 4)` | A runtime count gives dynamic extent. A count of type `asc::std::integral_constant<asc::std::size_t, 4>` gives fixed extent. |
| Iterator and sentinel | `asc::std::span view(p, p + 4)` | A compatible sized sentinel is also accepted. When a fixed extent is explicit, the distance must equal the extent. |
| Contiguous range | `asc::std::span view(range)` | A range meeting this page's constraints gives dynamic extent. |
| Another span | `asc::std::span<const int> read(fixed)` | Both views refer to the same storage. Conversion may add const. For a dynamic-to-fixed conversion, the actual size must match. |
| Default construction | `asc::std::span<int> empty;`, `asc::std::span<int, 0> zero;` | Both views are empty. |

## Related APIs

- [API list for this header](asc_std_span.md)

[Complete usage example](../../../../../../examples/standard/span_subrange/README_en.md).
