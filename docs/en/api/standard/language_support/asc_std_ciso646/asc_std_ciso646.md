# Header asc/std/ciso646

## Product Support

The kernel example on this page targets Ascend 950PR.

## Description

This compatibility header can be included in C++17 and C++20. The eleven alternative operator spellings below are built into C++ and can be used directly in a kernel.

## Usage

```cpp
#include <asc/std/ciso646>
```

## Constraints

The logical operators `and`, `or` and `not` spell `&&`, `||` and `!`. The comparison `not_eq` spells `!=`. The bitwise operators `bitand`, `bitor`, `xor` and `compl` spell `&`, `|`, `^` and `~`; the compound assignments `and_eq`, `or_eq` and `xor_eq` spell `&=`, `|=` and `^=`.

## Example

### SIMT · Select valid tiles that are ready

Each thread checks a task word. Bit 0 means ready and bit 1 means cancelled. Higher bits may carry unrelated flags. `[0, 1, 3, 5]` produces the dispatch mask `[0, 1, 0, 1]`. Cover `count` items with a one-dimensional grid and allocate one integer per output. `bitand`, `and` and `not` are C++ operator spellings.

```cpp
#include <asc/std/ciso646>
#include <asc/std/cstddef>

__global__ void select_ready_tiles(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned flags = static_cast<unsigned>(input[i]);
    const bool ready = (flags bitand 1u) not_eq 0;
    const bool cancelled = (flags bitand 2u) not_eq 0;
    output[i] = ready and not cancelled;
}
```

## Related APIs

[Language support headers](../language_support.md)
