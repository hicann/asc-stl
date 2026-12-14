# asc::std::wctrans_t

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

Header: `<asc/std/cwctype>`.

`asc::std::wctrans_t` stores a wide-character mapping descriptor returned by wctrans.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Declaration

The host uses the type from its standard library.

```cpp
namespace asc::std {
using wctrans_t = ::std::wctrans_t;
}
```

Device code uses `unsigned int`.

```cpp
namespace asc::std {
using wctrans_t = unsigned int;
}
```

## Constraints

Store the descriptor returned by `wctrans`. Check for a successful lookup before using it with `towctrans` in the same environment and locale. Its system-library type on the host need not be an integer.

## Example

### SIMT · Reuse a transform for two-unit prefixes

Share a single uppercase transform between the two code units of each output prefix. One thread per record maps `[97,122,946,98]` to `[65,90,946,66]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void uppercase_prefix(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::wctrans_t upper = asc::std::wctrans("toupper");
    for (unsigned j = 0; j < 2; ++j) {
        output[2 * i + j] = static_cast<int>(asc::std::towctrans(input[2 * i + j], upper));
    }
}
```

## Related APIs

- [API list for this header](asc_std_cwctype.md)
