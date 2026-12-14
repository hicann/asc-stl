# asc::std::ranges::dangling::dangling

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

`asc::std::ranges::dangling::dangling` initializes a `dangling` object with the construction forms listed on this page.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

### Prototype 1

```cpp
constexpr dangling();
```

### Prototype 2

```cpp
template<class ...Args> constexpr dangling(Args&&... args) noexcept;
```

## Parameters

### Parameters of Prototype 1

No parameters.

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Args` | The list of argument types passed to the constructor or callable object. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `args` | Input/Output | The list of arguments forwarded to object construction or a function call. |

## Return Value

No return value.

## Constraints

- Supports arrays and user-defined ranges; does not support initializer_list expressions formed only of braces.

## Example

### SIMT programming: Retain valid iterators into borrowed storage

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Return the first positive sample, or zero for an empty row or a miss. Input [2,0,−4,3] with valid length three yields 2.

```cpp
#include <asc/std/ranges>
#include <asc/std/algorithm>
#include <asc/std/type_traits>
#include <asc/std/array>

namespace row_dangling_dangling {
struct Positive { CANN_ASC_STL_API bool operator()(int v) const { return v > 0; } };

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    using Temporary = asc::std::array<int, 2>;
    using Miss = decltype(asc::std::ranges::find_if(Temporary{}, Positive{}));
    static_assert(asc::std::is_same_v<Miss, asc::std::ranges::dangling>);
    const auto found = asc::std::ranges::find_if(view, Positive{});
    [[maybe_unused]] const asc::std::ranges::dangling unavailable(found);
    return found == view.end() ? 0 : *found;
}
}

__global__ void process_dangling_dangling(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_dangling_dangling::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
