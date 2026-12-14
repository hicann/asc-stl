# asc::std::pair::second_type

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

`asc::std::pair::second_type` identifies the corresponding element type of the pair.

Standard semantics reference: [cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility).

## Declaration

Member of: [`asc::std::pair`](pair.md).

```cpp
// Excerpt of the declaration inside class asc::std::pair; template parameters and other members are provided by the owning class.
using second_type = T2;
```

## Constraints

- The exception specification follows the corresponding declaration; element operations used on the device side must not throw.
- The direct free comparison entries for pair are `operator==` and `operator<`; the other relational helpers are in `rel_ops`.

## Example

### SIMT · Derive the stride type from a layout descriptor

Store the nonnegative stride in second_type and emit the displacement for two rows. One thread handles each record. Input `[[0],[5]]` gives `[[0],[10]]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_pair_second_type(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Layout = asc::std::pair<int, unsigned>;
    const Layout::second_type stride = static_cast<unsigned>(raw);
    output[i] = static_cast<int>(2 * stride);
}
```

## Related APIs

- [`asc::std::pair`](pair.md)
- [API list for this header](asc_std_utility.md)
