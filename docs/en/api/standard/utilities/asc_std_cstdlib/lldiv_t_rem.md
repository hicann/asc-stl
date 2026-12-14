# asc::std::lldiv_t::rem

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

`asc::std::lldiv_t::rem` stores the remainder of the integer division result.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Declaration

Member of: [`asc::std::lldiv_t`](lldiv_t.md).

```cpp
long long rem;
```

## Constraints

Access the field by name. A nonzero remainder has the numerator’s sign.

## Example

### SIMT · Map global sequence numbers into a ring

Global sequence numbers start at `2^32`. The remainder selects one of seven ring slots. Each thread handles one record in a one-dimensional grid. Input `[0, 1, 6, 7]` produces consecutive output words `[4, 5, 3, 4]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void ring_positions(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long long position = (1LL << 32) + input[i];
    const asc::std::lldiv_t location = asc::std::lldiv(position, 7LL);
    output[i] = static_cast<int>(location.rem);
}
```

## Related APIs

- [`asc::std::lldiv_t`](lldiv_t.md)
- [API list for this header](asc_std_cstdlib.md)
