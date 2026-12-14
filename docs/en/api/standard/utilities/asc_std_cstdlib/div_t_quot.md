# asc::std::div_t::quot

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

Header: `<asc/std/cstdlib>`.

`asc::std::div_t::quot` stores the quotient of the integer division result.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Declaration

Member of: [`asc::std::div_t`](div_t.md).

```cpp
int quot;
```

## Constraints

Access the field by name. The quotient truncates toward zero.

## Example

### SIMT · Index three-row pooling windows

Three successive input rows share one output window. Read `quot` as the window index. Each thread handles one record in a one-dimensional grid. Input `[0, 2, 3, 8]` produces consecutive output words `[0, 0, 1, 2]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void row_groups(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int position = input[i];
    const asc::std::div_t location = asc::std::div(position, 3);
    output[i] = static_cast<int>(location.quot);
}
```

## Related APIs

- [`asc::std::div_t`](div_t.md)
- [API list for this header](asc_std_cstdlib.md)
