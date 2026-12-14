# asc::std::ranges::take_while_view::pred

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

`asc::std::ranges::take_while_view::pred` returns the predicate object stored in the current view.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

Member of: [`asc::std::ranges::take_while_view`](ranges_take_while_view.md).

```cpp
// Excerpt of the declaration inside asc::std::ranges::take_while_view; template parameters and other members are provided by the enclosing class.
[[nodiscard]] constexpr const Pred& pred() const;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `const Pred &` | Returns the predicate object stored in the current view. |

## Constraints

- Element access and iteration of the view do not allocate additional storage; the lifetime of the underlying range must cover all uses of the borrowing views.

## Example

### SIMT programming: Read a zero-terminated sample prefix

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Count values in the original row satisfying the predicate stored by the view. Input [2,0,−4,3] with valid length three yields 2.

```cpp
#include <asc/std/ranges>

namespace row_take_while_view_pred {
struct Operation {
    CANN_ASC_STL_API bool operator()(int value) const { return value != 0; }
};

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row row(data, data + length);
    Operation operation{};
    asc::std::ranges::take_while_view<Row, Operation> view(row, operation);
    int marked = 0;
    for (unsigned i = 0; i < length; ++i) {
        marked += view.pred()(data[i]) ? 1 : 0;
    }
    return marked;
}
}

__global__ void process_take_while_view_pred(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_take_while_view_pred::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [`asc::std::ranges::take_while_view`](ranges_take_while_view.md)
- [API list for this header](asc_std_ranges.md)
