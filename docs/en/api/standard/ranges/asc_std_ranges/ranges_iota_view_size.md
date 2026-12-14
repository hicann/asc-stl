# asc::std::ranges::iota_view::size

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

`asc::std::ranges::iota_view::size` returns the number of elements contained in the current object.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

Member of: [`iota_view`](ranges_iota_view.md). The following is a declaration summary listed by participation conditions; template defaults used for calls are kept, and implementation-selection parameters used only for SFINAE are omitted. When a private return type is involved, it is summarized as auto; this does not promise the type can be named directly.

### Prototype 1

```cpp
template<class Bound2 = Bound>
[[nodiscard]] constexpr auto size() const noexcept;
```

Participation condition: `((same_as<Value, Bound2> || (is_integral_v<Value> && is_integral_v<Bound2>) || sized_sentinel_for<Bound2, Value>))`.

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Bound2` | The owning type or kind used to defer member checks, with the default value shown in the prototype; ordinary calls do not need to specify it explicitly. |

No function parameters.

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `auto` | Returns the number of elements in the current range; the exact integer type of auto is determined by the corresponding size computation and can be queried through decltype(object.size()). |

## Constraints

- The participation condition of each form is shown in the prototype; no-argument queries are generally called directly without specifying a template selection type.

## Example

### SIMT programming: Generate row indices for a first moment

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -10.

```cpp
#include <asc/std/ranges>

namespace row_iota_view_size {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::iota_view<int, int> view(0, static_cast<int>(length));
    const auto count = view.size();
    int result = 0;
    for (unsigned i = 0; i < count; ++i) {
        result += static_cast<int>(i + 1) * data[i];
    }
    return result;
}
}

__global__ void process_iota_view_size(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_iota_view_size::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [`asc::std::ranges::iota_view`](ranges_iota_view.md)
- [API list for this header](asc_std_ranges.md)
