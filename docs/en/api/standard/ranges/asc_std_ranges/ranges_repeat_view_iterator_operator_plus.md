# asc::std::ranges::repeat_view::iterator::`operator+`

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

`repeat_view::iterator::operator+`: addition of a difference and an iterator (symmetric form).

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

The owning iterator type is obtained through `decltype(view.begin())`; the declaration summary below uses iterator and difference_type in its in-class context. Those marked friend are hidden friends, invoked with operator expressions.

### Prototype 1

```cpp
friend constexpr iterator operator+(iterator iter, difference_type value);
```

### Prototype 2

```cpp
friend constexpr iterator operator+(difference_type value, iterator iter);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `iter` | Input | The source iterator, taken by value. |
| `value` | Input | The signed position distance; a negative value means moving in the opposite direction. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The signed position distance. |
| `iter` | Input | The source iterator, taken by value. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `iterator` | Returns the iterator offset forward by value, without changing the original iterator passed in. |
| Prototype 2 | `iterator` | The symmetric distance-plus-iterator form. |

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

namespace row_repeat_view_iterator_operator_plus {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::repeat_view<int, int> view(data[0], static_cast<int>(length));
    if (view.begin() == view.end()) {
        return 0;
    }
    auto current = view.begin();
    const auto finish = view.end();
    current = current + (length - 1);
    return *current;
}
}

__global__ void process_repeat_view_iterator_operator_plus(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_repeat_view_iterator_operator_plus::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
