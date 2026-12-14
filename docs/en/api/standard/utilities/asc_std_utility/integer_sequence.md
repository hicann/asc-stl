# asc::std::integer_sequence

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

`asc::std::integer_sequence` holds a compile-time integer sequence in a type.

Standard semantics reference: [cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility).

## Declaration

```cpp
namespace asc::std {
template<class T, T ...Index> struct integer_sequence;
} // namespace asc::std
```

## Constraints

- Provides the complete standard form.

## Example

### SIMT · Sum samples at compile-time channel indices

Use an index sequence to select only channels zero and two. One thread handles each record. Input `[[2,3,5],[1,4,7]]` gives `[[7],[8]]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

template<int... J>
CANN_ASC_STL_API int sum_integer_sequence(const int* row, asc::std::integer_sequence<int, J...>)
{
    return (0 + ... + row[J]);
}

__global__ void tile_utility_integer_sequence(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 3 * i;
    const auto selection = asc::std::integer_sequence<int, 0, 2>{};
    output[i] = sum_integer_sequence(row, selection);
}
```

## Related APIs

- [API list for this header](asc_std_utility.md)
