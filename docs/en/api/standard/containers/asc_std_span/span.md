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

## Declaration

```cpp
namespace asc::std {
template<class T, size_t Extent = dynamic_extent> class span;
} // namespace asc::std
```

## Constraints

- Both C++17 and C++20 support construction from a pointer or contiguous iterator plus a count, a contiguous iterator plus a sized sentinel, an array, another compatible span, and a contiguous sized range.
- The element reference of the iterator or range must be convertible to the element type corresponding to `T`; when constructing a writable span, the `const` of elements must not be removed, and derived-class elements must not be converted to base-class elements in array fashion.
- A non-borrowed range must be an lvalue, or the span's element type must be `const`. A span does not own the data; the original elements must remain valid for the whole duration of access.
- A fixed extent must match the input count. Arrays and fixed spans whose static extent does not match do not participate in construction; dynamic counts and range counts are guaranteed correct by the caller.
- A second argument convertible to a count is treated as the count; a heterogeneous sentinel must support two-way distance operations with the iterator.
- In AI Core SIMD programming, element pointers or ranges must be representable as standard plain pointers; this interface does not add GM/UB address-space pointer conversion.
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
| `span(const span<U,N>& other)` | Element types must be array-pointer compatible. When converting from dynamic to fixed extent the caller ensures matching counts. |
| `span(Range&& range)` | A sized contiguous range. The fixed view has an explicit range constructor. A temporary non-borrowed range requires read-only elements and storage that survives access. |

## Example

For a single-core launch, `out` must hold at least 18 `int` values. Construct a view over four ints from an array reference, a pointer and count, two pointers, a pointer and custom sentinel, or a contiguous range. Mutable and const array wrappers preserve element access permissions. Fixed and dynamic spans share storage, so readonly[1] reads 6 after a write through fixed. The first, last and subspan calls take template or runtime bounds. At offset 4 only an empty suffix is valid. The backing array must outlive access through its views. The thirteenth output also checks a dynamic view of a built-in array and a read-only fixed view constructed from a mutable fixed view. Expected output: `[6, 1, 1, 12, 30, 30, 1, 12, 14, 13, 4, 1, 1, 12, 1, 1, 1, 13]`.

```cpp
#include <asc/std/span>
#include <asc/std/array>
#include <asc/std/ranges>

namespace s = asc::std;

struct stop {
    int* p;
    friend CANN_ASC_STL_API bool operator==(int* it, stop s) { return it == s.p; }
    friend CANN_ASC_STL_API bool operator==(stop s, int* it) { return it == s.p; }
    friend CANN_ASC_STL_API bool operator!=(int* it, stop s) { return !(it == s); }
    friend CANN_ASC_STL_API bool operator!=(stop s, int* it) { return !(s == it); }
    friend CANN_ASC_STL_API s::ptrdiff_t operator-(stop s, int* it) { return s.p - it; }
    friend CANN_ASC_STL_API s::ptrdiff_t operator-(int* it, stop s) { return it - s.p; }
};

extern "C" __global__ __vector__ void example_span_span(__gm__ int* out)
{
    int raw[] = {3, 5, 7, 9};
    s::array<int, 4> box{{11, 13, 17, 19}};
    const auto& read = box;
    s::span fixed(raw);
    s::span<int> dynamic_array(raw);
    s::span<const int, 4> const_fixed(fixed);
    s::span<int> dynamic = fixed;
    s::span<const int, 4> readonly(dynamic);
    s::span counted(raw + 0, s::integral_constant<s::size_t, 4>{});
    s::span<int> from_count(raw + 0, 4);
    s::span<int, 4> fixed_pair(raw + 0, raw + 4);
    s::span pair(raw + 0, raw + 4);
    s::span from_box(box);
    s::span from_const_box(read);
    s::span<int> dyn_box(box);
    s::span<const int> dyn_const_box(read);
    s::ranges::subrange<int*> range(raw + 0, raw + 4);
    s::span range_view(range);
    s::span<int, 4> fixed_range(range);
    s::span<int, 4> fixed_stop(raw + 0, stop{raw + 4});
    s::span<int> dynamic_stop(raw + 0, stop{raw + 4});
    s::span<int, 0> zero;
    s::span<int> empty;
    fixed[1] = 6;
    out[0] = readonly[1];
    out[1] = decltype(fixed)::extent == 4 && decltype(counted)::extent == 4;
    out[2] = decltype(pair)::extent == s::dynamic_extent && range_view.size() == 4;
    out[3] = fixed_pair.front() + from_count.back();
    out[4] = from_box.front() + from_const_box.back();
    out[5] = dyn_box.front() + dyn_const_box.back();
    out[6] = fixed_range.data() == raw && fixed_stop.end() == raw + 4 && dynamic_stop.size() == 4;
    out[7] = fixed.first<2>().back() + dynamic.first(2).back();
    out[8] = dynamic.last<2>().front() + fixed.last(2).front();
    out[9] = fixed.subspan<1, 2>().back() + dynamic.subspan(1, 2).front();
    out[10] = dynamic.subspan<2>().size() + fixed.subspan(2).size();
    out[11] = fixed.subspan<4>().empty() && dynamic.subspan(4, 0).empty();
    out[12] = zero.empty() && empty.empty() && dynamic_array.size() == 4 && const_fixed.data() == raw;
    out[13] = *fixed.rbegin() + *dynamic.begin();
    out[14] = fixed.rend().base() == raw && dynamic.size_bytes() == sizeof(raw);
    out[15] = dynamic.first<0>().empty() && fixed.first(0).empty();
    out[16] = fixed.last<0>().empty() && dynamic.last(0).empty();
    out[17] = dynamic.subspan<1, 2>()[0] + fixed.subspan(1, 2)[1];
}
```

## Related APIs

- [API list for this header](asc_std_span.md)

[Complete usage example](../../../../../../examples/standard/span_subrange/README_en.md).
