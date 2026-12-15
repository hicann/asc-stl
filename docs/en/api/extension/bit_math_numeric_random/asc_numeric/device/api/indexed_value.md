# `asc::indexed_value`

## Product support

C++17 / C++20.

## Description

Store a reduction result and its index along the reduced axis.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
struct indexed_value { T value; asc::std::size_t index; };
```

## Constraints

Reductions write to a rank-one view. A scan preserves the input shape. `argmin` and `argmax` write either an index or an `indexed_value<T>` pair, selecting the first occurrence on ties.

## Example

Process a tile already staged in UB from the AIV control side.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ asc::indexed_value<float>* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    return asc::argmax<float>(dst, src, 0, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/indexed_value.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)

## Members

- [`value`](indexed_value_value.md)
- [`index`](indexed_value_index.md)
