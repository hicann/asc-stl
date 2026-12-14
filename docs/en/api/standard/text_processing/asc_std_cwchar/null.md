# NULL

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

`NULL` denotes the null pointer constant.

This interface is available on Host (full interface) and Device (C locale related interfaces).

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Declaration

The Host definition comes from the system standard library and its exact expansion is implementation-dependent; do not rely on its exact macro text. The following is only the fallback adopted on Device when it is not predefined.

```cpp
#define NULL nullptr
```

## Constraints

- The Host behavior follows the interface of the same name provided by the system `<cwchar>`; character conversion and collation are affected by the current C locale.
- Type widths, value ranges, and sentinel values are determined by the compilation target; do not assume they are the same as on another platform.

## Example

### SIMT · Mark records containing an optional separator

Each record holds two characters. Terminate them locally and search for a colon. Compare the returned pointer with NULL to produce a presence flag. [65,58,65,66] yields [1,0].

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void find_optional_marker(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const wchar_t key[] = {static_cast<wchar_t>(input[2 * i]), static_cast<wchar_t>(input[2 * i + 1]), 0};
    const wchar_t* marker = asc::std::wcschr(key, L':');
    output[i] = marker != NULL;
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
