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

For a single-core launch, `out` must hold at least 2 `int` values. This argument-free macro supplies the format fragment for uintmax_t. On 950PR, prefixing the percent sign builds %lu, three visible characters. The kernel inspects the format string. Expected output: `[3, 1]`.

```cpp
#include <asc/std/cinttypes>

namespace {
constexpr char format_text[] = "%" PRIuMAX;
constexpr int length = sizeof(format_text) - 1;
constexpr bool matches = format_text[0] == '%' && format_text[1] == 'l' && format_text[2] == 'u';
}

extern "C" __global__ __vector__ void example_cinttypes_priumax(__gm__ int* out)
{
    out[0] = length;
    out[1] = matches;
}
```

## Related APIs

- [API list for this header](asc_std_cinttypes.md)
