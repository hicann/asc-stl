# asc::std::isdigit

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

Header: `<asc/std/cctype>`.

`asc::std::isdigit` determines whether the input is a decimal digit 0 through 9; it returns nonzero for a match and zero otherwise.

Standard semantics reference: [cppreference `cctype`](https://en.cppreference.com/w/cpp/header/cctype).

## Function Prototype

```cpp
namespace asc::std {
int isdigit(int value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | An `int` holding an unsigned byte value or the end-of-input marker `EOF`. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | On device, returns nonzero for 0–9 and zero otherwise, including for EOF. |

## Constraints

Pass an int holding EOF or a value representable as unsigned char. Convert a possibly signed char to unsigned char before promotion to int. Preserve EOF when it comes from an input function. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

### SIMT programming · parse two-digit class IDs

Each class ID occupies two ASCII bytes. Convert two decimal digits to an ID from 0 to 99. Store the reserved value 255 for an invalid field. Cover `count` items with a one-dimensional grid. The input has `2 × count` bytes. Use a separate output of `count` bytes.

```cpp
#include <asc/std/cctype>
#include <asc/std/cstddef>

__global__ void parse_class_ids(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int tens = input[2 * i];
    const int units = input[2 * i + 1];
    output[i] = asc::std::isdigit(tens) && asc::std::isdigit(units)
        ? static_cast<unsigned char>(10 * (tens - '0') + units - '0')
        : 255;
}
```

`"09"`, `"42"`, `"4:"` → `[9, 42, 255]`.

## Related APIs

- [API list for this header](asc_std_cctype.md)
