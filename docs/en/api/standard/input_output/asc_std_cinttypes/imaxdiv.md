# asc::std::imaxdiv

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

`asc::std::imaxdiv` divides two `intmax_t` integers and returns the quotient and remainder together.

## Function Prototype

```cpp
namespace asc::std {
constexpr imaxdiv_t imaxdiv(intmax_t numerator, intmax_t denominator) noexcept;
}  // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `intmax_t`. |
| `denominator` | Input | The divisor, of type `intmax_t`. This implementation uses 1 when the argument is zero. |

## Return Value

| Return type | Description |
| --- | --- |
| `imaxdiv_t` | `quot` is the quotient rounded toward zero. A nonzero remainder (`rem`) has the sign of the dividend. |

## Constraints

Exclude the minimum intmax_t divided by −1, whose quotient cannot be represented. This implementation substitutes one for a zero denominator and returns {numerator, 0}. Code that must also work with standard C division should exclude a zero divisor.

## Example

### SIMT programming: recover row and column from a pixel index

For an image stored in row-major order, dividing a nonnegative pixel index by the image width gives the row in the quotient and the column in the remainder. Each thread reads a valid index, calls `imaxdiv` once and writes to `rows` and `columns`. Each of the three buffers holds `count` elements. A one-dimensional grid covers all indices.

`width` is positive. With indices `[0, 4, 5, 13]` and width 5, the rows are `[0, 0, 1, 2]` and the columns are `[0, 4, 0, 3]`. If zero width is supplied, threads return without updating either output.

```cpp
#include <asc/std/cinttypes>

__global__ void locate_pixels(const asc::std::intmax_t* indices, asc::std::intmax_t* rows,
                              asc::std::intmax_t* columns, unsigned count, unsigned width)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count || width == 0) {
        return;
    }
    const auto position = asc::std::imaxdiv(indices[i], width);
    rows[i] = position.quot;
    columns[i] = position.rem;
}
```

## Related APIs

- [The SIMD control code uses the same function to locate a tile before copying it.](imaxdiv_t.md)
- [API list for this header](asc_std_cinttypes.md)
