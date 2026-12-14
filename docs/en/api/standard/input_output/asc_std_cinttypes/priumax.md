# PRIuMAX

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

Include `<asc/std/cinttypes>`.

`PRIuMAX` supplies the decimal output format for an `uintmax_t` argument to `printf`. Concatenating it with `"%"` gives `%lu` on 950PR.

## Declaration

The header supplies this fallback on the target LP64 configuration if no prior definition exists.

```cpp
#ifndef PRIuMAX
#define PRIuMAX "lu"
#endif
```


## Constraints

On the 950PR Host and in both device modes, `asc::std::uintmax_t` is an eight-byte `unsigned long`. The header therefore supplies the string literal `"lu"`. Put `"%"` immediately before the macro to form `%lu`. If a previously included system header defines `PRIuMAX`, its definition is retained.

## Example

### SIMD programming: trace an unsigned byte offset

To debug a tensor layout, use one vector core to print a selected row's byte offset from its control code. The row and pitch are unsigned 32-bit inputs. Widen before multiplication, then use `PRIuMAX` after the percent sign so device `printf` prints the complete `uintmax_t` value.

Enable device debug output and launch one core. With row 65537 and pitch 65536 bytes, the message body is `row_offset=4295032832`.

```cpp
#include <asc/std/cinttypes>
#include "utils/debug/asc_printf.h"

__global__ __vector__ void trace_row_pitch(unsigned row, unsigned row_stride_bytes)
{
    const asc::std::uintmax_t offset = static_cast<asc::std::uintmax_t>(row) * row_stride_bytes;
    printf("row_offset=%" PRIuMAX "\n", offset);
}
```

## Related APIs

- [Generate a table of 64-bit row offsets with SIMT threads.](uintmax_t.md)
- [API list for this header](asc_std_cinttypes.md)
