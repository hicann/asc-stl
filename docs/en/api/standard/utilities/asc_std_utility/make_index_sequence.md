# asc::std::make_index_sequence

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

Header: `<asc/std/utility>`.

`asc::std::make_index_sequence` generates or holds an integer index sequence type at compile time.

Standard semantics reference: [cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility).

## Declaration

```cpp
namespace asc::std {
template<size_t N> using make_index_sequence = make_integer_sequence<size_t, N>;
} // namespace asc::std
```

## Constraints

- Provides the complete standard form.

## Example

### SIMT · Sum samples at compile-time channel indices

Generate indices zero, one and two from the field count and sum all channels. One thread handles each record. Input `[[2,3,5],[1,4,7]]` gives `[[10],[12]]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

template<asc::std::size_t... J>
CANN_ASC_STL_API int sum_make_index_sequence(const int* row, asc::std::index_sequence<J...>)
{
    return (0 + ... + row[J]);
}

__global__ void tile_utility_make_index_sequence(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 3 * i;
    const auto selection = asc::std::make_index_sequence<3>{};
    output[i] = sum_make_index_sequence(row, selection);
}
```

## Related APIs

- [API list for this header](asc_std_utility.md)
