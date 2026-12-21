# asc::std::to_chars (function template)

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

`asc::std::to_chars` writes an integer to a character buffer provided by the caller in the specified base.

Standard semantics reference: [cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv).

## Function Prototype

The overloads are in the `asc::std` namespace; the conditions for selecting the integer template exclude bool and the character encoding types.

```cpp
namespace asc::std {
template<class T, enable_if_t<__is_integer_v<T>, int> = 0>
constexpr to_chars_result to_chars(char* first, char* last, T value, int base = 10) noexcept;
}
```

```cpp
namespace asc::std {
constexpr to_chars_result to_chars(char* first, char* last, signed char value, int base = 10) noexcept;
}
```

```cpp
namespace asc::std {
constexpr to_chars_result to_chars(char* first, char* last, unsigned char value, int base = 10) noexcept;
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
| `first` | Output | The start of the valid character range; it must belong to the same buffer as last. |
| `last` | Input | One past the end of the character range. |
| `value` | Input | The integer value to write out. |
| `base` | Input | The base, from 2 to 36; defaults to 10 when omitted. |

## Return Value

| Return type | Description |
| --- | --- |
| `to_chars_result` | ptr points to the end of the output; success is indicated by an empty error code in ec; value_too_large is reported when the capacity is insufficient, and invalid_argument is reported when base is invalid; no terminating null character is written automatically. |

## Constraints

- Integer conversion requires a valid `[first, last)` range. Assertions check endpoint order. Empty ranges use the ordinary result code.
- Supports all standard signed/unsigned integer types and bases 2 through 36.
- When normalizing an integer tensor into decimal strings, successful output occupies `[first, result.ptr)` and its length excludes a null terminator. Negative values also need a character for the sign. If a later interface requires a C string, reserve and write an additional `'\0'` separately.
- On insufficient capacity, `ec` is `value_too_large` and `ptr` is `last`; the characters within the output range are unspecified and must not be published as a valid partial result. No character outside the valid buffer may be written. Check the error code before publishing the output length and contents.
- In AI Core SIMD programming, the buffer must be a plain char pointer in the local or generic address space.

## Example

### SIMT programming: Format three quantization parameters into fixed-width fields

Each input row has three integers: channel ID (0–999), signed offset (−128 to 127) and flags (0–255). A thread calls the unsigned integer template and the signed-char and unsigned-char overloads. The fields have widths 3, 4 and 2. The first two are decimal and the last hexadecimal. Spaces fill unused positions. Input `[7, -1, 128]` gives adjacent fields `"7  "`, `"-1  "` and `"80"`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void format_quantization_records(const int* values, char* records, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = values + 3 * i;
    char* out = records + 9 * i;
    for (unsigned col = 0; col < 9; ++col) {
        out[col] = ' ';
    }
    const auto a = asc::std::to_chars(out, out + 3, static_cast<unsigned>(row[0]));
    const auto b = asc::std::to_chars(out + 3, out + 7, static_cast<signed char>(row[1]));
    const auto c = asc::std::to_chars(out + 7, out + 9, static_cast<unsigned char>(row[2]), 16);
    if (!a || !b || !c) {
        for (unsigned col = 0; col < 9; ++col) {
            out[col] = '*';
        }
    }
}
```

## Related APIs

- [API list for this header](asc_std_charconv.md)
