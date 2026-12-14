# asc::std::ranges::single_view::single_view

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

`asc::std::ranges::single_view::single_view` initializes a `single_view` object according to the construction forms listed on this page.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

Member of: [`single_view`](ranges_single_view.md). The following lists declaration summaries per the current implementation; selection parameters used only for SFINAE are omitted, and type defaults kept for calls are preserved. Each default construction form has its own participation constraint, so it must not be assumed that all specializations are default-constructible.

### Prototype 1

```cpp
constexpr single_view();
```

Participates only when T satisfies default_initializable.

### Prototype 2

```cpp
template<class T2 = T>
constexpr explicit single_view(const T2& value) noexcept(is_nothrow_copy_constructible_v<T2>);
```

T2 must be copy-constructible, and its remove_cvref_t must not be this single_view specialization.

### Prototype 3

```cpp
constexpr explicit single_view(T&& value) noexcept(is_nothrow_move_constructible_v<T>);
```

Explicitly moves and stores the single value.

### Prototype 4

```cpp
template<class... Args>
constexpr explicit single_view(in_place_t tag, Args&&... args)
    noexcept(is_nothrow_constructible_v<T, Args...>);
```

Participates only when T is constructible from Args....

## Parameters

### Parameters of Prototype 1

No function parameters.

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T2` | The type of the value copied from, defaulting to T. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The single value copied for storage; this argument is not borrowed. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The single value moved for storage; the state of the source object follows the move rules of T. |

### Parameters of Prototype 4

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Args` | The forwarded argument type pack for in-place construction of the stored value. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `tag` | Input | The in-place construction tag in_place. |
| `args` | Input | The construction arguments forwarded to the stored T with their original value categories. |

## Return Value

No return value.

## Constraints

- Each form must satisfy the participation constraints listed in its prototype; the actually stored range or value must also satisfy the type requirements of the owning view.
- The view stores its element by value. Copying a view of the same specialization uses that specialization's copy constructor.
- Forms marked noexcept must satisfy the requirement that the actual member operations do not throw; for the exact exception specifications, see the prototypes.

## Example

### SIMT programming: Expose a one-channel bias as a range

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. The fixed-width owning or bias view reads initialized physical slots. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields 2.

```cpp
#include <asc/std/ranges>

namespace row_single_view_single_view {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::single_view<int> view(data[0]);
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

__global__ void process_single_view_single_view(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_single_view_single_view::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
