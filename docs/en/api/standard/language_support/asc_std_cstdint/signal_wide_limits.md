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

### SIMT programming: Check diagnostic field ranges

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Classify 64-bit values before exporting device diagnostic records. Bits 0, 1 and 2 indicate that the value fits the target ranges of `sig_atomic_t`, `wchar_t` and `wint_t`, respectively. All six bounds fit `int64_t` on 950PR. `[-1,0,2147483647,4294967295,4294967296]` produces `[3,7,7,4,0]`. This tests field ranges. Character encoding, end-of-input sentinels and signal handling have separate semantics.

```cpp
#include <asc/std/cstdint>

__global__ void mark_exportable_fields(const asc::std::int64_t* values, asc::std::uint8_t* fields, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto value = values[i];
    const bool status = value >= SIG_ATOMIC_MIN && value <= SIG_ATOMIC_MAX;
    const bool wide_char = value >= WCHAR_MIN && value <= WCHAR_MAX;
    const bool wide_io = value >= static_cast<asc::std::int64_t>(WINT_MIN)
                      && value <= static_cast<asc::std::int64_t>(WINT_MAX);
    fields[i] = static_cast<asc::std::uint8_t>(status | (wide_char << 1) | (wide_io << 2));
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
