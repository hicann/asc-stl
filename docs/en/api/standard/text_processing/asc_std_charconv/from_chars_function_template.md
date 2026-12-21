# asc::std::from_chars (function template)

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
template<class T, enable_if_t<__is_integer_v<T>, int> = 0>
constexpr from_chars_result from_chars(const char* first, const char* last, T& value, int base = 10) noexcept;
}
```

```cpp
namespace asc::std {
constexpr from_chars_result from_chars(const char* first, const char* last, signed char& value, int base = 10) noexcept;
}
```

```cpp
namespace asc::std {
constexpr from_chars_result from_chars(const char* first, const char* last, unsigned char& value, int base = 10) noexcept;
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
- Leading whitespace and `+` are not accepted; only signed destinations accept `-`. A `0x` prefix is not skipped automatically, even when `base` is 16.
- In a string-tensor-to-integer operator, `ec == errc{}` only means that a numeric prefix was parsed successfully. To accept an entire field, also require `ptr == last`: `"42x"` parses 42 successfully and stops at `x`. Any whitespace trimming is an explicit caller policy. On failure, do not reuse the old `value` as this row's output.
- In AI Core SIMD programming, the buffer must be a plain char pointer in the local or generic address space.

## Example

### SIMT programming: Parse one quantization record per row

Each seven-character ASCII record has a three-digit decimal channel ID, a two-character signed offset and two hexadecimal flag digits. Parse these into `unsigned`, `signed char` and `unsigned char`. The three-int output row is published only after complete consumption of all fields. Errors produce `[-1, 0, 0]`. Rows `"007-180"` and `"128+27f"` produce `[7, -1, 128]` and `[-1, 0, 0]`; the leading plus in the second offset is invalid.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void parse_quantization_records(const char* records, int* values, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* row = records + 7 * i;
    unsigned channel = 0;
    signed char offset = 0;
    unsigned char flags = 0;
    const auto a = asc::std::from_chars(row, row + 3, channel);
    const auto b = asc::std::from_chars(row + 3, row + 5, offset);
    const auto c = asc::std::from_chars(row + 5, row + 7, flags, 16);
    const bool valid = a && b && c && a.ptr == row + 3 && b.ptr == row + 5 && c.ptr == row + 7;
    values[3 * i] = valid ? static_cast<int>(channel) : -1;
    values[3 * i + 1] = valid ? offset : 0;
    values[3 * i + 2] = valid ? flags : 0;
}
```

### SIMD programming: Gather feature tiles selected by two-character IDs

Each vector core handles one output tile. It loads its two decimal ASCII characters from `order` into an ordinary local array, parses the tile ID with `from_chars` and then copies eight unsigned values for a valid ID. Use separate, 32-byte-aligned tile input and output buffers. With three cores, three input tiles and fields `["02", "00", "99"]`, the first two outputs receive input tiles 2 and 0. The invalid third field leaves the last output tile at its initial value.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_named_tiles(__gm__ const char* order, __gm__ unsigned* input,
                                              __gm__ unsigned* output, unsigned input_tiles)
{
    asc_init();
    const asc::std::size_t row = block_idx;
    const char digits[2] = {order[2 * row], order[2 * row + 1]};
    unsigned id = 0;
    const auto parsed = asc::std::from_chars(digits, digits + 2, id);
    if (!parsed || parsed.ptr != digits + 2 || id >= input_tiles) {
        return;
    }
    __ubuf__ unsigned tile[8];
    asc_copy_gm2ub(tile, input + static_cast<asc::std::size_t>(id) * 8, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * 8, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_charconv.md)
