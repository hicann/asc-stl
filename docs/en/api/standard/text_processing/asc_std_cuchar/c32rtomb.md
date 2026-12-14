# asc::std::c32rtomb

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

Include the public header `<asc/std/cuchar>` and use `asc::std::c32rtomb` to convert one UTF code unit to multibyte output. Host uses the system conversion interface; the device side handles only ASCII and the null character.

Host semantics reference: [cppreference character conversion interface](https://en.cppreference.com/w/cpp/header/cuchar).

## Function Prototype

The declaration below applies to device code. On the host, this name refers to the system function `std::c32rtomb`.

```cpp
namespace asc::std {
size_t c32rtomb(char* output, char32_t value, mbstate_t* state) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `output` | Output | The writable destination buffer. Host requires it to hold the longest sequence of the current encoding; when non-null on the device side, it must hold at least 1 byte. When null on the device side, nothing is written, but the result is still determined by value. |
| `value` | Input | The char32_t code unit to convert. The device side accepts only 0 through 127; surrogate handling and multi-unit continuation on Host follow the system interface. |
| `state` | Input/Output | Host keeps the conversion state across calls; a null pointer uses the system internal state. The device side does not read or write this parameter. |

## Return Value

| Return type | Description |
| --- | --- |
| `asc::std::size_t` | Host: returns the number of bytes written on success; returns `size_t(-1)` and sets the error state on an encoding error. The specific continuation rules depend on this interface and the system locale. Device side: returns 1 when value is 0 through 127, otherwise returns `size_t(-1)`; it never returns an incomplete state. |

## Constraints

- The device side does not perform UTF multi-unit continuation and does not update state. Host keeps the same state object across consecutive conversions and reinitializes the state when converting a different sequence.
- Device code reports conversion failures through the return value and leaves `errno` unchanged.

## Example

### SIMT · Export code points with a validity mask

Each code point produces one byte and one flag. Input `[0, 0x7f, 0x80]` yields bytes `[0, 127, 63]` and flags `[1, 1, 0]`. Encoding the null character also writes one byte. Cover `count` records with a one-dimensional grid and use separate buffers.

```cpp
#include <asc/std/cuchar>
#include <asc/std/cstddef>

__global__ void export_label_bytes(const char32_t* units, char* labels, unsigned char* valid, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char byte = '?';
    const auto length = asc::std::c32rtomb(&byte, units[i], nullptr);
    labels[i] = byte;
    valid[i] = length == 1;
}
```

### SIMD · Build a fixed-width symbol field for a tile descriptor

Each vector core handles a row of eight 32-bit code points. The control section encodes each as a byte, replacing non-ASCII values with a question mark. It transfers a 32-byte descriptor field from UB to GM. Use contiguous input rows, a 32-byte-aligned destination of `32 × count` bytes, and launch `count` vector cores. A first row of `[65, 66, 128, 67, 68, 69, 70, 71]` produces `AB?CDEFG` followed by 24 zero bytes.

```cpp
#include <asc/std/cuchar>
#include "c_api/asc_simd.h"

__global__ __vector__ void pack_symbol_tile(__gm__ char32_t* codes, __gm__ unsigned char* fields, unsigned count)
{
    asc_init();
    const auto tile = static_cast<asc::std::size_t>(block_idx);
    if (tile >= count) {
        return;
    }
    __ubuf__ unsigned char field[32];
    for (unsigned j = 0; j < sizeof(field); ++j) {
        char byte = 0;
        if (j < 8) {
            byte = '?';
            asc::std::c32rtomb(&byte, codes[8 * tile + j], nullptr);
        }
        field[j] = static_cast<unsigned char>(byte);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(fields + 32 * tile, field, sizeof(field));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cuchar.md)
