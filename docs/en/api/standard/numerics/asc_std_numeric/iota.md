# asc::std::iota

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

Header: `<asc/std/numeric>`.

`asc::std::iota` fills a range with consecutive values starting from the given starting value.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

```cpp
namespace asc::std {
template<class ForwardIterator, class T> constexpr void iota(ForwardIterator first, ForwardIterator last, T value_);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ForwardIterator` | The iterator type of the range to fill; must support writing the pointed-to elements and traversing forward. |
| `T` | The type of the starting fill value; after increment it must be assignable to the range elements, and the two types may differ; must support ++ increment. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator of the range to fill. |
| `last` | Input | The past-the-end iterator of the range to fill, exclusive. |
| `value_` | Input | The starting fill value; after being written to the first element, it is incremented once for each advance and written to subsequent elements. |

## Return Value

No return value.

## Constraints

- `[first, last)` must be a valid writable forward iterator range.
- After assigning the current `value` to an element, `++value` is executed; the type must support assignment and pre-increment, and the required increment operations must be valid.

## Example

For a single-core launch, `out` must hold at least 6 `int` values. Two int pointers delimit three writable positions. The first gets −1 and the value increases by one for each subsequent position. The function returns void and writes the sequence into the array. An empty range leaves 7 untouched. A short initial value can also supply consecutive values to int output elements. Expected output in order: `[-1, 0, 1, 7, -3, -2]`.

```cpp
#include <asc/std/numeric>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_iota(__gm__ int* out)
{
    int values[3] = {};
    s::iota(values, values + 3, -1);
    for (int i = 0; i < 3; ++i) {
        out[i] = values[i];
    }
    int untouched = 7;
    s::iota(&untouched, &untouched, 100);
    out[3] = untouched;
    int values2[2]{};
    s::iota(values2, values2 + 2, static_cast<short>(-3));
    out[4] = values2[0];
    out[5] = values2[1];
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
