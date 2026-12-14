# PRIdMAX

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

`PRIdMAX` supplies the decimal output format for an `intmax_t` argument to `printf`. Concatenating it with `"%"` gives `%ld` on 950PR.

## Declaration

The header supplies this fallback on the target LP64 configuration if no prior definition exists.

```cpp
#ifndef PRIdMAX
#define PRIdMAX "ld"
#endif
```


## Constraints

On the 950PR Host and in both device modes, `asc::std::intmax_t` is an eight-byte `long`. The header therefore supplies the string literal `"ld"`. Put `"%"` immediately before the macro to form `%ld`. If a previously included system header defines `PRIdMAX`, its definition is retained.

## Example

### SIMT programming: trace a signed source index

To debug padded sampling, each thread owns one `intmax_t` source index. Only the thread with global index `selected` prints its value, so a padding sentinel of −1 remains visible. The adjacent strings `"%" PRIdMAX` form a decimal conversion that matches the argument type. Launch a one-dimensional grid covering `count` entries with device debug output enabled.

For `source = [4, -1, 7]` and `selected = 1`, the message body is `source_index=-1`. An out-of-range selection produces no such message.

```cpp
#include <asc/std/cinttypes>
#include "simt_api/asc_simt.h"
#include "utils/debug/asc_printf.h"

__global__ void trace_sample_index(const asc::std::intmax_t* source, unsigned count, unsigned selected)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count && i == selected) {
        printf("source_index=%" PRIdMAX "\n", source[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_cinttypes.md)
