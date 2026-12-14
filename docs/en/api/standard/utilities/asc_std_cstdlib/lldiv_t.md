# asc::std::lldiv_t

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

`asc::std::lldiv_t` stores the quotient and remainder of `long long` division.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Declaration

```cpp
namespace asc::std {
struct lldiv_t {
    long long quot;
    long long rem;
};
} // namespace asc::std
```

## Constraints

The declaration shows the members when the library supplies its own result structure. A hosted configuration can import the system type. Access both fields by name so the example works with either layout.

## Example

### SIMT · Locate the checkpoint interval of a step

Training steps start at `2^32`, with a checkpoint every 64 steps. Save the interval and steps since the previous checkpoint from `lldiv_t`. Each thread handles one record in a one-dimensional grid. Input `[0, 63, 64, 130]` produces consecutive output words `[67108864, 0, 67108864, 63, 67108865, 0, 67108866, 2]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void split_checkpoints(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long long position = (1LL << 32) + input[i];
    const asc::std::lldiv_t location = asc::std::lldiv(position, 64LL);
    output[2 * i] = static_cast<int>(location.quot);
    output[2 * i + 1] = static_cast<int>(location.rem);
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
