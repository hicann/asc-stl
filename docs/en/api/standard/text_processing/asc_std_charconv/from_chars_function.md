# asc::std::from_chars (function)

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

Header: `<asc/std/charconv>`.

`asc::std::from_chars` parses an integer from a character range in the specified base.

Standard semantics reference: [cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv).

## Function Prototype

The overloads are in the `asc::std` namespace; the conditions for selecting the integer template exclude bool and the character encoding types.

```cpp
namespace asc::std {
constexpr from_chars_result from_chars(const char* first, const char* last, char& value, int base = 10) noexcept;
}
```

## Parameters

**Template Parameters (integer template only)**

| Parameter | Description |
| --- | --- |
| `T` | A standard signed or unsigned integer type; excludes bool, char, wchar_t, char8_t, char16_t, and char32_t. char and signed/unsigned char have separate fixed overloads. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The start of the valid character range; it must belong to the same buffer as last. |
| `last` | Input | One past the end of the character range. |
| `value` | Input/Output | Receives the parsed value; kept unchanged on failure. |
| `base` | Input | The base, from 2 to 36; defaults to 10 when omitted. |

## Return Value

| Return type | Description |
| --- | --- |
| `from_chars_result` | ptr points to where parsing stopped; success is indicated by an empty error code in ec, and value is written; when no character matches or the value is outside the representable range, the corresponding error is reported and value is kept unchanged. |

## Constraints

- Integer conversion requires a valid `[first, last)` range. Assertions check endpoint order. Empty ranges use the ordinary result code.
- Supports all standard signed/unsigned integer types and bases 2 through 36.
- In AI Core SIMD programming, the buffer must be a plain char pointer in the local or generic address space.

## Example

### SIMT programming: Parse ASCII channel codes

Each thread reads two decimal ASCII characters and parses a channel number from 00 to 99 into a plain `char`. These channel values fit either signed or unsigned char. It writes the number after complete consumption, or −1 for an invalid or partial field. Inputs `["07", "42", "4x"]` give `[7, 42, -1]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void parse_channel_codes(const char* fields, int* channels, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = fields + 2 * i;
    char channel = 0;
    const auto result = asc::std::from_chars(first, first + 2, channel);
    channels[i] = first[0] >= '0' && first[0] <= '9' && result && result.ptr == first + 2 ? channel : -1;
}
```

## Related APIs

- [API list for this header](asc_std_charconv.md)
