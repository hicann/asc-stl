# asc::std::c16rtomb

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

Include the public header `<asc/std/cuchar>` and use `asc::std::c16rtomb` to convert one UTF code unit to multibyte output. Host uses the system conversion interface; the device side handles only ASCII and the null character.

Host semantics reference: [cppreference character conversion interface](https://en.cppreference.com/w/cpp/header/cuchar).

## Function Prototype

The declaration below applies to device code. On the host, this name refers to the system function `std::c16rtomb`.

```cpp
namespace asc::std {
size_t c16rtomb(char* output, char16_t value, mbstate_t* state) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `output` | Output | The writable destination buffer. Host requires it to hold the longest sequence of the current encoding; when non-null on the device side, it must hold at least 1 byte. When null on the device side, nothing is written, but the result is still determined by value. |
| `value` | Input | The char16_t code unit to convert. The device side accepts only 0 through 127; surrogate handling and multi-unit continuation on Host follow the system interface. |
| `state` | Input/Output | Host keeps the conversion state across calls; a null pointer uses the system internal state. The device side does not read or write this parameter. |

## Return Value

| Return type | Description |
| --- | --- |
| `asc::std::size_t` | Host: returns the number of bytes written on success; may return 0 when a continuation has not yet produced output; returns `size_t(-1)` and sets the error state on an encoding error. The specific continuation rules depend on this interface and the system locale. Device side: returns 1 when value is 0 through 127, otherwise returns `size_t(-1)`; it never returns an incomplete state. |

## Constraints

- The device side does not perform UTF multi-unit continuation and does not update state. Host keeps the same state object across consecutive conversions and reinitializes the state when converting a different sequence.
- Device code reports conversion failures through the return value and leaves `errno` unchanged.

## Example

The kernel writes 7 integers to `out` in global memory. The char16_t argument is one UTF-16 code unit. The char* points to a writable byte, and mbstate_t holds the conversion state. With the device’s fixed C locale, 0x7f is the last accepted value and writes one byte. The next value, 0x80, returns size_t(-1) and leaves the previous byte at 127. A null destination for ASCII A returns the length 1. Encoding the null character writes a single zero byte. On the device the range check still rejects 0x80 when both the output and state pointers are null. Expected output: `[1, 127, 1, 127, 1, 1, 1]`.

```cpp
#include <asc/std/cuchar>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cuchar_c16rtomb(__gm__ int* out)
{
    s::mbstate_t state{};
    char byte = '?';
    out[0] = static_cast<int>(s::c16rtomb(&byte, static_cast<char16_t>(0x7f), &state));
    out[1] = static_cast<unsigned char>(byte);
    const auto rejected = s::c16rtomb(&byte, static_cast<char16_t>(0x80), &state);
    out[2] = rejected == static_cast<s::size_t>(-1);
    out[3] = static_cast<unsigned char>(byte);
    out[4] = static_cast<int>(s::c16rtomb(nullptr, u'A', &state));
    out[5] = s::c16rtomb(&byte, static_cast<char16_t>(0), nullptr) == 1 && byte == 0;
    out[6] = s::c16rtomb(nullptr, static_cast<char16_t>(0x80), nullptr) == static_cast<s::size_t>(-1);
}
```

## Related APIs

- [API list for this header](asc_std_cuchar.md)
