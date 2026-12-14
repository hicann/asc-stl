# asc::std::ranges::in_fun_result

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

Header: `<asc/std/algorithm>`.

`asc::std::ranges::in_fun_result<Iter, Func>` holds the algorithm's end iterator `in` and the function object after execution `fun`, available since C++17.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Declaration

### Prototype 1

```cpp
namespace asc::std::ranges {
template <class Iter, class Func>
struct in_fun_result;
}  // namespace asc::std::ranges
```

## Constraints

- Follows the types and preconditions corresponding to this interface declaration.
- The caller must ensure that argument values, object lifetimes, address spaces, and availability are valid.

## Example

### SIMT · Read the consumed channel count and accumulator

Accumulate the processed channels in a function object. Read both the input end and the returned accumulator. Use one thread per row in a one-dimensional grid. Input rows `[4, 0, 2, 4], [1, 3, 2, 1]` produce `[4, 10], [4, 7]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void consume_in_fun_result(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4] = {row[0], row[1], row[2], row[3]};
    struct Sum {
        int total = 0;
        CANN_ASC_STL_API void operator()(int x) { total += x; }
    };
    const asc::std::ranges::in_fun_result<int*, Sum> reduced =
        asc::std::ranges::for_each(values, Sum{});
    output[2 * i] = static_cast<int>(reduced.in - values);
    output[2 * i + 1] = reduced.fun.total;
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
