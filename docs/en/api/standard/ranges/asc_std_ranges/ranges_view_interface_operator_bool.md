# asc::std::ranges::view_interface::operator bool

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

Header: `<asc/std/ranges>`.

`asc::std::ranges::view_interface::operator bool` is provided by `<asc/std/ranges>`; it is the explicit boolean conversion of the view interface, which determines whether the range is empty through the empty-check customization point object. The interface follows the semantics of the corresponding C++ standard facility; the language modes and call sites of ASC-STL are governed by the declaration on this page.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

Member of: [`view_interface<Derived>`](ranges_view_interface.md). The following is a declaration summary with SFINAE selection parameters omitted; the two forms participate when ranges::empty is valid for Derived& and const Derived&, respectively.

```cpp
template<class Derived2 = Derived>
constexpr explicit operator bool();

template<class Derived2 = Derived>
constexpr explicit operator bool() const;
```

## Parameters

No function parameters; Derived2 defaults to Derived and is used to defer the empty query of the corresponding const form.

## Return Value

Returns true when non-empty and false when empty; the conversion is explicit and can be used in an if condition or an explicit `static_cast<bool>`.

## Constraints

- The ranges::empty query of the corresponding const form must be valid; this conversion only checks emptiness and does not take ownership of the elements.

## Example

### SIMT programming: Provide a view interface for borrowed sample windows

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Return the first sample in the selected view, or zero for an empty view. Input [2,0,−4,3] with valid length three yields 2.

```cpp
#include <asc/std/ranges>

namespace row_view_interface_operator_bool {
struct Row : asc::std::ranges::view_interface<Row> {
    int* start;
    int* finish;
    CANN_ASC_STL_API Row(int* a, int* b) : start(a), finish(b) {}
    CANN_ASC_STL_API int* begin() const { return start; }
    CANN_ASC_STL_API int* end() const { return finish; }
};

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    Row view(data, data + length);
    return static_cast<bool>(view) ? view.front() : 0;
}
}

__global__ void process_view_interface_operator_bool(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_view_interface_operator_bool::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
