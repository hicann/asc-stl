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

Run on one AI Core with room for eight `int` values at `out` in global memory. The two Boolean conditions write 1 and 0. The unsigned integers 5 and 3 are unequal. Their bitwise AND, OR and XOR give 1, 7 and 6. Complementing 5 and keeping the low three bits gives 2. The compound assignments change mask from 5 to 1, then to 5 and finally to 4. Expected output: `[1, 0, 1, 1, 7, 6, 2, 4]`.

```cpp
#include <asc/std/ciso646>

extern "C" __global__ __vector__ void example_ciso646_asc_std_ciso646(__gm__ int* out)
{
    const bool ready = true;
    const bool empty = false;
    out[0] = ready and not empty;
    out[1] = empty or not ready;
    const unsigned a = 5u;
    const unsigned b = 3u;
    out[2] = a not_eq b;
    out[3] = static_cast<int>(a bitand b);
    out[4] = static_cast<int>(a bitor b);
    out[5] = static_cast<int>(a xor b);
    out[6] = static_cast<int>((compl a) bitand 7u);
    unsigned mask = a;
    mask and_eq b;
    mask or_eq 4u;
    mask xor_eq 1u;
    out[7] = static_cast<int>(mask);
}
```

## Related APIs

[Language support headers](../language_support.md)
