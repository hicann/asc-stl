# asc::std::ranges::operator|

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

`asc::std::ranges::operator|`, provided by `<asc/std/ranges>`, is the pipelined composition operation for two range adaptor closures, producing a composed closure equivalent to applying them in sequence. The interface follows the semantics of the corresponding C++ standard facility; ASC-STL's language modes and call locations are governed by the declarations on this page.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

```cpp
namespace asc::std::ranges {
template<class Closure, class OtherClosure> constexpr auto operator|(Closure&& closure, OtherClosure&& other_closure) noexcept(asc::std::is_nothrow_constructible_v<asc::std::decay_t<Closure>, Closure> && asc::std::is_nothrow_constructible_v<asc::std::decay_t<OtherClosure>, OtherClosure>);
} // namespace asc::std::ranges
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Closure` | The type of the left range adaptor closure. |
| `OtherClosure` | The type of the right range adaptor closure. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `OtherClosure` | Input | A reference to the object participating in the operation; the referenced object must remain valid during the call. |

## Return Value

| Return type | Description |
| --- | --- |
| `auto` | The view obtained by passing the range into the right closure, or the new closure obtained by composing the two closures. |

## Constraints

- Both arguments must be range adaptor closures; the composed result is still a closure, and applying it to a range is equivalent to calling left first and then right in sequence.

## Example

### SIMT programming: Compose a valid sampling window

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -8.

```cpp
#include <asc/std/ranges>

namespace row_operator_bit_or {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    auto row = asc::std::ranges::subrange<int*>(data, data + length);
    auto view = row | asc::std::ranges::views::drop(1) | asc::std::ranges::views::take(2);
    int result = 0;
    int weight = 1;
    auto it = view.begin();
    const auto stop = view.end();
    for (; it != stop; ++it) {
        result += weight++ * *it;
    }
    return result;
}
}

__global__ void process_operator_bit_or(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_operator_bit_or::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
