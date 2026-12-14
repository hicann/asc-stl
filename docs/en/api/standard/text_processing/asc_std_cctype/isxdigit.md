# asc::std::isxdigit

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

`asc::std::isxdigit` determines whether the input is a hexadecimal digit 0 through 9, a through f, or A through F; it returns nonzero for a match and zero otherwise.

Standard semantics reference: [cppreference `cctype`](https://en.cppreference.com/w/cpp/header/cctype).

## Function Prototype

```cpp
namespace asc::std {
int isxdigit(int value) noexcept;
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
| `int` | On device, returns nonzero for 0–9, A–F, or a–f and zero otherwise, including for EOF. |

## Constraints

Pass an int holding EOF or a value representable as unsigned char. Convert a possibly signed char to unsigned char before promotion to int. Preserve EOF when it comes from an input function. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

### SIMT programming · decode a hexadecimal feature digit

Validate each byte, then map digits and uppercase or lowercase A through F to 0 through 15. Use 255 as the invalid marker. Cover `count` items with a one-dimensional grid. The input has `count` bytes. Use a separate output of `count` bytes.

```cpp
#include <asc/std/cctype>
#include <asc/std/cstddef>

__global__ void decode_hex_feature(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int byte = input[i];
    if (!asc::std::isxdigit(byte)) {
        output[i] = 255;
        return;
    }
    output[i] = static_cast<unsigned char>(
        asc::std::isdigit(byte) ? byte - '0' : asc::std::tolower(byte) - 'a' + 10);
}
```

`"0aF-G"` → `[0, 10, 15, 255, 255]`.

## Related APIs

- [API list for this header](asc_std_cctype.md)
