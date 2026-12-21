# asc::std::ranges::repeat_view::iterator::`operator-`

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

`repeat_view::iterator::operator-`: subtraction of an iterator and a difference.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

The owning iterator type is obtained through `decltype(view.begin())`; the declaration summary below uses iterator and difference_type in its in-class context. Those marked friend are hidden friends, invoked with operator expressions.

### Prototype 1

```cpp
friend constexpr iterator operator-(iterator iter, difference_type value);
```

### Prototype 2

```cpp
friend constexpr difference_type operator-(iterator left, iterator right);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `iter` | Input | The source iterator. |
| `value` | Input | The signed position distance; a negative value means moving forward. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left iterator in the same repetition sequence. |
| `right` | Input | The right iterator in the same repetition sequence. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `iterator` | Returns a new iterator offset backward by value. |
| Prototype 2 | `difference_type` | Returns the signed distance of the left position minus the right position. |

## Constraints

- An iterator into a bounded repeat view must not move before the beginning. Library assertions check this lower bound before changing the position, including for unsigned bounds.
- The iterators must be associated with the same repetition sequence; all arithmetic results must be representable by difference_type and the actual position type.
- The position of a bounded sequence must not move before 0; when accessing, it must also be before the end position. Decrement must not move past the start of the sequence.
- The iterator stores a pointer to the repeated value in the view; the view and the stored value must cover the iterator's period of use.

## Example

### SIMT programming: Broadcast a gain across a valid row width

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Locate a valid broadcast position with the iterator, returning zero for an empty block. Input [2,0,−4,3] with valid length three yields 2.

```cpp
#include <asc/std/ranges>

namespace row_repeat_view_iterator_operator_minus {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::repeat_view<int, int> view(data[0], static_cast<int>(length));
    if (view.begin() == view.end()) {
        return 0;
    }
    auto current = view.begin();
    const auto finish = view.end();
    const auto last = finish - 1;
    return *last;
}
}

__global__ void process_repeat_view_iterator_operator_minus(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_repeat_view_iterator_operator_minus::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
