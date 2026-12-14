# EILSEQ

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

Include `<asc/std/cerrno>` to use the `EILSEQ` error code in a kernel. A character conversion encountered an invalid byte sequence.

## Declaration

The device header supplies the fixed value below. On the Host, the platform C library supplies the macro.

```cpp
#define EILSEQ 84
```

## Constraints

On the device, `EILSEQ` is the positive int constant 84. A conflicting predefined value is a compile-time error. A kernel can store the constant in a caller-owned status slot. Reading it alone has no side effect. On the Host, interpret the code using the platform’s `<cerrno>`.

## Example

### SIMT programming · decode fixed two-byte UTF-8 fields

The input contains `count` records with known boundaries, two bytes each. Each record must encode one character in U+0080 through U+07FF. Each thread checks the lead and continuation byte. For an invalid record it writes U+FFFD and `EILSEQ`. Allocate `count` elements in each output buffer and launch at least `count` threads in one dimension.

```cpp
#include <asc/std/cerrno>
#include <asc/std/cstddef>

__global__ void decode_utf8_pairs(const unsigned char* bytes, unsigned* codepoints,
                                  int* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned lead = bytes[2 * i];
    const unsigned tail = bytes[2 * i + 1];
    const bool valid = lead >= 0xc2 && lead <= 0xdf && (tail & 0xc0) == 0x80;
    codepoints[i] = valid ? ((lead & 0x1f) << 6) | (tail & 0x3f) : 0xfffd;
    status[i] = valid ? 0 : EILSEQ;
}
```

Input fields `[C2 A2]`, `[C0 AF]` and `[DF 7F]` (hex) produce `[U+00A2, U+FFFD, U+FFFD]` and status codes `[0, 84, 84]`. The last two records are an overlong encoding and an invalid continuation byte, respectively.

## Related APIs

- [API list for this header](asc_std_cerrno.md)
