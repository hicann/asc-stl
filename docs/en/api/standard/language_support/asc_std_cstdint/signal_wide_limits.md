# Signal and wide-character integer limits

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

Include `<asc/std/cstdint>`.

The three pairs give the limits of sig_atomic_t, wchar_t and wint_t. wchar_t stores a wide character unit. wint_t can represent wide character values and the wide I/O end-of-file marker.

## Declaration

All six are object-like integral macros. Reading them requires neither installing a signal handler nor performing I/O.

`SIG_ATOMIC_MIN`, `SIG_ATOMIC_MAX`, `WCHAR_MIN`, `WCHAR_MAX`, `WINT_MIN`, `WINT_MAX`

## Constraints

Interpret these values using the compilation target’s integer model. They describe type limits. Device facilities for signals and I/O have their own API requirements.

## Example

The kernel writes 6 integers to `out` in global memory. On this 950PR target the sig_atomic_t bounds are −2147483648 and 2147483647. The wint_t bounds are 0 and 4294967295. The middle two checks use numeric_limits<wchar_t>. All six comparisons are true. Expected output is `[1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cstdint_signal_wide_limits(__gm__ int* out)
{
    out[0] = SIG_ATOMIC_MIN == (-2147483647 - 1);
    out[1] = SIG_ATOMIC_MAX == 2147483647;
    out[2] = WCHAR_MIN == asc::std::numeric_limits<wchar_t>::lowest();
    out[3] = WCHAR_MAX == asc::std::numeric_limits<wchar_t>::max();
    out[4] = WINT_MIN == 0;
    out[5] = WINT_MAX == 4294967295U;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
