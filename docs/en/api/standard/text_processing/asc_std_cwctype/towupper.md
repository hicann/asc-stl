# asc::std::towupper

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

`asc::std::towupper` converts a lowercase letter to the corresponding uppercase letter; returns the original value when there is no corresponding conversion.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
wint_t towupper(wint_t value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | A wide character expressed as `wint_t`, or the end-of-input marker `WEOF`. |

## Return Value

| Return type | Description |
| --- | --- |
| `wint_t` | Maps a–z to A–Z on device. Other inputs, including WEOF, are unchanged. |

## Constraints

Pass a wide character value as wint_t, or the sentinel WEOF. On the Host an ordinary input must be representable as wchar_t. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

### SIMT · canonicalize axis labels

Uppercase ASCII lowercase letters and preserve other code units. Each item contains 1 wide character value of type `wint_t`. Each thread processes one item under the fixed device C locale. Input code units `[110, 67, 104, 946]` yield `[78, 67, 72, 946]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void wide_canonicalize_axis_names(const asc::std::wint_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = static_cast<int>(asc::std::towupper(input[i]));
}
```

### SIMD · Select output tiles using wide axis labels

Each core processes 16 integers. Word zero holds a wide axis label and words 8 through 15 hold the payload. Fold the label to uppercase and copy only X-axis payloads to their eight-word output slots. Other slots retain their values. Align both buffers to 32 bytes and launch `count` vector cores.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_wide_axis_rows(__gm__ int* records, __gm__ int* out, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count || asc::std::towupper(records[16 * row]) != L'X') {
        return;
    }
    __ubuf__ int local[8];
    asc_copy_gm2ub(local, records + 16 * row + 8, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(out + 8 * row, local, sizeof(local));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cwctype.md)
