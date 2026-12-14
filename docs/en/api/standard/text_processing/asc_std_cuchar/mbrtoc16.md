# asc::std::mbrtoc16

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

Include the public header `<asc/std/cuchar>` and use `asc::std::mbrtoc16` to convert multibyte input to one UTF code unit. Host uses the system conversion interface; the device side handles only ASCII and the null character.

Host semantics reference: [cppreference character conversion interface](https://en.cppreference.com/w/cpp/header/cuchar).

## Function Prototype

The declaration below applies to device code. On the host, this name refers to the system function `std::mbrtoc16`.

```cpp
namespace asc::std {
size_t mbrtoc16(char16_t* output, const char* input, size_t count, mbstate_t* state) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `output` | Output | When non-null, points to a writable char16_t element; when null, only the conversion result is computed. |
| `input` | Input | The input byte sequence. When non-null on the device side and count is non-zero, only the first byte is read; when null, the reset path is taken. |
| `count` | Input | The maximum number of bytes to read from the input, in bytes. The device side returns `size_t(-2)` when input is non-null and count is 0. |
| `state` | Input/Output | Host keeps the conversion state across calls. The device side resets a non-null state to its initial value only when input is null; other paths do not update it. |

## Return Value

| Return type | Description |
| --- | --- |
| `asc::std::size_t` | Host: normally returns the number of bytes consumed; returns 0 for the null character, `size_t(-1)` for an invalid sequence, and `size_t(-2)` for insufficient input; when outputting a subsequent code unit from the saved state, the applicable interface may return `size_t(-3)`. Device side: returns 0 when input is null or the first byte is the null character; returns 1 for a valid non-null ASCII character; returns `size_t(-1)` for anything beyond ASCII; returns `size_t(-2)` when input is non-null and count is 0. |

## Constraints

- The device side supports only ASCII and the null character and does not save incomplete multibyte input. When input is null, it writes the null character to a non-null output and resets a non-null state; do not assume this behavior is identical on all Host systems.
- Device code reports conversion failures through the return value and leaves `errno` unchanged.

## Example

### SIMT · Widen vocabulary tags to UTF-16

Each vocabulary entry contains one byte. ASCII becomes a UTF-16 code unit of the same value and invalid input retains the replacement character. `[0x41, 0x80, 0]` yields `[0x0041, 0xfffd, 0]`. Cover `count` records with a one-dimensional grid and use separate buffers.

```cpp
#include <asc/std/cuchar>
#include <asc/std/cstddef>

__global__ void widen_vocab_tags(const char* bytes, char16_t* tags, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char16_t tag = u'\ufffd';
    asc::std::mbrtoc16(&tag, bytes + i, 1, nullptr);
    tags[i] = tag;
}
```

## Related APIs

- [API list for this header](asc_std_cuchar.md)
