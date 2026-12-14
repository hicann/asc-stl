# WCHAR_MIN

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

Header: `<asc/std/cwchar>`.

`WCHAR_MIN` gives the minimum value of the wide character type.

This interface is available on Host (full interface) and Device (C locale related interfaces).

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Declaration

The Host macro definition is provided by the system `<cwchar>`. Device adopts the following fallback only when the toolchain does not predefine the corresponding macro.

```cpp
#ifndef WCHAR_MIN
#if defined(__WCHAR_UNSIGNED__)
#define WCHAR_MIN 0
#else
#define WCHAR_MIN (-__WCHAR_MAX__ - 1)
#endif
#endif
```

## Constraints

- The Host behavior follows the interface of the same name provided by the system `<cwchar>`; character conversion and collation are affected by the current C locale.
- Type widths, value ranges, and sentinel values are determined by the compilation target; do not assume they are the same as on another platform.

## Example

### SIMT · Check whether a wide ordinal can be decremented

Compare a signed target wide-character ordinal to its lower limit before permitting a decrement. Use a one-dimensional grid, one thread per record. `[-2147483648,-1,0]` gives `[0,1,1]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void can_decrement_code(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto symbol = static_cast<wchar_t>(input[i]);
    output[i] = symbol > WCHAR_MIN;
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
