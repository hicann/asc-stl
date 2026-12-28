# asc::std::pair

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

`asc::std::pair` holds two elements of different types by position.

Standard semantics reference: [cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility).

## Declaration

### Prototype 1

```cpp
namespace asc::std {
template<class T1, class T2> struct pair;
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class, class> class pair;
} // namespace asc::std
```

## Constraints

- The exception specification follows the corresponding declaration; element operations used on the device side must not throw.
- `asc::std::pair` supports `==`, `!=`, `<`, `>`, `<=` and `>=` directly, without importing `rel_ops`.
- C++20 builds with three-way comparison and concepts also support `<=>`. If the first members are unordered, the result is unordered and the second members are not compared.

## Example

### SIMT · Store both endpoints of a half-open interval

Input endpoints are ordered. Output the interval length. One thread handles each record. Input `[[2,5],[8,8]]` gives `[[3],[0]]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_pair(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    const asc::std::pair<int, int> extent{row[0], row[1]};
    output[i] = extent.second - extent.first;
}
```

## Related APIs

- [`asc::std::operator<=>` (pair, C++20)](pair_operator_three_way.md)
- [API list for this header](asc_std_utility.md)
