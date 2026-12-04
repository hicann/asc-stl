# asc::std::mbrtoc8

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

Include the public header `<asc/std/cuchar>` and use `asc::std::mbrtoc8` to convert multibyte input to one UTF code unit. Host uses the system conversion interface; the device side handles only ASCII and the null character. This interface requires C++20.

Host semantics reference: [cppreference character conversion interface](https://en.cppreference.com/w/cpp/header/cuchar).

## Function Prototype

The declaration below applies to device code. On the host, this name refers to the system function `std::mbrtoc8`.

```cpp
namespace asc::std {
size_t mbrtoc8(char8_t* output, const char* input, size_t count, mbstate_t* state) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `output` | Output | When non-null, points to a writable char8_t element; when null, only the conversion result is computed. |
| `input` | Input | The input byte sequence. When non-null on the device side and count is non-zero, only the first byte is read; when null, the reset path is taken. |
| `count` | Input | The maximum number of bytes to read from the input, in bytes. The device side returns `size_t(-2)` when input is non-null and count is 0. |
| `state` | Input/Output | Host keeps the conversion state across calls. The device side resets a non-null state to its initial value only when input is null; other paths do not update it. |

## Return Value

| Return type | Description |
| --- | --- |
| `asc::std::size_t` | Host: normally returns the number of bytes consumed; returns 0 for the null character, `size_t(-1)` for an invalid sequence, and `size_t(-2)` for insufficient input; when outputting a subsequent code unit from the saved state, the applicable interface may return `size_t(-3)`. Device side: returns 0 when input is null or the first byte is the null character; returns 1 for a valid non-null ASCII character; returns `size_t(-1)` for anything beyond ASCII; returns `size_t(-2)` when input is non-null and count is 0. |

## Constraints

- This function requires C++20 `char8_t`. The host system library must also provide the conversion function.

- The device side supports only ASCII and the null character and does not save incomplete multibyte input. When input is null, it writes the null character to a non-null output and resets a non-null state; do not assume this behavior is identical on all Host systems.
- Device code reports conversion failures through the return value and leaves `errno` unchanged.

## Example

The kernel writes 9 integers to `out` in global memory. The input points into a char array, count is the number of available bytes, and the destination is a char8_t. In the fixed C locale, A consumes one byte and produces code unit 65. A zero count returns size_t(-2) for incomplete input. Byte 0x80 returns size_t(-1) for invalid input. Both leave the prior value 65 intact. Reading the final null byte returns zero and writes code unit zero. The final checks pass a null output to count the consumed byte and pass null input to reset even with count equal to 4. Both device calls accept a null state pointer. Expected output: `[1, 65, 1, 1, 65, 0, 0, 1, 1]`.

```cpp
#include <asc/std/cuchar>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cuchar_mbrtoc8(__gm__ int* out)
{
    s::mbstate_t state{};
    const char input[] = {'A', static_cast<char>(0x80), '\0'};
    char8_t unit = u8'?';
    out[0] = static_cast<int>(s::mbrtoc8(&unit, input, 1, &state));
    out[1] = static_cast<int>(unit);
    out[2] = s::mbrtoc8(&unit, input, 0, &state) == static_cast<s::size_t>(-2);
    out[3] = s::mbrtoc8(&unit, input + 1, 1, &state) == static_cast<s::size_t>(-1);
    out[4] = static_cast<int>(unit);
    out[5] = static_cast<int>(s::mbrtoc8(&unit, input + 2, 1, &state));
    out[6] = static_cast<int>(unit);
    out[7] = s::mbrtoc8(nullptr, input, 1, nullptr) == 1;
    out[8] = s::mbrtoc8(&unit, nullptr, 4, nullptr) == 0 && unit == 0;
}
```

## Related APIs

- [API list for this header](asc_std_cuchar.md)
